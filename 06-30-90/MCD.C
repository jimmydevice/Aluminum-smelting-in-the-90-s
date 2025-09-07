/*------------------------------------------------- MODULE MCD.C
	:ts=2
	to handle keyboard input, and do display output.
	to the final comprehensive version...  28/12/89
--------------------------------------------------------------*/

#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"
#include "8255.h"
#include <ctype.h>			
#include <pacmth.h>		/* PACLIB math header */

#define REVISION "VTXHBAL 19/06/90 1.0"
#define XTOI(a,b) ((isdigit(a) ? a-0x30 : a-0x37)*0x10 + (isdigit(b) ? b-0x30 : b-0x37))

		/*-------------------------------------------------------------
		|  these variables are used locally in tbe pcd module.        |
		|  They are not accessible through SC communications          |
		-------------------------------------------------------------*/
static short which, cdelay, rdelay, pvalue, value, nodisplay, request;
static flag waiting, warning, refresh, movflag, index, coraflag;
short devlist[] = {1,1};
char *strcpy();
static char display[20];
static int display_locked;

/*------------------------- DISPLAYIT --------------------------
   to output the encoded display on the D220A display.
	 using IEEE 488 channel as a parallel bus.
----------------------------------------------------------------*/

void displayit(cursor, buffer)

short cursor;
char buffer[];
{
int i,j,perr;
 sc_spend(display_locked,0L,&perr);    // wait for available display
    for(i=0;buffer[i];i++)           // copy stuff at cursor for display
       display[cursor++] = buffer[i]; // into the display buffer
    for(i=0;i<20;i++)
		 {
       outp(PPI_ANLG_A, display[i] & 0xDf);       
       outp(PPI_ANLG_A, display[i] | 0x20);       
       for(j=0;j<100;j++);
    }
 sc_spost(display_locked,&perr); // tell above, we are done. ( semaphore )
}


/*----------------------------- DONEW ---------------------------
   to display volts & refresh the selected variable display.

		   format 1 = ddd.f	  format 2 = dd.ff
		   format 3 = d.fff	  format 4 = dddd
		   format 5 = hh.mm.ss - used for time of day.
-----------------------------------------------------------------*/

void donew(format,cursor)
short format, cursor;
{
    char buffer[8];

    switch (format) {
    case 1:
				sprintf(buffer,"%4d",value);
				buffer[2] |= 0x80;
				break;
    case 2:
				sprintf(buffer,"%04d",value);
				buffer[1] |= 0x80;
				break;
    case 35:
				sprintf(buffer,"%04d",ABS(value));
				buffer[0] = 0xAD;
				break;
    case 3:
				sprintf(buffer,"%04d",value);
				buffer[0] |= 0x80;
				break;
    case 4:
				sprintf(buffer,"%4d",value);
				break;
    case 5:
				sprintf(buffer,"%02d%02d%02d",time.hrs,time.min,time.sec);
				buffer[1] |= 0x80;
				buffer[3] |= 0x80;
				break;
    default:
				break;
    }
    displayit(cursor, buffer);
}


/*---------------------------- VALUES --------------------------
   to set up for keyboard selection display:
	   value = the current content of the selection,
		 it is displayed according to format, and will come back
		 in cdelay seconds whenever value is different from pvalue,
		 the previous value.
----------------------------------------------------------------*/

