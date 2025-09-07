/*--------------------------------------------------- MODULE MCF.C
	:ts=2
	to do time dependent modules: hr:min:sec, and timing.
			  14/11/89
----------------------------------------------------------------*/

#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"
#include <ctype.h>			
#include <pacmth.h>		/* PACLIB math header */
// #define debug

extern  getvolt(),  getamp(), vdisplay(), tenmin_calc();
extern	chkaev(),	getmvs(),	donoise(), control(),	sensors();
extern	onemin_calc();	
		
		
/*-------------------------- TIMING -----------------------------
	the main timing executive. Comes in every decisec, and
	calls the time-dependent events in time slices of decisec.

	called at interrupt level

-----------------------------------------------------------------*/

void timing()
{
void dosecond(),dominute(),dohour(),dotenminute();
    static short decisec;
	   static hb_first_time = TRUE;	/* one pass flag */
		 float ftmp;
    int i;
		 short perr;

		fpini();	// initialize FP stack pointer

		sc_tcreate(getvolt,15,7,&perr); 	// create volts process
		sc_tcreate(getamp,14,6,&perr); 		// create amps process
		sc_tcreate(dosecond,8,8,&perr); 	// create seconds process
		sc_tcreate(dominute,9,9,&perr); 	// create minute process
		sc_tcreate(dotenminute,10,10,&perr); // create 10 minute process
		sc_tcreate(dohour,11,11,&perr); 	// create hourly process
		sc_tcreate(vdisplay,12,12,&perr); // create display process
		sc_tcreate(chkaev,16,6,&perr); 		// create AEV check process
		sc_tcreate(getmvs,17,7,&perr); 		// create thermocouple acq process
		sc_tcreate(donoise,18,6,&perr); 	// create noise process
		sc_tcreate(control,19,6,&perr); 	// create control output process
		sc_tcreate(sensors,20,6,&perr); 	// create DIO process

  sc_delay(10L);
	 while(1)
	 {
    		gtime(&time);

    		if(d.seconds != time.sec)
			  {
				sc_tresume(8,0,&perr);		// launch dosecond()
				d.seconds = time.sec;
				}

    		if(d.minutes != time.min)
				{
					sc_tresume(9,0,&perr);	// launch dominute()
					d.minutes = time.min;
				}

    		if(d.tenminutes != time.min / 10 ) /* heatbal 9/7/89 */
				{
					if( !hb_first_time )
						sc_tresume(10,0,&perr);		// launch dotenminute()
					else
						hb_first_time = FALSE;
					d.tenminutes = time.min / 10;
				}

    		if(d.hours != time.hrs)
	   		{
						sc_tresume(11,0,&perr);		// launch dohour()
						d.hours = time.hrs;
				}

    		decisec = ++decisec % 10;

    		if(!(decisec % 5))
						i = inp(9);		     /* trigger watchdog timer */

    		timeoutputs();	  /* process timed outputs */
    		dojacksw();
    		off_control_ackn() ;	 /* 14/10/88 GIB (under duress) */
	switch(decisec) {

    		case 0:	 /* start A/D */
				dot(WDLED,1,1,1);	/* pulse the sucker low */

				d.adindex = 0;
				sc_tresume(14,0,&perr);  // launch getamp process
				break;

    		case 1:
				dot(WDLED,1,1,0);	/* pulse the sucker high */

				sc_tresume(12,0,&perr); // launch display process
				break;

    		case 2:
				sc_tresume(14,0,&perr);    // launch getamp process
				break;

    		case 3:
				sc_tresume(16,0,&perr); 		// resume AEV check process
				sc_tresume(17,0,&perr); 		// resume thermocouple acq process
				break;

    		case 4:
				sc_tresume(14,0,&perr);   // launch getamp process
				break;

    		case 5:
				sc_tresume(20,0,&perr); 	// resume DIO process
				break;

    		case 6:
				sc_tresume(14,0,&perr);		// resume getamp process
				break;

    		case 7:
				sc_tresume(18,0,&perr);		// resume noise process
				break;

    		case 8:
				sc_tresume(14,0,&perr);		// resume getamp process
				break;

    		case 9:
				sc_tresume(19,0,&perr);		// resume control process
				break;

    		default:
				break;
    		}
			sc_delay(10L); 
		}
}



/*------------------------- SAVESEC -----------------------------
	update variables for events handled every second,
------------------------------------------------------------------*/

savesec()
{
    s.logsecs++;     /* these are to adjust kwh */
    t.logsecs++;     /* calculations	    */
    d.hrsecs++;

    e.acdtarget = p.baseacdtarget + d.acdoffset ;
}



/*------------------------- SAVEMIN -----------------------------
	update variables for events handled every minute.
------------------------------------------------------------------*/

