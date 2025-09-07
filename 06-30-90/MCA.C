/*-------------------------------------------------- MODULE MCA.C
        :ts=2
        common small functions for EMC pc.
        this version is based on touch screen and 220A display.
                                                           30/01/89
-------------------------------------------------------------------*/

#include <pacmth.h>		/* PACLIB math header */
#include <ctype.h>			
#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"

void    setaesper();


/*------------------------ INITNOISE ------------------------------
        to do some initialization for noise calculations.

        choice = FALSE = 0 for resetting, and initializing.
        choice = TRUE  = 1 for setting,    "    "    "
        choice =         2 for initializing range only.
        choice =         3 when going to Anode Effect.

        called at interrupt level AND normal level

-------------------------------------------------------------------*/

void initnoise(choice)
short choice;
{
    short mychoice;

    mychoice = choice;
    if(mychoice == 3)
			{
      	if(TESTBIT(e.voltflags,LONOISE))
          	SETBIT(d.event1,STOPMILD);
      	if(TESTBIT(e.voltflags,HINOISE))
          	SETBIT(d.event1,STOPSEVERE);
      	if(TESTBIT(e.voltflags,LONGNOISE))
          	SETBIT(d.event2,STOPLONG);
      	RESETBIT(e.voltflags,LONOISE+HINOISE+LONGNOISE);
      	mychoice = 0;
    		}
    if(mychoice)
        SETBIT(e.voltflags,ONNOISE);
    else
        RESETBIT(e.voltflags,ONNOISE);
    e.rangedelay = p.rangetime;
    if(mychoice != 2)
		{
      d.hifrange = d.lofrange = 0;
      e.noisedelay = p.avctime;
    	}
    e.minres = e.minres1 = 100.0;
    e.maxres = e.maxres1 = 0.0;
}


/*----------------------- NOMINAL --------------------------------
        to restart controls at nominal feed rate.

        what = 1, does full nominal setup,
        what = 2, does AVC initializing only.

        called at interupt level AND normal level

----------------------------------------------------------------*/

void nominal(what)
short what;
{
    switch(what)
		{
    	case 1:
        	SETBIT(e.feedflags,NOMINALFD);
        	RESETBIT(e.feedflags,ONSEARCH+FASTFD+AEFD+AEPFD
                            	+LOSRCHFD+HISRCHFD+NILFD);
    	case 2:
        	initnoise(TRUE);
        	if(TESTBIT(p.scflags,ENAVC))
					{
            	e.avcdelay = p.avctime;
            	SETBIT(e.pcflags,ONAVC);
        			}
				else
					if(TESTBIT(p.scflags,ENACDC))
						{
            		e.acdcdelay = p.avctime;
            		SETBIT(e.pcflags,ONACDC);
        				}
      break;
    }
}


/*------------------------ SETFEED -------------------------------
        checking a few flags, and setting up for feed when appropriate.

        which = 0 for normal timed feed cycle,
        which = 1 for diagnostic break only,
        which = 2 for diagnostic dump only.

        called at interrupt level AND at normal level

------------------------------------------------------------------*/