void values()
{
    short format, hr, min;
    char showt[18];

    switch (which) {
	/*--------------------------------------------------
	|  which is the assigned positional number of the  |
	|  keyboard selected "button". The convention is:  |
	---------------------------------
	|  1 |	7 | 13 | 19 | 25 | 31 |--
	|  2 |	8 | 14 | 20 | 26 | 32 |--
	|  3 |	9 | 15 | 21 | 27 | 33 |--
	|  4 | 10 | 16 | 22 | 28 | 34 |--
	|  5 | 11 | 17 | 23 | 29 | 35 | 60 | 61 | 62 |
	|  6 | 12 | 18 | 24 | 30 | 36 |      69      |
	----------------------------------------------*/
    case 1:
				if(e.megamp < 0.10001) 
					{
	    		value = (e.megamp + 0.000005) * 100000;
	    		format = 2;
					} 
				else 
					{
	    		value = (e.megamp + 0.00005) * 10000;
	    		format = 1;
					}
			cdelay = 1;
			break;
    case 2:
				if(d.cfeed < 0.10001) 
					{
	    		value = (d.cfeed + 0.000005) * 100000;
	    		format = 2;
					} 
				else 
					{
	    		value = (d.cfeed + 0.00005) * 10000;
	    		format = 1;
					}
			cdelay = 2;
			break;
    case 3:
				if(e.resistance >= 100) {
	    			value = (e.resistance+0.0005) * 10;
	    			format = 1;
				} else {
	    			value = (e.resistance+0.0005) * 100;
	    			format = 2;
				}
				cdelay = 1;
				break;
    case 4:
				value = (e.smoothres+0.0005) * 100;
				format = 2; cdelay = 1;
				break;
    case 5:
				value = (e.smoothslope+0.0005) * 1000;
				if(value >= 0)
	    			format = 3;
				else
	    			format = 35;
				cdelay = 1;
				break;
    case 6:
				value = (e.restarget+0.0005) * 100;
				format = 2; cdelay = 2;
				break;
    case 7:
				value = (e.hifrnoise+0.0005) * 1000;
				format = 3; cdelay = 2;
				break;
    case 8:
				value = (e.lofrnoise+0.0005) * 1000;
				format = 3; cdelay = 2;
				break;
    case 9:
				value = p.nomce * 10000;
				format = 2; cdelay = 2;
				break;
    case 10:
				if(TESTBIT(p.scflags,ENAVC))
	    			value = e.avcdelay;
				else if(TESTBIT(p.scflags,ENACDC))
	    			value = e.acdcdelay;
				format = 4; cdelay = 1;
				break;
    case 11:
				value = e.timelastraise;
				format = 1; cdelay = 4;
				hr = e.whenlastraise / 60;
				min = e.whenlastraise % 60;
				sprintf(showt," UP  @%02d:%02d",hr,min);
				displayit(4,showt);
				break;
    case 12:
				value = e.timelastlower;
				format = 1; cdelay = 4;
				hr = e.whenlastlower / 60;
				min = e.whenlastlower % 60;
				sprintf(showt," DWN @%02d:%02d",hr,min);
				displayit(4,showt);
				break;
    case 13:
				value = (e.fpct24h+0.05) * 10;
				format = 1; cdelay = 4;
				break;
    case 14:
				value = (e.fpct+0.05) * 10;
				format = 1; cdelay = 4;
				break;
    case 15:
				value = e.feedtime - e.feedtimer;
				format = 4; cdelay = 1;
				break;
    case 16:
				value = (e.baselevelres+0.0005) * 100;
				format = 2; cdelay = 2;
				break;
    case 17:
				value = e.searchtimer;
				format = 4; cdelay = 4;
				break;
    case 18:
				rdelay = cdelay = 4;
				hr = d.timesincelastsearch / 60;
				min = d.timesincelastsearch % 60;
				sprintf(showt," SEARCH @ %02d:%02d",hr,min);
				displayit(0,showt);
				return;
 	 case 19:
				value = (e.fpct1h+0.05) * 10;
				format = 1; cdelay = 4;
				break;
    case 20:
				value = (e.aetimer + 3) / 6;
				format = 1; cdelay = 2;
				break;
    case 21:
				value = (e.acd+0.0005) * 100;
				format = 2; cdelay = 2;
				break;
    case 22:
				value = (p.baseacdtarget+d.acdoffset+0.0005) * 100;
				format = 2; cdelay = 2;
				break;
    case 23:
				value = d.kwh24h * 10;
				format = 1; cdelay = 4;
				break;
    case 24:
				value = d.seconds; format = 5; cdelay = 1;
				break;
    case 25:
				value = mv.probemv[d.pindex];
				format = 4; cdelay = 4;
				d.pindex++;
				if(d.pindex > 26)
	    			d.pindex = 1;
				break;
    case 26:
				value = mv.tcs[index-1];
				format = 4; cdelay = 4;
				break;
    case 60:
				value = (d.r_target+0.0005) * 100;
				format = 2; cdelay = 2;
				break;
    default:
				value = 0; format = 4; cdelay = 4;
				break;
  }
  if(value != pvalue)
	 	{
			donew(format,0);
			pvalue = value;
			rdelay = cdelay;
    }
    refresh = FALSE;
}


/*----------------------------- STEXT -----------------------------
   to encode and display directly the variable display text.

	 values() produces digital values for the four-left postions,
	 stext() produces the appropriate textual description. They
	 occupy the next eleven display positions.
	 NOTE: pot voltage ALWAYS occupy the rightmost four postions.

	called at interrupt level AND normal level

-------------------------------------------------------------------*/