savemin()
{
	 float oldcurrent;

    d.volts1min = d.summinv / d.nsumminv;
    d.nsumminv = d.summinv = 0;

    d.acd1min = d.summinacd / d.nsumminacd;
    d.nsumminacd = d.summinacd = 0;

    d.slope1min = d.summinslope / d.nsumminslope;
    d.nsumminslope = d.summinslope = 0;

    d.amps1min = d.summini / d.nsummini;
    d.sumampsh += d.summini;
    d.nsumampsh += d.nsummini;
    d.nsummini = d.summini = 0;
    oldcurrent = ri.mamps[d.minutes];
    ri.mamps[d.minutes] = d.amps1min;
    ri.ifeed += (d.amps1min - oldcurrent) / 60;
    d.cfeed = ri.ifeed;

    e.acd += p.burnrate * d.amps1min;
	 d.n_avg_acd++;
	 d.sum_avg_acd += d.acd1min;
	 d.avg_acd = d.sum_avg_acd / d.n_avg_acd;

}


/*------------------------- SAVEHOUR -----------------------------
	update variables for events handled every hour.
------------------------------------------------------------------*/

savehour()
{
	short aecount, oldae;
   float hrkws, ampsh;

	    /*-------------------------
	    |  update AE 24 hour map  |
	    -------------------------*/

    aecount = (d.aesperhour & 0x100) >> 8 + d.aesperhour & 0x001;
    oldae   = (m.aemap[d.hours] & 0x100) >> 8 + m.aemap[d.hours] & 0x001;
    d.aes24hr += aecount - oldae;
    if(d.aes24hr < 0)
	d.aes24hr = 0;
    m.aemap[d.hours] = d.aesperhour;
    d.aesperhour = 0;

    hrkws = d.sumkws * d.hrsecs / d.nkws;
    m.kwhmap[d.hours] = hrkws;
	 d.sumkws = d.nkws = d.hrsecs = 0;

    ampsh = d.sumampsh / d.nsumampsh;
    m.ampmap[d.hours] = ampsh;
	 d.nsumampsh = d.sumampsh = 0;

    e.fpct1h = e.sumfpct / e.nfpct;
    m.fpctmap[d.hours] = e.fpct1h;
	 e.sumfpct = e.nfpct = 0;

    /* process end of shift data */

    if(!(d.hours % 8)) {
	ls = s;
	s = nul;
	d.n_anodes_set_prev = d.n_anodes_set; /* heatbalance shift totals */
	d.sum_n_taps_prev = d.sum_n_taps;
	d.prev_sum_totalore = d.sum_totalore;
	d.wt_shift_al2o3_prev = d.wt_al2o3_accum;
	d.ce_effect_feed_prev = d.percent_theo_feedrate;
	d.avg_shift_ce_prev = d.avg_shift_ce;
	d.avg_goodsearch_prev = d.avg_goodsearch;
	d.other_shift_addns_prev = d.other_shift_addns;
	d.avg_res_prev = d.avg_res;
	d.avg_rtarg_prev = d.avg_rtarg;
	d.avg_acd_prev = d.avg_acd;
	d.avg_avail_prev = d.avg_avail;
	d.avg_qtarg_prev = d.avg_qtarg;
	d.avg_qintegral_prev = d.avg_qintegral;
	d.avg_qdelta_prev = d.avg_qdelta;
	d.avg_qintegral_prev = d.avg_qintegral;
	init_shift_accumulators();
    }
	    /* process end of day data */

    if(!d.hours) {
	lt = t;
	t = nul;
    }
}



/*------------------------- DOSECOND -----------------------------
	handle events that should be serviced every second,
	do some checking to turn LEDs ON or OFF,
	take care of a few other lites,
	count logsecs and time on manual.
------------------------------------------------------------------*/

