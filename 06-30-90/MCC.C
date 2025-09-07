
/*------------------------------------------------- MODULE MCC.C
	:ts=2
	get in analog, perform validation checks, calculate
	resistance, do outputs timing, check for ae voltage and
	process digital switches.     04/01/89
----------------------------------------------------------------*/

// #define debug
#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"
#include <ctype.h>			
#include <pacmth.h>		/* PACLIB math header */

#define OFF_OFF 0
#define OFF_ON 1
#define ON_OFF 2
#define ON_ON 3

static short hiloamplov;	/* a local flag for validity check */


/*-------------------------- FILTERSLOPE --------------------------
	to check time for and calculate three stage filtered slope
-----------------------------------------------------------------*/

void filterslope()
{
    e.slopetime++;

    if(!(e.slopetime % p.s1time)) {
	d.pslope1 = e.slope1;
	e.slope1 -= (d.pslope1 - e.slope) * p.slopegamma1;
    }

    if(!(e.slopetime % p.s2time)) {
	d.pslope2 = e.slope2;
	e.slope2 -= (d.pslope2 - e.slope1) * p.slopegamma2;
    }

    if(!(e.slopetime % p.s3time)) {
	e.smoothslope -= (e.smoothslope - e.slope2) * p.slopegamma3;
	e.slopetime = 0;
	d.summinslope += e.smoothslope;
	d.nsumminslope++;
    }
}


/*--------------------------- DOFILTERS ---------------------------
	to check time for and calculate three stage filtered resistances
-----------------------------------------------------------------*/

void dofilters()
{
    static short   boxdelay = 0;

/* Calculate resistances */

    d.pres = e.resistance;
    e.filtertime++;

    if(!(e.filtertime % p.f1time)) {
	d.pres1 = e.res1;
	e.res1 -= (d.pres1 - e.resistance) * p.resgamma1;
	if(e.noisedelay <= (p.avctime - p.noisewaitime)) {
	    e.minres1 = MIN(e.res1,e.minres1);
	    e.maxres1 = MAX(e.res1,e.maxres1);
	}
    }

    if(!(e.filtertime % p.f2time)) {
	d.pres2 = e.res2;
	e.res2 -= (d.pres2 - e.res1) * p.resgamma2;
    }

    if(!(e.filtertime % p.f3time)) {
	e.filtertime = 0;
	e.smoothres -= (e.smoothres - e.res2) * p.resgamma3;
    }

/* Calculate raw slope normally if no delays set */

    if( ! d.slopedelay) {

/*
    Calculate slopes if not tapping, setting anode, beam raising,
    or in an extended feed cycle
*/
	if(TESTBIT(d.port0,TAPSW+ANODESETSW) ||
	 TESTBIT(e.feedflags, AEFD+FASTFD) ||
	 TESTBIT(e.voltflags, RSBEAM)) {
	    e.slope1 = e.slope2 = e.smoothslope = 0;		/* REV 3.2 */
	} else {

/* First calculate slope, then apply box filter */

	    e.slope = (( e.resistance - d.pres1 ) * 60.0 ) /
		     (( p.f1time / p.resgamma1 ) + p.f1time ) ;
	    if((e.slope <= p.minslope) || (e.slope >= p.maxslope)) {

/* If there have been 5 successive box filter 'failures' assume some
 manual operations pot event and enter a delay time		     */

		if(++boxdelay > p.maxbadslopes) {	    /* REV 3 */
		    d.slopedelay = p.badslopescalcdelay;    /* REV 3 */
		    boxdelay = 0;			    /* REV 3.2 */
		}
	    } else {
		boxdelay = 0;
		filterslope();
	    }
	}

/* Reset resistances (and dont calculate slope) while delays set */

    } else if(! --d.slopedelay) {
	e.slope1 = e.slope2 = e.smoothslope ;
    }
}


/*---------------------------- GETRES -----------------------------
	to calculate one second resistance from valid current and volts,
	calculate kwh, integrate resistance and detect min and max res
	update restarget, and
	collect monitoring volts and resistance when required.

	executed at interrupt level

-------------------------------------------------------------------*/