void setfeed(which)
short which;
{
static float last_ifeed = 0.0;      /* REV 3 */
float  ifeed;
short feedtype, dumps, i;

/*  INITIALISE last_ifeed                             */

    if(last_ifeed == 0.0)               /* REV 3 */
        last_ifeed = p.inom;            /* REV 3 */

    for(i=0, ifeed=0.0; i<10; i++)         /* REV 3 */
        ifeed += d.ifeed_onemin[i];        /* REV 3 */
    ifeed /= 10;
    if(ifeed < last_ifeed - p.difeedmax)   /* REV 3 */
        ifeed = last_ifeed - p.difeedmax;  /* REV 3 */
    if(ifeed > last_ifeed + p.difeedmax)   /* REV 3 */
        ifeed = last_ifeed + p.difeedmax;  /* REV 3 */

    last_ifeed = ifeed;                    /* 30-JAN-89 */

	 if(!TESTBIT(p.scflags,FIXNOMFD))
    	p.nomfeedtime = ((5.6765 * p.nomdumps * p.dumpweight)
    		/ (ifeed * p.nomce)) * p.feedfactor;
	 else
        p.nomfeedtime = p.nomfeedtime;

    feedtype = e.feedflags & (NOMINALFD+FASTFD+AEFD+LOSRCHFD+HISRCHFD);

        /*----------------------------------------------------------------
        |  feedtype takes the value of the feedflag constant         |
        ----------------------------------------------------------------*/

    if(which == 1)
        feedtype = NILFD;

        /*--------------------------------------------
        |  set feedtime and find how many ore dumps  |
        --------------------------------------------*/

    switch(feedtype)
		{
    	case FASTFD:
        	e.feedtime = p.altfeedtime;
        	dumps = p.altfeeddumps;
        	break;

    	case AEFD:
        	e.feedtime = p.aefeedtime;
        	dumps = p.aedumps;
        	break;

    	case LOSRCHFD:
        	e.feedtime = p.nomfeedtime * p.lofeedpct;
        	dumps = p.nomdumps;
        	break;

    	case HISRCHFD:
        	e.feedtime = p.nomfeedtime * p.hifeedpct;
        	dumps = p.nomdumps;
        	break;

    	case NILFD:
        	if( which != 1)   /* ie if not break only request */
                	e.feedtime = p.nomfeedtime;
        	dumps = 0;
        	break;

    	case NOMINALFD:
    	default:
        	e.feedtime = p.nomfeedtime;
        	dumps = p.nomdumps;
        	break;
    	}

    if(TESTBIT(e.feedflags,ONSEARCH) && TESTBIT(p.scflags,SFS))
		{
        e.feedtimer = e.fpct = 0;
        return;
    	}

    SETBIT(e.feedflags,ONFEED);
    d.feedsequence = 0 ;
    if( which != 1)
		{
        e.feedtimer = 0;
    	}

    e.fpct = p.nomfeedtime * 100.0 / e.feedtime;
    if(TESTBIT(e.feedflags,NILFD))
        e.fpct = 0;
    e.sumfpct += e.fpct;
    e.nfpct++;
                            /*------------------------
                            |  how many beam breaks  |
                            ------------------------*/
    if(which == 2)
        d.nbrks = 0;
    else
        d.nbrks = p.brkcount;

    d.ndumps = d.fdumps = dumps;
    dot(OUTS,AIRCHAN,AIR);        /* turn on air */
    d.feedelay = p.airtime;
                            /*----------------------------------
                            |  alternate feeding between ends  |
                            ----------------------------------*/
    if(TESTBIT(e.pcflags,ONTAP))
        e.teorde = DEDUMP+DEBRK ;
    else
        e.teorde ^= TEDUMP+DEDUMP+TEBRK+DEBRK;

    d.slopedelay = p.feedcalcdelay;
}


/*------------------------- CHECKACD -----------------------------
        to make sure that requested AVC adjustment does not cause
        projected acd to fall outside minacd or maxacd.

        called at interrupt level AND normal level

-----------------------------------------------------------------*/

void checkacd()
{
    float projacd;

    switch(e.movement)
		{

    	case 1:
        	d.jacktimer = MIN(d.jacktimer,p.maxraisetime);
        	projacd = d.jacktimer / p.acdraisetime;
        	if((e.acd + projacd) > p.maxacdlimit)
				{
            	d.jacktimer = (p.maxacdlimit - e.acd) * p.acdraisetime;
            	SETBIT(e.feedflags,ACDHI);
            	SETBIT(d.event5,HIACD);
        		}
			else
            	RESETBIT(e.feedflags,ACDHI);
        	break;

    	case -1:
        	d.jacktimer = MIN(d.jacktimer,p.maxlowertime);
        	projacd = d.jacktimer / p.acdlowertime;
        	if((e.acd - projacd) < p.minacdalarm)
            	SETBIT(d.event5,LOACD);

        	if((e.acd - projacd) < p.minacdlimit)
				{
            	d.jacktimer = (e.acd - p.minacdlimit) * p.acdlowertime;
            	SETBIT(e.feedflags,ACDLO);
        		}
			else
            	RESETBIT(e.feedflags,ACDLO);
        	break;
   	 }

    if(d.jacktimer < p.minjacktime)
        e.movement = 0;
}


/*------------------------- AVCTIMER -----------------------------
        to perform some checking and accounting when a jack movement
        is required, and output it when o.k.
        d.deviation, e.movement, d.motortimer, and d.jackouts
        are set in dobuzup() or setavc() prior to this call.

        called at interrupt level AND normal level

------------------------------------------------------------------*/