void stext()
{
    char buff[14];

    switch(which) {
    case 1:
	displayit(4," KILO AMP   ");
	break;
    case 2:
	displayit(4," KILO AMP-H ");
	break;
    case 3:
	displayit(4," RESISTANCE ");
	break;
    case 4:
	displayit(4," SMOOTH RES ");
	break;
    case 5:
	displayit(4," SMTH SLOPE ");
	break;
    case 6:
	displayit(4," TARGET RES ");
	break;
    case 7:
	displayit(4," HIFR NOISE ");
	break;
    case 8:
	displayit(4," LOFR NOISE ");
	break;
    case 9:
	displayit(4," NOMINAL CE ");
	break;
    case 10:
	if(TESTBIT(p.scflags,ENAVC))
	    displayit(4," SEC TO AVC ");
	else if(TESTBIT(p.scflags,ENACDC))
	    displayit(4," SEC TO ACD ");
	break;
    case 11:
    case 12:
	break;
    case 13:
	displayit(4," FD RTE 24H ");
	break;
    case 14:
	displayit(4," FD RTE NOW ");
	break;
    case 15:
	displayit(4," SEC TO FD  ");
	break;
    case 16:
	displayit(4," SEARCH RES ");
	break;
    case 17:
	displayit(4," MIN SEARCH ");
	break;
    case 18:
	break;
    case 19:
	displayit(4," FD RTE HR  ");
	break;
    case 20:
	displayit(4," HRS NO AE  ");
	break;
    case 21:
	displayit(4," ACD NOW-CM ");
	break;
    case 22:
	displayit(4," TARGET ACD ");
	break;
    case 23:
	displayit(4," AVG POT KW ");
	break;
    case 25:
	sprintf(buff," PROBE #%02d ",d.pindex);
	displayit(4,buff);
	break;
    case 26:
	sprintf(buff," COUPLE #%02d ",index);
	displayit(4,buff);
	break;
	case 60:		/*  display heatbal res_target */
	displayit(4," HB TGT RES ");
	break;
    default:
	displayit(4,"            ");
	break;
    }
    pvalue = -10;
    rdelay = 1;
    values();
}


/*--------------------------- WTEXT ---------------------------
	to encode and display warning display text.
	priority of selection is top to bottom...
	the first encountered flagged condition is displayed.
	Detection of flags is done in vdisplay().

	called at interrupt level

---------------------------------------------------------------*/

void wtext()
{
    if(nodisplay)			/* REV 3 */
	return; 			/* REV 3 */

    if(TESTBIT(e.pcflags,AETFAIL)) {
	displayit(0," AET FAILED     ");
	d.message = 20;
    } else if(TESTBIT(e.voltflags,RESLO)) {
	displayit(0," LO AVC RES     ");
	d.message = 3;
    } else if(TESTBIT(e.voltflags,RESHI)) {
	displayit(0," HI AVC RES     ");
	d.message = 3;
    } else if(TESTBIT(e.feedflags,ACDHI)) {
	displayit(0," HIGH ACD       ");
	d.message = 21;
    } else if(TESTBIT(e.feedflags,ACDLO)) {
	displayit(0," LOW  ACD       ");
	d.message = 21;
    } else if(TESTBIT (e.voltflags,XSNOISE)) {
	displayit(0," XSIVE NOISE    ");
	d.message = 8;
    } else if(TESTBIT(e.pcflags,MHIV)) {
	displayit(0," HI RES ON MAN  ");
	d.message = 3;
    } else if(TESTBIT(e.pcflags,MLOV)) {
	displayit(0," LO RES ON MAN  ");
	d.message = 3;
    } else if(TESTBIT(e.voltflags,XSRAISE)) {
	displayit(0," XS RAISES      ");
	d.message = 3;
    } else if(TESTBIT(e.voltflags,XSLOWER)) {
	displayit(0," XS LOWERS      ");
	d.message = 3;
    } else if(TESTBIT(e.feedflags,BEAMSTUCK)) {
	displayit(0," STUCK BEAM     ");
    } else if(TESTBIT(e.voltflags,MOTORTO)) {
	displayit(0," MOTOR TIMEOUT  ");
    } else if(TESTBIT(e.feedflags,LOAIR)) {
	displayit(0," LOW AIR        ");
    } else if(TESTBIT(e.voltflags,RSBEAM)) {
	displayit(0," BEAM RAISING   ");
    }
    refresh = TRUE;
}


/*--------------------------- VDISPLAY -------------------------
   periodic voltage variable, and warning display.
		 when what = TRUE the pot voltage is displayed,
		 otherwise the selected variable or warning value and/or
		 message is displayed.

	called at interrupt level

----------------------------------------------------------------*/