void getres()
{
    float atargetres, kwh;
    static float thetargetres;

    e.resistance = (e.volts - p.backemf) / e.megamp;
    dofilters();
	    /*------------------------------------------
	    |  since there are 3,600 seconds per hour  |
	    |  and some 1000 kilo amp per megamp, the  |
	    |  choice of 3.6 seems a good one...       |
	    ------------------------------------------*/
    kwh = (e.volts * e.megamp) / 3.6;
    s.sumkwh += kwh;
    t.sumkwh += kwh;
    d.sumkws += kwh;
    d.nkws++;
    s.kwsecs++;
    t.kwsecs++;
    if(e.noisedelay <= (p.avctime - p.noisewaitime))
      {
	e.minres = MIN(e.resistance,e.minres);
	e.maxres = MAX(e.resistance,e.maxres);
      }
    e.restarget = p.baserestarget;
    s.nrestarget++;
    s.nsumres++;
    s.sumrestarget += e.restarget;
    s.sumres += e.resistance;
    t.nrestarget++;
    t.nsumres++;
    t.sumrestarget += e.restarget;
    t.sumres += e.resistance;
		    /* normal place to collect data when monitoring is on */
    vr.mvolts[vr.mindex] = e.volts;
    vr.mres[vr.mindex] = e.resistance;
    vr.mssp[vr.mindex] = e.smoothslope;
    vr.mindex = ++vr.mindex % 15;

/*	DATA LOGGING				REV 3		*/
    logg.nres++;
    logg.sumres += e.resistance;
    logg.sqres += e.resistance*e.resistance;
}


/*-------------------------- CHKVI ------------------------------------
	to handle data validation, re-validation, and proceed accordingly
	the origin of hiloamplov switch is as follows:
			0 -> amp ok, voltage ok,
			1 -> amp ok, low volts,
			2 -> low amp, voltage ok,
			3 -> low amp, low volts,
			4 -> high amp, voltage ok,
			5 -> high amp, low volts.

	executed at interrupt level

---------------------------------------------------------------------*/

void chkvi()
{
    short sumi, sumv, validiv;

    if(TESTBIT(e.voltflags,NONVALID))
				validiv = FALSE;
    else
				validiv = TRUE;
    sumi = sumv = TRUE;

    switch(hiloamplov) {
    	case 0:	 /* things appear ok */

				if(validiv)
	    			break;
				sumv = FALSE;		   /* still non-valid case */
				if(!(d.countvalid = ++d.countvalid % p.validcount)) {

/* do validation process */

	    if(TESTBIT(e.voltflags,LOVOLT))
				SETBIT(d.event1,VOLTOK);
	    if(TESTBIT(e.voltflags,IFAULT))
				SETBIT(d.event1,AMPOK);
	    if(TESTBIT(e.voltflags,LINEOUT))
				SETBIT(d.event1,LINEOK);
	    RESETBIT(e.voltflags,LOVOLT+IFAULT+LINEOUT+NONVALID);
	    sumv = TRUE;
	    RESETBIT(e.feedflags,NILFD);	    /* just in case ! */
	    nominal(1);
	}
	break;

    case 1:	 /* low voltage but not low amp */
    case 5:

	if(validiv && !TESTBIT(e.pcflags,AEMAN) &&
		    !(d.countlovolt = ++d.countlovolt % p.lovoltcount)) {
	    SETBIT(e.voltflags,LOVOLT+NONVALID);
	    SETBIT(d.event1,VOLTOFF);
	}
	sumv = FALSE;
	break;
    case 2: /* amp fault, but voltage ok */
    case 4:
	if(validiv && !(d.countifault = ++d.countifault % p.ifaultcount)) 
	{
	    SETBIT(e.voltflags,IFAULT+NONVALID);
	    SETBIT(d.event1,AMPFAULT);
	}
	sumi = FALSE;
	break;
    case 3: /* amp and voltage both low */
	if(validiv && !(d.countlineout = ++d.countlineout % p.lineoutcount)) 
	{
	    SETBIT(e.voltflags,LINEOUT+NONVALID);
	    SETBIT(d.event1,LINEDOWN);
	}
	sumi = sumv = FALSE;
	break;
    default:
	break;
    }
    if(validiv && TESTBIT(e.voltflags,NONVALID)) {
	initnoise(3);
		/*--------------------------------
		|  stop elongation calculations  |
		|  a change from valid signals	 |
		|  to less than valid if not   	 |
		|  completely invalid...!        |
		--------------------------------*/
	if(TESTBIT(e.feedflags,ONSEARCH)) 
		{
	    RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
	    SETBIT(e.feedflags,SEARCHSTOP);
	    if(!TESTBIT(e.pcflags,AEMAN))
				SETBIT(e.feedflags,NOMINALFD);
	    RESETBIT(e.feedflags,SEARCHREQ);
	    d.timesearch = MAX(d.timesearch,p.cancsearchtime);
	    d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
	    SETBIT(d.event3,SSNONVAL);
	    setaesper(0x80);
		}

	if(TESTBIT(e.pcflags,ONTAP)) 
		{
	    SETBIT(d.event2,STOPTAP);
	    d.acdoffset = d.offsetacd = d.ramponinc  = d.rampoffdec = 0;
		}

	if(TESTBIT(e.pcflags,ONSET)) 
		{
	    SETBIT(d.event2,STOPSET);
	    d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
		}
		RESETBIT(e.feedflags,FASTFD+AEFD+AEPFD) ;
		SETBIT(e.feedflags,NOMINALFD);
		nominal(2);	  
  }
   if(sumv) 
		 {	       /* voltage is ok */
			s.sumvolts += e.volts;
			t.sumvolts += e.volts;
			s.nvolts++;
			t.nvolts++;
			logg.nvolt++;			 /* REV 3 */
			logg.sumvolt += e.volts; 	 /* REV 3 */
			logg.sqvolt += e.volts*e.volts;	 /* REV 3 */
			if(!sumi) 
				{
	    		vr.mvolts[vr.mindex] += e.volts;
	    		vr.mres[vr.mindex] = 0;
	    		vr.mssp[vr.mindex] = 0;
	    		vr.mindex = ++vr.mindex % 15;
				}
    }
    if(sumi) 
		 {	       /* amperage is ok */
				s.summegamp += e.megamp;
				t.summegamp += e.megamp;
				s.nmegamp++;
				t.nmegamp++;
				logg.namp++;			 /* REV 3 */
				logg.sumamp += e.megamp; 	 /* REV 3 */
				logg.sqamp += e.megamp*e.megamp;  /* REV 3 */
   }
   if(sumv && sumi)
			getres();	       /* BINGO, both are ok */
}