void avctimer()
{
    short thetime;

    thetime = d.hours * 60 + d.minutes;
           /* this for noting last movement real time */

    switch(e.movement)
		{
    	case 1:     /* may be an anode raise */
        	checkacd();
        	if(!e.movement)
            	break;
        	d.tconsecraises += d.jacktimer;
        	if(d.tconsecraises >= p.consecraisedur)
				{
            	e.movement = 0;      /* oops! no raise now */
            	SETBIT(e.voltflags,XSRAISE);
            	SETBIT(e.pcflags,RING);
            	SETBIT(d.event4,XSRAISES);
            	break;
        		}

        	e.timelastraise = d.jacktimer;
        	s.timeraises += d.jacktimer;
        	t.timeraises += d.jacktimer;
        	e.whenlastraise = thetime;
        	s.countraises++;
        	t.countraises++;
        	d.jacktimer += p.raisedelay;
        	d.tconseclowers = 0;
        	RESETBIT(e.voltflags,XSLOWER);
        	break;

    	case -1:    /* may be an anode lower */
        	if(TESTBIT(e.voltflags,LONGNOISE))
				{
            	e.movement = 0;
            	break;
        		}
        	checkacd();
        	if(!e.movement)
            	break;
        	d.tconseclowers += d.jacktimer;
        	if(d.tconseclowers >= p.conseclowerdur)
				{
            	e.movement = 0;      /* cannot lower now */
            	SETBIT(e.voltflags,XSLOWER);
            	SETBIT(e.pcflags,RING);
            	SETBIT(d.event4,XSLOWERS);
            	break;
        		}

        	e.timelastlower = d.jacktimer;
        	s.timelowers += d.jacktimer;
        	t.timelowers += d.jacktimer;
        	e.whenlastlower = thetime;
        	s.countlowers++;
        	t.countlowers++;
        	d.jacktimer += p.lowerdelay;
        	d.tconsecraises = 0;
        	RESETBIT(e.voltflags,XSRAISE);
        	break;
    	}

    if(!e.movement)
		{
        d.tconsecraises = d.tconseclowers = 0;
        return;
    	}
           /* a real anode movement is on, do it */

    d.motortimer = d.jacktimer;
    dot(OUTS,JACKS,d.jackouts);
    d.slopedelay = p.jackcalcdelay;
}


/*----------------------------- SETAVC ---------------------------
        an intermediate step for doavc() jack action call.
        d.deviation is set in doavc().
        ABS(d.deviation) is provided on entry.

        called at interrupt level

------------------------------------------------------------------*/

void setavc(hilo)
short hilo;
{
    e.movement = hilo;
    switch(hilo)
	  {
    	case 1:
        	d.jacktimer = p.avcraisetime * d.deviation;
        	d.jackouts = RAISE + PERMISSIVE;
        	break;
    	case -1:
        	d.jacktimer = p.avclowertime * d.deviation;
        	d.jackouts = LOWER + PERMISSIVE;
        	break;
    	default:
        	d.jacktimer = d.jackouts = 0;
        	break;
    }
}


/*-------------------------- ACDTIMER ---------------------------
        to perform similar checking as for avctimer() but when doing
        acd control.

        called at interrupt level

----------------------------------------------------------------*/

void acdtimer()
{
short thetime;

    thetime = d.hours * 60 + d.minutes;

    if(d.jacktimer < p.minjacktime)
        e.movement = 0;
    switch(e.movement)
		{
    	case 1:
        	d.jacktimer = MIN(d.jacktimer,p.maxraisetime);
        	e.timelastraise = d.jacktimer;
        	s.timeraises += d.jacktimer;
        	t.timeraises += d.jacktimer;
        	e.whenlastraise = thetime;
        	s.countraises++;
        	t.countraises++;
        	d.jacktimer += p.acdraisedelay;
        	break;

    	case -1:
        	d.jacktimer = MIN(d.jacktimer,p.maxlowertime);
        	e.timelastlower = d.jacktimer;
        	s.timelowers += d.jacktimer;
        	t.timelowers += d.jacktimer;
        	e.whenlastlower = thetime;
        	s.countlowers++;
        	t.countlowers++;
        	d.jacktimer += p.acdlowerdelay;
        	break;
    }
    if(e.movement)
		{
        d.motortimer = d.jacktimer;
        dot(OUTS,JACKS,d.jackouts);
        d.slopedelay = p.jackcalcdelay;
    	}
}


/*-------------------------- CANCBEAM ---------------------------
        upon cancellation of Beam Raising.
-----------------------------------------------------------------*/