void vdisplay()
{
short what;
	 int perr,i;
  short format;
  static short themessage;	      /* until keyboard avail */
  static short savemsg, countime;
	 fpini();
  display_locked = sc_screate(1,1,&perr);  // create a semiphore for display
  what = TRUE;
  sc_delay(50L); // wait for display to get ready
while(1)
{
	sc_tsuspend(0,0,&perr);
	for(i=0;i<2;i++)
	{
 	if(what) 
 		{													 	/* show voltage on the display */
			if(e.volts >= 10.0)
				{
  			value = (e.volts+0.05) * 10;
  			format = 1;
				} 
			else 
				{
 	 			value = (e.volts + 0.0005) * 1000;
  			format = 3;
				}
			donew(format,16);
 		} 
		else
 		{	       /* show a warning, or an updated variable */
 		if(nodisplay)
  		nodisplay--;
 		if(TESTBIT(e.pcflags,AETFAIL+MHIV+MLOV) ||
 			TESTBIT(e.feedflags,BEAMSTUCK+LOAIR+ACDHI+ACDLO) ||
 			TESTBIT(e.voltflags,
 			RESLO+RESHI+XSNOISE+XSRAISE+XSLOWER+MOTORTO+RSBEAM))
 			warning = TRUE;
 		else
 			warning = FALSE;

 		if(warning)
 			{			/* there is a warning, but show it only on odd seconds */
 			if(ODDEVEN(d.seconds)) 
 				{
 				wtext();	/* on odd second */
					what = TRUE;
 				break;
 				}
 			}
 		if(d.message != themessage)
 			{													/* a change of message, update the text */
 			themessage = which = d.message;
 			stext();
 			} 
 		else 
 			if(rdelay)
 				{												/* the same message, check timing */
     		if(!--rdelay) 
 					{
 					rdelay = cdelay;
 					if(!nodisplay) 
 						{
 						if(refresh)
 							stext();
 						else
 						values();
 						}
						}
					}
 			}
			  if(i == 0 )
				{
					what = FALSE;
				}
				else
					what = TRUE;

			}	// end of loop
 	}	// forever
}


/*----------------------- FUNCTIONS ---------------------------
	to dispose of keyboard functions requests.
	It is not as complicated as it looks if each case (function)
	is looked at separately...
	the request cases correspond to the keyboard key positions.
---------------------------------------------------------------*/