void dosecond()
{
    short flash, testled;
		 int perr;	// error flag for vrtx
		 fpini();
		 while(1)
			 {

	    sc_tsuspend(0,0,&perr);
			savesec();
    if(!TESTBIT(p.scflags,POTOUT) && !TESTBIT(p.scflags,BAKING))
      if(++d.timenocomms == p.maxtimenocomms)
			SETBIT(e.pcflags,RING);

    d.fdosec = FALSE;
    flash = d.seconds % 2;  /* alternate second */

	    /*------------------------------------------------
	    | if feeding is allowed, check for time to feed  |
	    | and when it is, go set feeding.		     |
	    ------------------------------------------------*/

/*
   Added by PLB 18 Nov 1989 from AW
   To fix problem of feedtime going large when coming off bake.
*/

		if(!TESTBIT(p.scflags,POTOUT) && TESTBIT(p.scflags,ENFEED)) {
		   e.feedtimer++;
		   if(!TESTBIT(e.pcflags,ONMAN+AEMAN+OFFCONTROL) &&
			      !TESTBIT(e.feedflags,LOAIR+ONFEED) &&
				   (e.feedtimer >= e.feedtime || e.feedtimer < 0))
			   setfeed(0);
	   }
		else
			e.feedtimer = 0;

/*
   End of add (some old code deleted here as well)
*/

    testled = 0;       /* test LED request from keyboard */
    if(d.tleds) {     /* handle until timed out  */
	if(!--d.tleds)
	    dot(LAMPS,d.bit,d.bit,0);
	else
	    testled = 1 << d.bit;
    }
    /*----------------------------------------------
     |	turn on panel lites or LEDs when suitable  |
     |	flag is set or off when flashing is on	   |
     ----------------------------------------------*/
    d.paneleds = 0;
    if(TESTBIT(e.pcflags,OFFAUTO) && flash)
	d.paneleds |= OFFCTRLED;
    else if(TESTBIT(e.pcflags,OFFCONTROL))
	d.paneleds |= OFFCTRLED;
    if(TESTBIT(e.pcflags,ONMAN)) {
	d.paneleds |= MANUALED;
	s.tman++;
	t.tman++;
    }
    if(TESTBIT(e.pcflags,AEMAN))
	d.paneleds |= ONAELED;
    if(TESTBIT(e.feedflags,SEARCHREQ) && flash)
	d.paneleds |= SEARCHLED;
    else if(TESTBIT(e.feedflags,ONSEARCH))
	d.paneleds |= SEARCHLED;
    if(TESTBIT(e.pcflags,RING))
	d.paneleds |= BELLED;
    if(TESTBIT(e.pcflags,FLASHTAP) && flash)
	d.paneleds |= TAPLED;
    else if(TESTBIT(e.pcflags,ONTAP))
	d.paneleds |= TAPLED;
    if(TESTBIT(e.pcflags,FLASHSET) && flash)
	d.paneleds |= ANODESETLED;
    else if(TESTBIT(e.pcflags,ONSET))
	d.paneleds |= ANODESETLED;
    if(TESTBIT(e.voltflags,LONOISE) && flash)
	d.paneleds |= NOISELED;
    if(TESTBIT(e.voltflags,HINOISE+LONGNOISE))
	d.paneleds |= NOISELED;
    if(testled)
	d.paneleds |= testled;
    dot(LAMPS,ALLCHANS,d.paneleds);
    if(TESTBIT(e.pcflags,RING))
	dot(WDLED,0,0,BELLALARM);
    else
	dot(WDLED,0,0,0);
	} // forever
}


/*----------------------- DOMINUTE -------------------------------
	some jobs must be done every minute...
------------------------------------------------------------------*/