/*------------------------- GETVOLT ----------------------------
	to get pot voltage and check its validity.
	this function is turned on by SIG_PER0 which is enabled
	by getamp() allowing a phase delay.
	LV or HV analog channels are used according to voltage level.
		  version 2.0,

	executed at task level

----------------------------------------------------------------*/

void getvolt()
{
    float volts;
	   int perr;
    static float sumvolts;

fpini();	// initialize FP stack pointer

		 while(1)
		 {

 		sc_tsuspend(0,0,&perr);
     sc_delay( (long)( p.voltdelay * 100.0 ) );
    	if(!d.adindex)
	    	sumvolts = 0;
    	volts = ain(LV) ;	/* aquire voltage channel */
//     printf(" volts = %f%c%c",volts,0x0a,0x0d);
    	d.hivoltage = LV;
	 		if(volts > 9.95 || volts < 0 )
				{
    	volts = ain(HV) * 10.0 ;	/* aquire hi voltage channel */
				if(volts > 99.9 || volts < 0.0 )
					volts = 0.0;
				d.hivoltage = HV;
			}

   sumvolts += volts;	    /* integrate */
   d.adindex++;	/*  count N  */
    if(d.adindex == 5)
			{		/* calculate the "filtered" voltage */
			 e.volts = sumvolts / 5.0;
			 d.summinv += e.volts;
			 d.nsumminv++;
			 d.summinacd += e.acd;
			 d.nsumminacd++;
			 if(e.volts < p.lovoltlimit)
			   hiloamplov++;
    	 chkvi();
			}
	}
}


/*------------------------- GETAMP -----------------------------
	get line current, scale it and check validity.
	also enable SIG_PER0 interrup to get pot voltage in
	p.voltdelay seconds.

	called at interrupt level

--------------------------------------------------------------*/

void getamp()
{
	   int perr;
    float current;
    static float sumcurrent;

fpini();	// initialize FP stack pointer

		 while(1)
		 {
		 sc_tsuspend(0,0,&perr);
		 sc_tresume(15,0,&perr);

    if(!d.adindex)	 /* cleared in getvolts????() */
		 	sumcurrent = 0;
    sumcurrent += ain(LI);
    if(d.adindex == 4) {

/* values 0, 1, 2, 3, 4 divided by five yields a "filtered" amperage signal */

	current = sumcurrent / 5.0;
	e.megamp = current * p.megampfactor;
	if(e.megamp < 0)
	    e.megamp = 0;
	if(e.megamp > p.hiamplimit) 
		{
	    hiloamplov = 4;
		} 
		else 
			if(e.megamp < p.loamplimit) 
				{
	    	hiloamplov = 2;
				} 
					else
	    	hiloamplov = 0;
		d.summini += e.megamp;
		d.nsummini++;
   }

/*	LOG ACD VALUES HERE				  REV 3 */
    logg.nacd++;
    logg.sumacd += e.acd;
    logg.sqacd += e.acd*e.acd;
	}
}


/*------------------------ TIMEOUTPUTS ------------------------------
	to terminate a timed control output normally, or interrupt it
	when an OFFCONTROL or ONMAN condition is detected.
	function is enterred every 100 millisecond from timing().

	executes at interrupt level

--------------------------------------------------------------------*/

void timeoutputs()
{
    if(TESTBIT(e.pcflags,OFFCONTROL+ONMAN))
	d.outimer = d.motortimer = 1;
    if(d.outimer < 0)
	d.outimer = 1;
    if(d.motortimer < 0)
	d.motortimer = 1;
    if(!--d.motortimer) {
	dot(OUTS,JACKS,0);
	d.jackouts = 0;
    }
    if(!--d.outimer) {
	dot(OUTS,TEDE,0);
	d.outputs = 0;
    }
}