short functions(buffer)
char buffer[];
{
    flag nodiag;
    char buff[17];
    short i, idata, sw, inputs;
    static short direction, cora;
    float rdata;

    idata = atoi(buffer);

    if(TESTBIT(e.pcflags,ONMAN+OFFCONTROL+AEMAN+ONSET+ONTAP+NODIAG))
	nodiag = TRUE;
    else
	nodiag = FALSE;
    switch(request) {
    case 26:	/* display specified thermocouple channel */
	index = atoi(buffer);
	if(index >= 1 && index <= 10) {
	    d.message = which = 26;
	    stext();
	    return (10);
	} else
	    break;

    case 27:  /* report bath additions */
	if(!coraflag)
		{
	    if(idata != 1 && idata !=3)
			break;
	    else
			cora = idata;
	    coraflag = TRUE;
	    return(10);
		}
	coraflag = FALSE;
	if(cora == 1)
		{
	   if ((idata < 0) || (idata > 100))  /* 6/10/88 GIB */
			{
			displayit(0," XS TRY AGAIN  ");
			refresh = TRUE;
			return (10);
		}
	   rdata = atoi(buffer);	    /* BUGFIX REV 3 */
	   d.cryaddns += rdata;
	   d.hb_cryaddns += rdata;
	   value = rdata;
	   displayit(4," KG CRYOLIT ");
	   donew(4,0);
	   SETBIT(d.event6,CRYADD);	    /* REV 3 */
		}
	else
		{
		if(cora == 3)
			{
			if ((idata < 0) || (idata >60))  /* 6/10/88 GIB */
				{
				displayit(0," XS TRY AGAIN  ");
				refresh = TRUE;
				return (10);
			}
			rdata = atoi(buffer);
		d.alf3addns += rdata;
		d.hb_alf3addns += rdata;
		value = rdata;
		displayit(4," KG ALF3    ");
		donew(4,0);
		SETBIT(d.event6,ALF3ADD);	    /* REV 3 */
			}
		}

	if(TESTBIT(e.feedflags,ONSEARCH))
		{
	    RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
	    SETBIT(e.feedflags,SEARCHSTOP);
	    SETBIT(d.event5,SSBATHADDN);
	    RESETBIT(e.feedflags,SEARCHREQ);
	    d.timesearch = MAX(d.timesearch,p.cancsearchtime);
	    d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
		}

	if( ! TESTBIT(e.feedflags,AEFD+FASTFD))
		{
	    SETBIT(e.feedflags,NOMINALFD) ;
	    e.feedtime = MIN(e.feedtime,p.nomfeedtime) ;
		}

	SETBIT(d.event4,MANBATH);
	d.slopedelay = p.addncalcdelay;
	coraflag = FALSE;
	return(10);

    case 28:  /* report oreing up */
	if (idata != 1)      /* 6/10/88 GIB */
	    break;
	if(TESTBIT(e.feedflags,ONSEARCH)) {
	    RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
	    SETBIT(e.feedflags,SEARCHSTOP);
	    SETBIT(d.event5,SSOREUP);
	    RESETBIT(e.feedflags,SEARCHREQ);
	    d.timesearch = MAX(d.timesearch,p.cancsearchtime);
	    d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
	}
	if( ! TESTBIT(e.feedflags,AEFD+FASTFD)) {
	    SETBIT(e.feedflags,NOMINALFD) ;
	    e.feedtime = MIN(e.feedtime,p.nomfeedtime) ;
	}
	SETBIT(d.event6,OREUP);
	d.slopedelay = p.oringcalcdelay;
	displayit(0," OK, ORED UP   ");
	return(10);

    case 29:  /* report unmetered alumina addditions */
	rdata = atoi(buffer);
	d.uhbore += rdata;
	d.pc_uhbore += rdata;
	d.wt_shift_al2o3 += rdata;
	s.totalore += rdata;
	displayit(4," KG ALUMINA ");
	value = rdata;
	donew(4,0);
	s.manore += rdata;
	t.totalore += rdata;
	t.manore += rdata;
	d.slopedelay = p.manorecalcdelay;
	return(10);

    case 30:	/* start/stop Beam Raising */
	if(TESTBIT(e.pcflags,OFFCONTROL)) {
	    displayit(0," CANT DO NOW   ");
	    refresh = TRUE;
	    return(10);
	}
	if(TESTBIT(p.scflags,ENBEAMRS)) {
	    if(idata == 8) {
		if(!TESTBIT(e.voltflags,RSBEAM)) {
		    SETBIT(d.event5,TOBEAMRS);
		    SETBIT(e.voltflags,RSBEAM);
		    RESETBIT(e.voltflags,ONNOISE);
		    SETBIT(e.pcflags,NODIAG);
		    if(TESTBIT(e.feedflags,ONSEARCH)) {
			RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
			d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
			d.countmaxdumps = p.altdumpsmax;
		    } else
			RESETBIT(e.feedflags,NOMINALFD);
		    if( ! TESTBIT(e.feedflags,FASTFD+AEFD)) {
			SETBIT(e.feedflags,FASTFD);
			d.countmaxdumps = p.altdumpsmax;
			setfeed(0) ;
		    }
		    d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
		    RESETBIT(e.feedflags,BEAMSTUCK);
		    d.beamraisetimer = p.beamraisetime;
		    RESETBIT(e.feedflags,SEARCHREQ);
		    d.timesearch = MAX(d.timesearch,p.beamraisetime);
		} else {
		    displayit(0,"ALREADY STARTED ");
		}
		refresh = TRUE;
		return(10);
	    } else if(idata == 0) {
		if(TESTBIT(e.voltflags,RSBEAM)) {
		    RESETBIT(e.feedflags,SEARCHREQ);
		    d.timesearch = MAX(d.timesearch,p.cancsearchtime);
		    SETBIT(d.event5,ENDBEAMRS);
		    RESETBIT(e.voltflags,RSBEAM);
		    RESETBIT(e.pcflags,NODIAG) ;
		    initnoise(1) ;
		    evload(5,p.lzero) ;
		    evstart(5) ;
		    d.savshaftcounter = d.shaftcounter = evread(5) ;
		} else {
		    displayit(0,"ALREADY STOPPED");
		}
		refresh = TRUE;
		return(10);
	    }
	}
	return (0);

    case 31:  /* keyboard start search request */
	if(!TESTBIT(p.scflags,ENSEARCH) ||
	 TESTBIT(e.feedflags,ONSEARCH+SEARCHREQ))
	    break;
	SETBIT(e.feedflags,SEARCHREQ);
	SETBIT(d.event2,KBSRCHREQ);
	d.timesearch = 1;
	displayit(0,"SEARCH REQUEST");
	refresh = TRUE;
	return(10);

    case 32:  /* request manual breaks */
	if (idata != 1 && idata != 3 )
	    break;
	if (nodiag || TESTBIT(e.feedflags,ONFEED)) {
	    displayit(0," CANT DO NOW   ");
	    refresh = TRUE;
	    return(10);
	}
	if(idata == 1) {
	    e.teorde = DEDUMP+DEBRK;
	    setfeed(1);
	    displayit(0," TE BREAKING    ");
	} else {
	    e.teorde = TEDUMP+TEBRK;
	    setfeed(1);
	    displayit(0," DE BREAKING    ");
	}
	refresh = TRUE;
	return (15);

    case 33:   /* request manual dumps */
	if (idata != 1 && idata != 3 && idata != 5 )
	    break;
	if ( nodiag || TESTBIT(e.feedflags,ONFEED)) {
	    displayit(0," CANT DO NOW   ");
	    refresh = TRUE;
	    return(10);
	}
	switch(idata) {
	case 1:
	    e.teorde = DEDUMP+DEBRK;
	    setfeed(2);
	    displayit(0," TE ORE DUMP    ");
	    SETBIT(d.event4,MANDUMP);
	    break;
	case 3:
	    e.teorde = TEDUMP+TEBRK;
	    setfeed(2);
	    displayit(0," DE ORE DUMP    ");
	    SETBIT(d.event4,MANDUMP);
	    break;
	case 5:
	    setfeed(0);
	    displayit(0," A FEED CYCLE   ");
	    SETBIT(d.event4,MANDUMP);
	    break;
	}
	refresh = TRUE;
	return (15);

    case 34:  /* request manual AVC */
	if(!movflag) {
	    if (idata != 1 && idata != 3)
		break;
	    if (nodiag || TESTBIT(e.voltflags,MOTORTO)) {
		displayit(0," CANT DO NOW   ");
		refresh = TRUE;
		return(10);
	    }
	    if(idata == 1)
		direction = 1;
	    else
		direction = -1;
	    movflag = TRUE;
	    return(10);
	} else if(direction == 1) {
	    d.jackouts = RAISE+PERMISSIVE;
	    d.jacktimer = MIN(idata,p.maxraisetime);
	    SETBIT(d.event4,MANRAISE);
	    s.nmanraise++;		/* REV 3 */
	    t.nmanraise++;		/* REV 3 */
	    s.tmanraise = d.jacktimer;	/* REV 3 */
	    t.tmanraise = d.jacktimer;	/* REV 3 */
	    displayit(4," SEC RAISE  ");
	} else if(direction == -1) {
	    d.jackouts = LOWER+PERMISSIVE;
	    d.jacktimer = MIN(idata,p.maxlowertime);
	    SETBIT(d.event4,MANLOWER);
	    displayit(4," SEC LOWER  ");
	    s.nmanlower++;		/* REV 3 */
	    t.nmanlower++;		/* REV 3 */
	    s.tmanlower = d.jacktimer;	/* REV 3 */
	    t.tmanlower = d.jacktimer;	/* REV 3 */
	}
	value = d.jacktimer;
	donew(1,0);
	e.movement = direction;
	avctimer();
	nominal(2);
	movflag = FALSE;
	refresh = TRUE;
	return (10);

    case 35:  /* show digital switches status */
	if((idata < 1 || idata > 10) && idata != 33)
	    break;
	sw = 1 << (idata-1);
	inputs = din(SWSA,0,7) + (din(SWSB,0,1) << 8);
	switch(idata) {
	case 1:
	    strcpy(buff,"AUTO SW     ");
	    break;
	case 2:
	    strcpy(buff,"BEAM SW     ");
	    break;
	case 3:
	    strcpy(buff,"TAP SW      ");
	    break;
	case 4:
	    strcpy(buff,"ANODE SET SW");
	    break;
	case 5:
	    strcpy(buff,"TE DUMP SW  ");
	    break;
	case 6:
	    strcpy(buff,"DE DUMP SW  ");
	    break;
	case 7:
	    strcpy(buff,"RAISE SW    ");
	    break;
	case 8:
	    strcpy(buff,"LOWER SW    ");
	    break;
	case 9:
	    strcpy(buff,"MOTOR OUT SW");
	    break;
	case 10:
	    strcpy(buff,"LOW AIR SW  ");
	    break;
	case 33:	/* show scflags now on */
	    strcpy(buff,"");
	    for(i = 0; i <= 5; i++) {
		if(TESTBIT(p.scflags,1<<i)) {
		    switch(i) {
		    case 0:
			strcat(buff,"VC ");
			break;
		    case 1:
			strcat(buff,"CD ");
			break;
		    case 2:
			strcat(buff,"BF ");
			break;
		    case 3:
			strcat(buff,"AP ");
			break;
		    case 4:
			break;
		    case 5:
			strcat(buff,"SR ");
			break;
		    }
		}
	    }
	    if(!strlen(buff))
		strcpy(buff,"NOTHING DOING!!");
	    displayit(0,buff);
	    return(6);
	}
	if(TESTBIT(inputs,sw))
	    strcat(buff," ON ");
	else
	    strcat(buff,"OFF ");
	displayit(0,buff);
	return(6);

    case 36:   /* turn on the selected lamp or LED for 5 seconds */
	if(idata < 1 || idata > 9)
	    break;
	switch(idata) {
	case 1:
	    strcpy(buff,"ON AE LED       ");
	    d.bit = 2;
	    break;
	case 2:
	    strcpy(buff,"ON SRCH LED     ");
	    d.bit = 3;
	    break;
	case 3:
	    strcpy(buff,"INSTABILITY LED ");
	    d.bit = 7;
	    break;
	case 4:
	    strcpy(buff,"CANNOT DO IT    ");
	    break;
	case 5:
	    strcpy(buff,"OFF CONTROL LED ");
	    d.bit = 0;
	    break;
	case 6:
	    strcpy(buff,"MANUAL LED      ");
	    d.bit = 1;
	    break;
	case 7:
	    strcpy(buff,"TAPPING ON LED  ");
	    d.bit = 5;
	    break;
	case 8:
	    strcpy(buff,"ANODE SET LED   ");
	    d.bit = 6;
	    break;
	case 9:
	    strcpy(buff,"BELL RINGING    ");
	    SETBIT(e.pcflags,RING);
	    d.bit = 4;
	    break;
	}
	if(idata != 4){
	    dot(LAMPS,d.bit,d.bit,1);
	    d.tleds = 5;    /* seconds */
	}
	displayit(0,buff);
	refresh = TRUE;
	return(6);

    default:
	return (0);
    }
    displayit(0," START AGAIN    ");
    refresh = TRUE;
    return (10);
}