void dominute()
{
    static int tenmin_count = 0;

		 int perr;	// error flag for vrtx
		 fpini();
while(1)
 {
	 sc_tsuspend(0,0,&perr);
	 while(1)
		 {
		  savemin();
     if(TESTBIT(p.scflags,POTOUT)) 
         {
		      s.timepotout++;    /* count minutes pot is out */
		      t.timepotout++;
		      break;
         }

/*	KEEP TRACK OF TEN ONE-MINUTE AVERAGE CURRENTS FOR FEED CALCN */
    d.ifeed_onemin[tenmin_count] = d.amps1min;		/* REV 3 */
    tenmin_count = (tenmin_count+1)%10; 		/* REV 3 */

	    /*-------------------------------------------
	    |  some checking when searching is enabled	|
	    -------------------------------------------*/
    if(TESTBIT(p.scflags,ENSEARCH)) {

/*    IF READY TO REQUEST SEARCH - DO IT			      */
		if(d.timesearch)
			d.timesearch--;
		if(!d.timesearch && !TESTBIT(e.feedflags,ONSEARCH+SEARCHREQ)) {
			d.searchinitimer = p.searchinitime;
			SETBIT(e.feedflags,SEARCHREQ);
		}

/*    IF NOT SEARCH PENDING - ZERO SEARCH PENDING TIMER 	      */
		if(!TESTBIT(e.feedflags,SEARCHREQ))
			d.searchinitimer = 0;

/*    IF SEARCH PENDING - CHECK FOR SEARCH PENDING TIMEOUT	      */
		if(d.searchinitimer) {
			if(!--d.searchinitimer)	{
				RESETBIT(e.feedflags,SEARCHREQ);
				SETBIT(d.event2,CANNOTSRCH);
				d.timesearch = p.cancsearchtime ;
	    	}
		}

/*	IF ON SEARCH - CHECK FOR SEARCH TIMEOUT 			*/
		if(TESTBIT(e.feedflags,ONSEARCH)) {
			e.searchtimer++;
			if(e.searchtimer >= p.maxsearchtime) {      /* REV 3 */
				searchstop();			      /* REV 3 */
			}
		}
		d.timesincelastsearch++;
		if(d.asearch) {
			d.whensearch = d.hours * 60 + d.minutes;
			d.asearch = FALSE;
			d.timesincelastsearch = 0;
		}
	}
	   /* check for time-out while ONTAP */

	if(TESTBIT(e.pcflags,ONTAP) &&
	 !(d.taptimer = ++d.taptimer % p.tappingtime)) {
		RESETBIT(e.pcflags,ONTAP);
		SETBIT(e.pcflags,FLASHTAP+RING);
		SETBIT(d.event2,STOPTAP);
		nominal(1);
	}
	   /* check for time-out while on anode SET */

	if(TESTBIT(e.pcflags,ONSET) &&
	 !(d.setimer = ++d.setimer % p.anodesettime)) {
		RESETBIT(e.pcflags,ONSET);
		SETBIT(e.pcflags,FLASHSET+RING);
		SETBIT(d.event2,STOPSET);
		nominal(1);
	}

     /* increment aep disabling minute timer  25/10/88 GIB	 */

    d.aepdelay++ ;
    d.aepdelay = MIN(d.aepdelay,p.aepdisabletime);

	    /* check for time-out while on BeamRaising */

    if(TESTBIT(e.voltflags,RSBEAM) &&
     !(d.beamraisetimer = ++d.beamraisetimer % p.beamraisetime)) {
		RESETBIT(e.voltflags,RSBEAM);
		cancbeam();
	}

	  /* AE timer and hours no AE */

	    /*------------------------------------------
	    |	looking for prolonged elongation ...   |
	    ------------------------------------------*/

    if(TESTBIT(e.voltflags,HINOISE)) {
		d.onseveretimer++;
		if(!(d.onseveretimer % p.longnoisetime)) {
	    	SETBIT(e.voltflags,LONGNOISE);
		    SETBIT(d.event1,LONG);
		}
    }
	    /*------------------------------------
	    |  look after acdoffset rampon, hold |
	    |	    and rampoff timing....	   |
	    -------------------------------------*/

    if(d.acdrampontimer) {
		d.acdrampontimer--;
		d.acdoffset += d.ramponinc;
		if(ABS(d.acdoffset) > ABS(d.offsetacd))
		    d.acdoffset = d.offsetacd;

	} else if(d.acdholdtimer)
		d.acdholdtimer--;
    
	else if(d.acdrampofftimer) {
		d.acdrampofftimer--;
		d.acdoffset -= d.rampoffdec;
		if(d.offsetacd >= 0)	 /* ie if positive offset */
	    	if(d.acdoffset < 0)
				d.acdoffset = 0 ;
			else
	    		if(d.acdoffset > 0)
					d.acdoffset = 0 ;
    }

	/****************
   |do heatbalance |
   | calculations  |
   ****************/

	onemin_calc();	/* heatbal 9/7/89 */

		 /**************
		| do ae timer  |
		**************/
    e.aetimer++;	    /* reset by a new AE */
    if(e.aetimer % 60)
		    break; 	 /* not an hour */
    
			s.hoursnoae++;
    	t.hoursnoae++;
     break;
		}		// forever
	}			// forever
}


/*-------------------------- DOTENMINUTE ----------------------------
				heatbalance, on the 10 minute mark...
----------------------------------------------------------------*/

void dotenminute()
{
	    /*-------------------------
	    |  perform heatbal calc   |
	    -------------------------*/

 int perr;	// error flag for vrtx
	 fpini();
	 while(1)
		 {
			sc_tsuspend(0,0,&perr);
			tenmin_calc();	/* ten minute heat balance calculations */
		 }
}


/*-------------------------- DOHOUR ----------------------------
	some accounting etc.. on the hour mark...
----------------------------------------------------------------*/

void dohour()
{
  short  i;
	 int perr;
	 fpini();
	 while(1)
		 {

			sc_tsuspend(0,0,&perr);
			savehour();

			/*--------------------------------------------
			|  update the circular 24 hour maps			  |
			--------------------------------------------*/

    		d.sumkwh24h = d.sumamp24hrs = e.sumfpct24h = 0;

    		for(i=0; i<24; i++)
				{
			d.sumkwh24h += m.kwhmap[i];
			d.sumamp24hrs += m.ampmap[i];
			e.sumfpct24h += m.fpctmap[i];
				}
  		d.kwh24h = d.sumkwh24h / 24;
  		s.amp24hrs = t.amp24hrs = d.sumamp24hrs / 24;
  		e.fpct24h = e.sumfpct24h / 24;

	}	// forever
}