/*------------------------------ CHKAEV -------------------------
	you guessed it, something to do with anode effect voltage.
	1. we are on the lookout for an anode effect voltage.
	   if this occurs long enough, an AEMAN is declared,
     otherwise PSDAE is flagged.
	2. when a pot is on bake, this whole exercise is by-passed...

	executed at interrupt level

-----------------------------------------------------------------*/

void chkaev()
{
 flag mask;
 float tkwh;
	int perr;

	fpini();
	while(1)
		{
		  sc_tsuspend(0,0,&perr);
  		if( ! TESTBIT(p.scflags,BAKING))
	 		{

    		if(TESTBIT(e.pcflags,AEMAN)) {
				/*--------------------------------------------
				|  there is no more doubts, it is really AE  |
				|  and that requires some accounting and     |
				|  checking,				 |
				--------------------------------------------*/
			if(e.volts >= p.manualaelimit) 
				{
	    		e.maxaevolt = MAX(e.volts,e.maxaevolt);
	    		e.aehivoltime++;
	    		s.timeaehivolt++;
	    		t.timeaehivolt++;
	    		tkwh = (e.volts * e.megamp) / 3.60;
	    		e.aekwh += tkwh;
	    		s.sumaekwh += tkwh;
	    		t.sumaekwh += tkwh;
				}
				d.sumaevolt += e.volts;
				d.sumaeamp += e.megamp;
				d.aedur++;
   		} 
			else
	 		{	       /* tension is high!  */

			if(e.volts < p.aevoltage) {
	    		RESETBIT(e.pcflags,PSDOAE);
	    		if(d.countaevolt && d.countaevolt < p.aehivoltcount)
		    		{	       /* it is not the real thing */

		    		SETBIT(e.pcflags,PSDOAE);
		    		SETBIT(d.event2,PSDAE);
		    		d.countaevolt = 0;
	    		}
				} 
			else 
	 		{

		/* no question about it, we have a brand new
		anode effect which we must label, classify, and otherwise deal with */

	    		if(++d.countaevolt == p.aehivoltcount) {
				SETBIT(d.event2,TOAE);
				RESETBIT(e.pcflags,PSDOAE);
				SETBIT(e.pcflags,AEMAN+AETFAIL+OFFCONTROL+RING);
				initaet(0x20);	  /* mark manae */
				s.nmanaes++;
				t.nmanaes++;
				if(!TESTBIT(p.scflags,ENFEED) || TESTBIT(e.feedflags,FASTFD))
		    		initaet(0x50);   /* mark an induced ae */
				else
		    		initaet(0x10);   /* mark a plain old ae */
	    		}
				}
 		}
		}
	}
}


/*--------------------------- SWSTATUS ---------------------------
	to establish an individual switch status:

		if it was off and is now off = case OFF_OFF,
		if it was off and is now on  = case OFF_ON,
		if it was on and is now off  = case ON_OFF,
		if it was on and is now on   = case ON_ON.
-----------------------------------------------------------------*/

short swstatus(port,lastport,sw)
short port, lastport, sw;
{
    if(!TESTBIT(lastport,sw) && !TESTBIT(port,sw))
	return(OFF_OFF);
    if(!TESTBIT(lastport,sw) && TESTBIT(port,sw))
	return(OFF_ON);
    if(TESTBIT(lastport,sw) && !TESTBIT(port,sw))
	return(ON_OFF);
    if(TESTBIT(lastport,sw) && TESTBIT(port,sw))
	return(ON_ON);
}


/*-------------------------- MODESW ---------------------------
	to check Auto/Manual Switch and update some values
	when the mode changes from auto to manual or to auto.

	called at interrup level

--------------------------------------------------------------*/

void modesw()
{
    static int manualtimer;		/* REV 3.2 */

    switch(swstatus(d.port0,d.lastport0,MANUALSW)) {

    case OFF_ON: /* from manual mode to auto */
	manualtimer = 0;		/* REV 3.2 */
	RESETBIT(e.pcflags,ONMAN);
	if(!TESTBIT(e.pcflags,AETFAIL) ||
	 !TESTBIT(e.voltflags,LONGNOISE+MOTORTO) ||
	 !TESTBIT(e.feedflags,BEAMSTUCK+LOAIR) ||
	 !TESTBIT(p.scflags,POTOUT+BAKING)) {
	    nominal(1);
	    SETBIT(d.event1,TOAUTO);
	}
	RESETBIT(e.pcflags,MHIV+MLOV);
	d.slopedelay = p.mancalcdelay;
	break;

    case ON_OFF: /* from auto mode to manual */
	manualtimer = 0;		/* REV 3.2 */
	SETBIT(e.pcflags,ONMAN);
	if(TESTBIT(e.feedflags,ONSEARCH)) {
	    RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
	    SETBIT(e.feedflags,SEARCHSTOP);
	    SETBIT(d.event3,SSTOMAN);
	    RESETBIT(e.feedflags,SEARCHREQ);
	    d.timesearch = MAX(d.timesearch,p.cancsearchtime);
	    d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
	    setaesper(0x80);
	}
	nominal(2);
	initnoise(FALSE);
	SETBIT(d.event1,TOMAN);
	break;

    case OFF_OFF:						   /* REV 3.2 */
       if(!TESTBIT(p.scflags,POTOUT) && !TESTBIT(p.scflags,BAKING))/* REV 3.2 */
	    if(p.maxtimeonman)					   /* REV 3.3 */
		if(!(manualtimer = ++ manualtimer%(p.maxtimeonman*60)))
		    SETBIT(e.pcflags,RING);			   /* REV 3.2 */
       break;							   /* REV 3.2 */

    default:
	break;

    }
}