/*----------------------- DECODE ------------------------------
to check keyboard key numbers for ASCII equivalence.
---------------------------------------------------------------*/

char decode(key)
short key;
{
    if(key >= 0x2D && key <= 0x39 && key != 0x2F)
	return(key);
    else
	return('\0');
}


/*------------------------ PROMPT ------------------------------
some assistance for keyboard entry of functions.
----------------------------------------------------------------*/

void prompt()
{
    switch(request){
    case 26:
	  displayit(0,"T COUPLE # 1-10 ");
	break;
    case 27:
	if(coraflag)
   displayit(0,"KILOGRAMS       ");
	else
	  displayit(0,"1=CRY  3=ALF3   ");
	break;
    case 28:
	  displayit(0,"OREING  1=YES   ");
	break;
    case 29:
	  displayit(0,"KILOGRAM ORE    ");
	break;
    case 30:
	  displayit(0,"8=START 0=STOP  ");
	break;
    case 31:
	  displayit(0,"ANY DIGIT 0-9   ");
	break;
    case 32:
	  displayit(0,"1=TE  3=DE BRK  ");
	break;
    case 33:
	  displayit(0,"1=TE 3=DE 5=ABF ");
	break;
    case 34:
	if(movflag)
	  displayit(0,"TIME - DECISEC  ");
	else
	  displayit(0,"1=UP   3=DOWN   ");
	break;
    case 35:
	  displayit(0,"SWITCH 1 TO 10  ");
	break;
    case 36:
	  displayit(0,"LAMP 1 TO 9     ");
	break;
    case 38:								 /* heatbal, 9-1-89, JD, RTE */
	  displayit(0,"PC HB ON        ");         /* status messages for heatbal enable */
	break;
    case 39:
	  displayit(0,"PC HB OFF       ");
	break;
    case 40:
	  displayit(0,"SC HB ON        ");
	break;
    case 41:
	  displayit(0,"SC HB OFF       ");
	break;
    default:
	return;
    }
    nodisplay = 60;			    /* REV 3 */
    refresh = TRUE;
}