void cancbeam()
{
    SETBIT(d.event6,STOPBEAMRS);
    RESETBIT(e.voltflags,RSBEAM);
    RESETBIT(e.feedflags,SEARCHREQ);
    d.timesearch = MAX(d.timesearch,p.cancsearchtime);
    RESETBIT(e.pcflags,NODIAG) ;
    evload(5,p.lzero);
    evstart(5);
    d.shaftcounter = d.savshaftcounter = evread(5);
}


/*--------------------------- INITAET ---------------------------
        to initialize and set up for aet.
        flags are set/reset, suitable events are marked,
        variables are cleared or initialized as needed.

        called at interrupt level

------------------------------------------------------------------*/

void initaet(mask)
short mask;
{

                        /*----------------------------------------------
                        |  the mask is to identify the type of AE for  |
                        |  aemap and event analysis, if desired.       |
                        |  10 = plain old AE,                          |
                        |  20 = manual AE,                             |
                        |  30 = on tap AE,                             |
                        |  40 = on set AE,                             |
                        |  50 = induced AE.                            |
                        |  60 = on search AE. - to ae SEARCH.          |
                        |  70 = normal SEARCH.                         |
                        |  80 = cancelled SEARCH.                      |
                        ----------------------------------------------*/
    s.naes++;
    t.naes++;
    nominal(2);
    RESETBIT(e.feedflags,NOMINALFD+FASTFD+LOSRCHFD+HISRCHFD+NILFD);
    initnoise(3);
    RESETBIT(e.voltflags,ONNOISE+XSNOISE+RESLO+RESHI+XSRAISE+XSLOWER+RSBEAM);
    if(TESTBIT(e.feedflags,ONSEARCH))
		{
        RESETBIT(e.feedflags,ONSEARCH);
        SETBIT(d.event3,ENDSEARCH);
        d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
        RESETBIT(e.feedflags,SEARCHREQ);
        d.timesearch = MAX(d.timesearch,p.cancsearchtime);
        setaesper(0x61);                  /* mark it ae while on search */
        d.asearch = TRUE;
        s.nsearchaes++;
        t.nsearchaes++;
        s.nsearchtime++;
        s.sumsearchtime += e.searchtimer;
        s.sssearchtime += e.searchtimer * e.searchtimer;
        t.nsearchtime++;
        t.sumsearchtime += e.searchtimer;
        t.sssearchtime += e.searchtimer * e.searchtimer;
   	}
	else
		{
        setaesper(++mask);              /* count 1 ae  */

        RESETBIT(e.feedflags,SEARCHREQ);
   }

    if(!TESTBIT(e.feedflags,AEPFD))
		{
        SETBIT(e.feedflags,AEFD);
        d.countmaxdumps = p.aedumpsmax ;
    	}
    if(TESTBIT(e.pcflags,ONTAP))
		{
        SETBIT(d.event2,STOPTAP);
        d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
    	}
    if(TESTBIT(e.pcflags,ONSET))
		{
        SETBIT(d.event2,STOPSET);
        d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
    	}
    e.aehivoltime = s.hoursnoae = t.hoursnoae = e.aetimer = 0;
    e.maxaevolt = e.volts;
    e.aekwh = e.volts * e.megamp / 3.60;
    s.sumaekwh += e.aekwh;
    t.sumaekwh += e.aekwh;
    d.onseveretimer = d.countaevolt = e.noisebits = e.movement = 0;
    d.sumaevolt = d.sumaeamp = d.aedur = 0;
    d.manaetimer = p.manaetime;
    setfeed(0) ;                   /* to feed right after AE */
}


/*------------------------- SETAESPER -----------------------------------

   To set the value for d.aesperhour in the correct half hour

-----------------------------------------------------------------------*/

void setaesper(mask)
int     mask;
{
    if(d.minutes < 30)
        d.aesperhour = mask << 8;
    else
        d.aesperhour =  (d.aesperhour & 0xFF00) + mask;
}


/*----------------------------- GETMVS ----------------------------
        to acquire analog sequential input of channels 0 to 85 in
        continuous rotation, one every second.
        channels  0 to 55 are thermocouples,
        channels 56 to 81 are mv probes,
        channels 82 to 85 are mv flux.

        called at interrupt level

------------------------------------------------------------------*/
void getmvs()
{
	int chan;
	int perr;
 float ain(), reading;
	fpini();
	while(1)
	{
		for(chan = 3; chan < 13; chan++)
	  {
	    sc_tsuspend(0,0,&perr);
 	  reading = ain(chan);
  	  if( reading < 10.0 || reading > 1300.0 )
	   	  reading = 9999.0;
  	  mv.tcs[chan-3] = reading;
		}
	}
}