/*------------------------------- DOBS ----------------------------
	to process stuck breaker beam problem...

	when which is FALSE, the condition is checked.
	when which is TRUE, an attempt is made to clear the condition.

	called at interrupt level and normal level

-----------------------------------------------------------------*/

void dobs(which)
short which;
{
    static short ret, stepbs;
    short opposite;

    if(TESTBIT(e.pcflags,OFFCONTROL+ONTAP) || TESTBIT(e.feedflags,LOAIR))
	return;
    if(!which) {	       /* detect */

	if(!TESTBIT(e.feedflags,BEAMSTUCK)) {
	    if(!(d.countbs = ++d.countbs % p.timeforbs)) {
		SETBIT(e.feedflags,BEAMSTUCK);
		if(TESTBIT(e.teorde,TEBRK))
		    SETBIT(d.event4,BSTE);
		else
		    SETBIT(d.event4,BSDE);
		nominal(2);
		initnoise(FALSE);
		d.countbstries = 0;
		d.bsdelay = 1;
		stepbs = 0;
	    }
	    return;
	}
    } else {	       /* correct on a timed basis */

	if(d.bsdelay <= 0) d.bsdelay = 1 ;
	if(--d.bsdelay)
	    return;
	switch(stepbs) {
	case 0: /* turn the air on */

	    dot(OUTS,AIRCHAN,AIR);
	    d.countbsbreak = p.bscounts;
	    d.bsdelay = p.airtime;
	    stepbs = 1;
	    break;
	case 1:  /* do bscounts breaks */

	    opposite = e.teorde ^ TEDUMP+DEDUMP+TEBRK+DEBRK;
	    dot(OUTS,TEDE,opposite & TEBRK+DEBRK);
	    d.outimer = p.bsbrktime;
	    d.bsdelay = p.bswaitime + p.bsbrktime / 10;
	    if(!--d.countbsbreak)
		stepbs = 2;
	    break;
	case 2:  /* check for ok or further tries */

	    if(!TESTBIT(d.port0,BEAMSW)) {
		RESETBIT(e.feedflags,BEAMSTUCK);
		SETBIT(d.event4,OKBS);
		nominal(1);
	    } else if(!(d.countbstries = ++d.countbstries % p.bstries)) {
		if(TESTBIT(e.teorde,TEBRK))
		    SETBIT(d.event4,BSTE);
		else
		    SETBIT(d.event4,BSDE);
	    } else {
		d.bsdelay = 1;
		stepbs = 0;
	    }
	    break;
	default:
	    break;
	}
    }
}


/*----------------------------- DOTAPSW -------------------------------
	a few manipulations about the tap switch.

	based on detected changes of the tapping switch position, and
	current pc control status...

	called at interrupt level

----------------------------------------------------------------------*/