static short key;

/*------------------------ KEYBOARD ----------------------------
	to handle a key selection entry from the touch screen, and
	decide if it is a display request or a function.
	called in by touchme() when a valid keyboard "button" area
	is detected.
----------------------------------------------------------------*/

void keyboard()
{
    static short digit;
    static char buffer[16];

    d.ftouch = FALSE;	    /* to allow more inputs */

    if(!waiting) {

	  /* single key press or first of multiple presses */

	movflag = coraflag = FALSE;
	switch(key) {
	case 32:	/* functions */
	case 33:
	case 34:
	    if(TESTBIT(e.pcflags,ONTAP+ONSET)) {
		displayit(0,"CANNOT DO NOW  ");
		refresh = TRUE;
		nodisplay = 6;
		break;
	    }
	case 26:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
	case 35:
	case 36:
	    waiting = TRUE;
	    request = key;
	    nodisplay = 60;	 /* seconds */ /* REV 3 */
	    prompt();
	    for(digit = 15; digit >= 0; --digit)
		buffer[digit] = '\0';
	    digit = 0;
	    break;

   /*	case 60:		 ACKNOWLEDGE
	    if(TESTBIT(e.pcflags,OFFCONTROL)) {
		RESETBIT(e.pcflags,OFFCONTROL+AETFAIL+RING);
		SETBIT(d.event5,OFCOK);
		RESETBIT(e.feedflags,SEARCHREQ);
		d.timesearch = MAX(d.timesearch,p.ofcsearchtime);
		rdelay = 2;
	    } else if(TESTBIT(e.pcflags,RING))
		RESETBIT(e.pcflags,RING);
	    RESETBIT(e.feedflags,ACDHI+ACDLO);
	    RESETBIT(e.voltflags,XSRAISE+XSLOWER);
	    break;							 */

	case 69:
	    displayit(0,REVISION);
	    nodisplay = 2;
	    refresh = TRUE;
	    break;
	default:
				/* display select */
	    if(key < 26 || key == 60) {
		d.message = which = key;
		stext();
		return;
	    }
	    break;
	}
    } else {	  /* data entry for functions */
	if(!digit)
	    displayit(0,"              ");
	refresh = TRUE;
	nodisplay = 10;
	switch(key) {
	case 62:					/*  ENTER */
	    buffer[digit] = '\0';
	    nodisplay = functions(buffer);

	    if(coraflag || movflag) {

	  /* more data is needed to complete request */

		prompt();
		for(digit = 15; digit >= 0; --digit)
		    buffer[digit] = '\0';
		digit = 0;
	    } else
		waiting = FALSE;
	    break;
	case 61:					/*  CLEAR */
	    waiting = request = coraflag = movflag = FALSE; /* REV 3 */
	    displayit(0,"  START AGAIN   ");
	    refresh = TRUE;
	    nodisplay = 2;
	    break;
	default:
	    if(buffer[digit] = decode(key)) {
		digit++;
		displayit(0,buffer);
		nodisplay = 60; 				/* REV 3 */
	    } else {						/* REV 3 */
		waiting = request = coraflag = movflag = FALSE; /* REV 3 */
		if(key < 26) {					/* REV 3 */
		    d.message = which = key;			/* REV 3 */
		    stext();					/* REV 3 */
		    return;					/* REV 3 */
		} else {					/* REV 3 */
		    displayit(0," START AGAIN    ");
		    refresh = TRUE;
		    nodisplay = 2 ;
		}
	    }
	    break;
	}
    }
}


		/*-----------------------------------------------------
		|  the following structures hold constants to decode  |
		|  the "button" on the panel touch screen. If the     |
		|  touched area is within one of 54 squares, then its |
		|  location corresponds to a key -> key.	      |
		-----------------------------------------------------*/