void dotapsw()
{
    flag totap, offtap;
    static short    swtimer;	/* REV 3 */

    totap = offtap = FALSE;

    switch(swstatus(d.port0,d.lastport0,TAPSW)) {

    case OFF_ON:	 /* OFF -> ON */
	if(TESTBIT(e.pcflags,OFFCONTROL))
	    break;
	    d.tapsw ++; 	   /* heatbal, switch off to on */
				d.sum_n_taps ++;
	if(!(swtimer = p.switchontime)) /* REV 3 */
	    totap = TRUE;
	break;

    case ON_OFF:	 /* ON -> OFF */
	if(TESTBIT(e.pcflags,ONTAP) && !TESTBIT(e.pcflags,FLASHTAP))
	    offtap = TRUE;
	else
	    RESETBIT(e.pcflags,FLASHTAP);
	swtimer = 0;		/* REV 3 */
	break;

    case ON_ON:  /* ON -> ON */
	if(swtimer && --swtimer)	/* REV 3*/
	    break;			/* REV 3*/
	if(TESTBIT(e.pcflags,OFFCONTROL))
	    break;
	else if(!TESTBIT(e.pcflags,ONTAP+FLASHTAP))
	    totap = TRUE;
	break;

    case OFF_OFF:
	break;
    }
    if(totap && TESTBIT(p.scflags,ENTAP)) {
	SETBIT(e.pcflags,ONTAP);
	initnoise(3);
	if( ! TESTBIT(e.feedflags,FASTFD+AEFD)) {
	    if(TESTBIT(e.feedflags,ONSEARCH)) {
		RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
		SETBIT(e.feedflags,SEARCHSTOP);
		SETBIT(d.event3,SSTOTAP);
		SETBIT(e.feedflags,FASTFD);
		d.countmaxdumps = p.altdumpsmax;
		setfeed(0) ;
		RESETBIT(e.feedflags,SEARCHREQ);
		d.timesearch = MAX(d.timesearch,p.cancsearchtime);
		setaesper(0x80);
	    }
	}
	d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
	SETBIT(d.event2,TOTAP);
	RESETBIT(e.voltflags,LONOISE+HINOISE+LONGNOISE+ONSTABIL);
	d.taptimer = 0;
	RESETBIT(e.feedflags,BEAMSTUCK);
    } else if(offtap) {
	d.slopedelay = p.tapcalcdelay;
	RESETBIT(e.pcflags,ONTAP);
	SETBIT(d.event2,ENDTAP);
	if(TESTBIT(e.pcflags,ONACDC)) {
	    d.acdoffset = 0;
	    d.offsetacd = p.tapacdoffset;
	    d.acdrampontimer = p.taprampontime;
	    d.acdholdtimer = p.tapholdtime;
	    d.acdrampofftimer = p.taprampofftime;
	    d.ramponinc = d.offsetacd / p.taprampontime;
	    d.rampoffdec = d.offsetacd / p.taprampofftime;
	}
	nominal(1);
    }
}


/*----------------------------- DOSETSW ---------------------------
	more manipulations but about the anode set switch.

	anode set switch position is handled like the tap switch above.

	called at interrupt level

-----------------------------------------------------------------*/

void dosetsw()
{
    flag toset, offset;
    static short swtimer;   /* REV 3 */

    toset = offset = FALSE;
    switch(swstatus(d.port0,d.lastport0,ANODESETSW)) {

    case OFF_ON:	 /* OFF -> ON */
	if(TESTBIT(e.pcflags,OFFCONTROL))
	    break;
	    d.setsw ++; 	   /* heatbal, switch off to on */
	if(!(swtimer = p.switchontime)) {  /* REV 3 */
	    if(TESTBIT(p.scflags,ENANSET)) {			   /* REV 3.3 */
		RESETBIT(e.feedflags,SEARCHREQ);
		d.timesearch = MAX(d.timesearch,p.setsearchtime);  /* REV 3.3 */
	    }
	    toset = TRUE;
	}
	break;

    case ON_OFF:	 /* ON -> OFF */
	if(TESTBIT(e.pcflags,ONSET) && !TESTBIT(e.pcflags,FLASHSET))
	    offset = TRUE;
	else
	    RESETBIT(e.pcflags,FLASHSET);
	break;

    case ON_ON:  /* ON -> ON */
	if(swtimer && --swtimer)	/* REV 3*/
	    break;			/* REV 3*/
	if(TESTBIT(e.pcflags,OFFCONTROL))
	    break;
	else if(!TESTBIT(e.pcflags,ONSET+FLASHSET))
	    toset = TRUE;
	if(TESTBIT(p.scflags,ENANSET)) {			  /* REV 3.3 */
	    RESETBIT(e.feedflags,SEARCHREQ);
	    d.timesearch = MAX(d.timesearch,p.setsearchtime);	  /* REV 3.3 */
	}
	break;

    case OFF_OFF:
	break;
    }
    if(toset && TESTBIT(p.scflags,ENANSET)) {
	SETBIT(e.pcflags,ONSET);
	initnoise(3);

/* Feed pot immediately at fast feed rate if not already on fastfeed
or aepfeed */

	if( ! TESTBIT(e.feedflags,FASTFD+AEFD)) {
	    if(TESTBIT(e.feedflags,ONSEARCH)) {
		RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
		SETBIT(e.feedflags,SEARCHSTOP);
		SETBIT(d.event3,SSTOSET);
		SETBIT(e.feedflags,FASTFD);
		d.countmaxdumps = p.altdumpsmax;
		setfeed(0);
		setaesper(0x80);
	    }
	}
	d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
	SETBIT(d.event2,TOSET);
	RESETBIT(e.voltflags,LONOISE+HINOISE+LONGNOISE+ONSTABIL);
	d.setimer = 0;
	d.nsetting++;
	d.hb_nsetting++;
    } else if(offset) {
	d.slopedelay = p.setcalcdelay;
	RESETBIT(e.pcflags,ONSET);
	SETBIT(d.event2,ENDSET);
	nominal(1);
	if(TESTBIT(e.pcflags,ONACDC)) {
	    d.acdoffset = 0;
	    d.offsetacd = p.setacdoffset;
	    d.acdrampontimer = p.setrampontime;
	    d.acdholdtimer = p.setholdtime;
	    d.acdrampofftimer = p.setrampofftime;
	    d.ramponinc = d.offsetacd / p.setrampontime;
	    d.rampoffdec = d.offsetacd / p.setrampofftime;
	}
    }
}