struct tscoln {
	short left;
	short right;
}	tsc[9] = {  0xFF,0xE7,
		    0xE7,0xCC,
		    0xCC,0xB2,
		    0xB2,0x96,
		    0x96,0x7A,
		    0x7A,0x5D,
		    0x5D,0x40,
		    0x40,0x26,
		    0x26,0x00	};    /*Updated for new kbd 17-9-88 AW */
struct tsrow
	{
	short top;
	short bottom;
}	tsr[6] = {  0xFF,0xDC,
		    0xDC,0xAF,
		    0xAF,0x85,
		    0x85,0x5C,
		    0x5C,0x2E,
		    0x2E,0x00 };       /*Updated for new kbd 17-9-88 AW */

static short akey[6][9] = { {1, 7,13,19,25,31,0x37,0x38,0x39},
			    {2, 8,14,20,26,32,0x34,0x35,0x36},
			    {3, 9,15,21,27,33,0x31,0x32,0x33},
			    {4,10,16,22,28,34,0x2e,0x30,0x2d},
			    {5,11,17,23,29,35,	60,  61,  62},
			    {6,12,18,24,30,36,	69,  69,  69}	};


/*------------------------ TOUCHME -----------------------------
	to read in x,y location of touch keyboard, check for
	pseudo key location and number valid areas into key.
--------------------------------------------------------------*/

void touchme()
{
		int perr;
   short ret,count,i,j,ic,ir,tsx=-1,tsy=-1;	/* REV 3 */
   char buff[255]; 
		long c;		// message

fpini();	// initialize FP stack pointer

	while(1)
	{
		while(1)
		{
   	for(i = j = 0; i < 7; i++) 
			{
	      		/* get the x,y coordinates of the point touched */

			c = sc_qpend(8,0L,&perr);

			if(c == '\r')                           /* REV 3 */
	    		break;															/* REV 3 */
			else if(c != '\n')
	    		buff[j++] = c;
    		}
    		buff[j] = '\0';

				tsx = XTOI(buff[0],buff[1]);
				tsy = XTOI(buff[3],buff[4]);
	  		if(tsx < 0 || tsx > 255 || tsy < 0 || tsy > 255)              
			break; 					   

		    		/*---------------------------------------
		    		|  locate a valid left-right location,  |
		    		|  then a valid top-bottom location.    |
		    		|  this should rightfully lead to the   |
		    		|  selection of "akey" which is a       |
		    		|  numeric position, except for the     |
		    		|  ASCII calculator-like keypad.	|
		    		---------------------------------------*/
    		ic = 9;
    		ir = 6;
   for(i=0; i<9; i++)
		{
			if(tsx <= tsc[i].left && tsx >= tsc[i].right) 
			{
	  		ic = i;
	  		break;
			}
   }

   for(j=0;j<6;j++)
		{
			if(tsy <= tsr[j].top && tsy >= tsr[j].bottom) 
			{
	  		ir = j;
	  		break;
			}
   }
    		if(ic < 9 && ir < 6) {
			key = akey[ir][ic];
			keyboard();
    		} else {	       /* no valid "button" pressed, give a hint ! */
			switch(d.seconds % 5) {
			case 0:
	    		displayit(0," TRY KEY AREA   ");
	    		break;
			case 1:
	    		displayit(0," FAT FINGERS -- ");
	    		break;
			case 2:
	    		displayit(0," HIT THE CENTER ");
	    		break;
			case 3:
	    		displayit(0," U MISSED AGAIN ");
	    		break;
			case 4:
	    		displayit(0," I GIVE UP ON U ");
	    		break;
				}
			nodisplay = 20;
			refresh = TRUE;
    	}
		}
	}
}