/*--------------------------- DOMOTAIRSW --------------------------
	handling jack motor time-out and loair switches.

	the transition from ON to OFF or OFF to ON is used to reset
	or set MOTORTO and/or LOAIR flagns.

	called at interrupt level

-----------------------------------------------------------------*/

void domotairsw()
{
    switch(swstatus(d.port1,d.lastport1,MOTORTOSW)) {
    case OFF_OFF:
    case ON_ON:
	break;
    case OFF_ON:
	SETBIT(e.voltflags,MOTORTO);
	SETBIT(d.event6,MOTORTOUT);
	break;
    case ON_OFF:
	RESETBIT(e.voltflags,MOTORTO);
	SETBIT(d.event6,MOTOROK);
	nominal(2);
	break;
    }
    switch(swstatus(d.port1,d.lastport1,LOAIRSW)) {
    case OFF_OFF:			 /* reverse of above cases */
    case ON_ON:
	break;
    case ON_OFF:
	SETBIT(e.feedflags,LOAIR);
	SETBIT(d.event3,LOAIRNOW);
	break;
    case OFF_ON:
	RESETBIT(e.feedflags,LOAIR);
	SETBIT(d.event3,LOAIROK);
	break;
    }
}


/*----------------------------- DODUMPSW --------------------------
	to cumulate total and manual ore dump weights,

	manual dumps occur when pc is not doing the outputs.

	called at interrupt level

------------------------------------------------------------------*/

void dodumpsw()
{
    switch(swstatus(d.port0,d.lastport0,TEDUMPSW+DEDUMPSW)) {
    case OFF_OFF:
    case ON_OFF:
    case ON_ON:
    break;

    case OFF_ON: /* transition from OFF to ON */
		if(!TESTBIT(d.port0,MANUALSW))
			{
		/* nb switch is on when on auto */
		SETBIT(d.event4,MANDUMP);
		s.manore += p.dumpweight;
		t.manore += p.dumpweight;
		d.slopedelay = p.manorecalcdelay;
		}

      d.hbore += p.dumpweight;
      d.pc_hbore += p.dumpweight;
      d.sumdumps++;
      s.totalore += p.dumpweight;
      t.totalore += p.dumpweight;
   break;
	}
}


/*------------------------------ SENSORS --------------------------
	to read process digital switches, and do a lot of checking.
-------------------------------------------------------------------*/

void sensors()
{
int perr;
	fpini();
	while(1)
	{

		 sc_tsuspend(0,0,&perr);
    d.lastport0 = d.port0;
    d.port0 = din(SWSA,0,7);
    d.lastport1 = d.port1;
    d.port1 = din(SWSB,0,3);
/*  if(d.port0 != d.lastport0)			REV 3.2 */
		 modesw();
    if(TESTBIT(d.port0,BEAMSW) && TESTBIT(e.feedflags,ONFEED) &&
     !TESTBIT(d.outputs,TEBRK+DEBRK) && !TESTBIT(e.feedflags,BEAMSTUCK))
				dobs(FALSE);
    else
				d.countbs = 0 ;
    dotapsw();
    dosetsw();
    domotairsw();
    dodumpsw();
		}
}


/*---------------------------- DOJACKSW ----------------------------
      Prime module function is to calculate acd changes. Also :
	to count manual raise or lower jack actions.
	module entered every 100 ms from timing().
	acd is adjusted for shaft rotation after a requested, or detected
	output time + 10 decisec, to ensure getting all movement.

	executes at interrupt level

------------------------------------------------------------------*/

void dojacksw()
{
    static short  direction, dirmask, port0, lastport0, lastflags;
    float	 shftrevs;

/* The saved shaft counter must be updated, without modifying the acd if there
is a beam raise operation. The module is also exited. */

    switch(swstatus(e.voltflags,lastflags,RSBEAM))
	 {
    case OFF_OFF:	 /* OFF -> OFF */
	lastflags = e.voltflags ;
	break;
    case OFF_ON:	 /* OFF -> ON */
	lastflags = e.voltflags ;
	return ;			    /* RETURN <<<<< */
	break;
    case ON_OFF:	 /* ON -> OFF */
	lastflags = e.voltflags ;
	d.shaftcounter = evread(5);
	break;
    case ON_ON:  /* ON -> ON */
	lastflags = e.voltflags ;
	return ;			   /* RETURN <<<<< */
	break;
    }

/*
    Check shaft counter (ie calculate pot acd ) when RAISESW or LOWERSW is
    activated or for 1 sec after switches turned off ('e.shaftime' = 0)
*/
    lastport0 = port0;
    port0 = din(SWSA,0,7);

    switch(swstatus(port0,lastport0,RAISESW+LOWERSW))
	 {
    case OFF_OFF:	 /* OFF -> OFF */

/*	while in run-on period - continually calculate acd		*/
	if(e.shaftime)	{
	    d.savshaftcounter = d.shaftcounter;
	    d.shaftcounter = evread(5);
	    shftrevs = (d.shaftcounter - d.savshaftcounter) * direction;
	    e.acd += shftrevs * p.gearfactor;
	    if( ! (--e.shaftime)) {
		dirmask = 0 ;
		direction = 0 ;
	    }

/*	otherwise - ignore any extraneous "noise" pulses                */
	} else {
	    d.shaftcounter = evread(5);
	}
	break;

    case OFF_ON:	 /* OFF -> ON count transition */
/*	if(TESTBIT(d.jackouts,RAISE+LOWER))
	    break;
*/
	if(TESTBIT(port0,RAISESW))
		  {
	    dirmask = RAISESW ;
	    direction = 1;
	    if( ! TESTBIT(port0,MANUALSW))
				{

	    /* nb switch is on when on auto */

		SETBIT(d.event4,MANRAISE);
		s.nmanraise++;
		t.nmanraise++;
		s.tmanraise++;
		t.tmanraise++;
	    }
	}
		  else
		  {
	    dirmask = LOWERSW ;
	    direction = -1 ;
	    if( ! TESTBIT(port0,MANUALSW))
				{

	    /* nb switch is on when on auto */

		SETBIT(d.event4,MANLOWER);
		s.nmanlower++;
		t.nmanlower++;
		s.tmanlower++;
		t.tmanlower++;
	    }
	}
	break;

    case ON_OFF:	 /* ON -> OFF movement is started */
	d.savshaftcounter = d.shaftcounter;
	d.shaftcounter = evread(5);
	shftrevs = (d.shaftcounter - d.savshaftcounter) * direction;
	e.acd += shftrevs * p.gearfactor;
	e.shaftime = 10;	/* initialize @ 1.0 sec */

	/* now delay smoothed resistance calculation */

	d.slopedelay = p.jackcalcdelay;
	break;

    case ON_ON:  /* ON -> ON  */

	if(TESTBIT(port0,RAISESW))
				{     /* anode raise */
	    if( ! TESTBIT(dirmask,RAISESW))
					{
		d.savshaftcounter = d.shaftcounter;
		d.shaftcounter = evread(5);
		shftrevs = (d.shaftcounter -
			d.savshaftcounter) * direction;
		e.acd += shftrevs * p.gearfactor;
		dirmask = RAISESW ;
		direction = 1;
		}
	    if( ! TESTBIT(port0,MANUALSW))
					{
	    /* nb switch is on when on auto */
					s.tmanraise++;	    /* REV 3 */
	       t.tmanraise++;	   /* REV 3 */
		}
			}
				else
				{			     /* anode lower */
	    if( ! TESTBIT(dirmask,LOWERSW))
					{
		d.savshaftcounter = d.shaftcounter;
		d.shaftcounter = evread(5);
		shftrevs = (d.shaftcounter - d.savshaftcounter) * direction;
		e.acd += shftrevs * p.gearfactor;
		dirmask = LOWERSW ;
		direction = -1;
		}
	    if( ! TESTBIT(port0,MANUALSW)) {

		    /* nb switch is on when on auto */

/*		s.nmanlower++;	    REV 3
		t.nmanlower++;
*/
		s.tmanlower++;	    /* REV 3 */
		t.tmanlower++;	    /* REV 3 */
	    }
	}
/*	if(TESTBIT(d.jackouts,RAISE+LOWER))
	    break;
*/		  default:
	break;
    }
}


/*---------------------- OFF_CONTROL_ACKN --------------------------
      Makes off control / bell cancellation when ofc_ack button hit.
       module entered every 0.1 sec from timing(). 14/10/88 GIB
------------------------------------------------------------------*/

void off_control_ackn()
{

    if( din(SWSB,1,1)) {
	if(TESTBIT(e.voltflags,XSRAISE+XSLOWER)) {
	    d.tconsecraises = d.tconseclowers = 0 ;
	    RESETBIT(e.voltflags,XSRAISE+XSLOWER);
	}
	if (TESTBIT(e.pcflags,OFFCONTROL)) {
	    RESETBIT(e.pcflags,OFFCONTROL+AETFAIL+RING);
	    SETBIT(d.event5,OFCOK);
	    RESETBIT(e.feedflags,SEARCHREQ);
	    d.timesearch = MAX(d.timesearch,p.ofcsearchtime);
	}
	RESETBIT(e.pcflags,RING);
	RESETBIT(e.feedflags,BEAMSTUCK);
    }
}
