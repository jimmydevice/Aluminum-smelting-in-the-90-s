 /* -------------------------------------------------------------------

	:ts=2
	for the initializer, and 'main.	14/11/89

-------------------------------------------------------------------*/

#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvini.h"
#include <ctype.h>			
#include <pacmth.h>		/* PACLIB math header */
#include <pacglb.h>		

#define M_ANALOG    	6	    /* Analog I/O types */
#define IO_ANALOG   	2
#define M_KTHERM    35	    /* K-type thermos	*/
#define IO_KTHERM   	1
#define M_MV	    		2	    /* mVolt inputs	*/
#define IO_MV	    	2
#define BOARD1_NO   24	    /* Modules on first board	*/
#define BOARDN_NO   16	    /* Modules on other boards	*/
#define KTHERM_START 3	    /* Start of k-type thermos	*/
#define MV_START    59	    /* Start of mVolt inputs	*/
#define MV_END	     88	    /* End of mVolt inputs	*/

extern timing(),   keyboard(), scpcsc(), dosecond(), nominal();
extern dominute(), dohour(), dotenminute(), sctalk(), getvolt(),  touchme();
extern clearbuffs(),pctopanel();
extern int port_b_stopped;  // stopped flag for port b
extern int printf_locked;  // printf locked ( not re-entrant )
extern int pwr_fail;        // power fail flag
extern int analog_in_busy;   // analog input busy flag


/*-------------------------------- MAIN ---------------------------
	apparently, every respectable C program must have one...
-------------------------------------------------------------------*/


main()
{
    void initialize(), watchdog();
		 short perr;

		 fpini();	// initialize FP stack pointer

		 /* check out the floating point routines */
    initialize();

    if(!d.pcnumber)
			displayit(0,"A COLD RESTART");

    d.resets++;
 	 chkpcno();
		 if(d.pcnumber > 0 && d.pcnumber <= HIPCNUM )
		 {
     analog_in_busy = sc_screate(1,1,&perr);  // semiphore for AIN
     printf_locked = sc_screate(1,1,&perr);  // semiphore for printf
			sc_tcreate(timing,5,5,&perr);			// timing loop 
			sc_tcreate(touchme,13,13,&perr);	// touchme ( touchpad handler )
			sc_tcreate(sctalk,21,14,&perr);		// sctalk ( comms process )

     if(!(inp(0x21) & 0x40)) // read the dip switch select for rtscope sel
			  sc_tcreate(pctopanel,22,15,&perr); // flat panel comms process 
			sc_tdelete(0,0,&perr);
			}

			displayit(0,"pc number bad ");
		sc_tdelete(0,0,&perr);
}



/*------------------------------- CHKPCNO -------------------------
	to read in and check PC identifying number.
-------------------------------------------------------------------*/

chkpcno()
{
    d.pcnumber = din(SWSB,4,7);
}



/*---------------------- INITIALIZE --------------------------
	for initial set up and also on power restart.
--------------------------------------------------------------*/

void initialize()
{
    short ret, chan, brd, pos, mtype, iotype, numb, i, perr;
	 void	init_shift_accumulators();
	 void	init_prev_shift_accumulators();

    // clearint(0);

    pwr_fail = d.savshaftcounter = d.shaftcounter = 0;
    port_b_stopped = 4;  // enable port b flow control

 if( inp(0x21) & 0x80 )		 // read the dip switch select for cold start
		 {		 /* implies a cold start... */
			p = k;	  /* ROM values into p */
			nominal(1);
			init_shift_accumulators();
			init_prev_shift_accumulators();
			e.teorde = TEBRK+TEDUMP;
			e.feedtime = p.nomfeedtime;
			e.feedtimer = 0;
			d.fdumps = p.nomdumps;
			d.timesearch = p.goodsearchtime;
			d.aepdelay = p.aepdisabletime;		   /* 13/10/88 GIB */
			e.resistance = e.restarget = p.baserestarget;
			e.res1 = e.res2 = e.smoothres = e.resistance;
     e.acd = p.baseacdtarget;
			e.acdtarget = p.baseacdtarget;
			d.message = 1;
			d.kwh24h = (e.restarget * p.inom + p.backemf) * p.inom * 1000.0;
			for(ret = 0; ret < 24; ret++)
			m.kwhmap[ret] = d.kwh24h;
			d.sumkwh24h = 24 * d.kwh24h;
			e.sumfpct24h = 2400;
			d.sumamp24hrs = 24 * p.inom;
			d.cfeed = ri.ifeed = p.inom;
     d.amps1min = p.inom;
			for(ret = 0; ret < 60; ret++)
			ri.mamps[ret] = ri.ifeed;

			mv = zmv;
			m = zm;
			vr = zvr;

		/*	ZERO OUT OTHER ACCUMULATED VALUES			*/
			logg.nvolt = logg.namp = logg.nres = logg.nacd = logg.nlonoise =
			logg.nhinoise = 0;
			logg.sumvolt = logg.sqvolt = logg.sumamp = logg.sqamp = logg.sumres =
			logg.sqres = logg.sumacd = logg.sqacd = logg.sumlonoise =
			logg.sqlonoise = logg.sumhinoise = logg.sqhinoise = 0.0;

			d.hbore = d.uhbore = d.hb_alf3addns =
	 		d.hb_cryaddns = d.hb_nsetting = 0.0;
			d.event1 = d.event2 = d.event3 = d.event4 = d.event5 = d.event6 = 0;

		/*	SIGNAL A COLD BOOT					*/
			SETBIT(d.event2,COLDBOOT);
 }

   if(TESTBIT(p.scflags,ENAVC))
       SETBIT(e.pcflags,ONAVC);        /* from here on, always */
   if(TESTBIT(p.scflags,ENACDC))
       SETBIT(e.pcflags,ONACDC);       /* from here on, always */
   SETBIT(d.event3,MRESET);
   d.hivoltage = LV;
		    /* set up communication parameters */

	clearbuffs(CON);
	clearbuffs(RPT);
	clearbuffs(LPT);
		/* set up digital I/O paramters */

	setTables();
	dtype(10,0,0,0,0,0);
	dtype(11,0,0,1,0,0);
	dtype(12,0,0,2,1,0);
	dtype(13,0,0,3,1,0);
	dtype(14,0,0,4,1,0);
	/* set shaft counter */
	evset(5,0,16,0);
	evload(5,p.lzero);
	evstart(5);

	/* read in AUTO mode switch */

    d.port0 = din(SWSA,0,0) ^ 1;

/*	INITIALISE ONE MINUTE ROLLING AVERAGE BUFFER			*/
    for(i=0; i<10; i++)
				d.ifeed_onemin[i] = p.inom;

		 reset_clock();
    gtime(&time);
    d.seconds = time.sec;
    d.minutes = time.min;
    d.hours = time.hrs;
		 d.tenminutes = d.minutes / 10; /* heatbal 9/7/89 */

   init_accumulators();
	 	init_hbdata();

}


/*---------------- init_shift_accumulator ------------------
	init_the 8 hour shift accumulators for the extra heatbal
	information. This should be moved into the DATALOG
	structures when time permits.
-----------------------------------------------------------*/

void init_shift_accumulators()
{
    d.n_avg_acd = 0;
    d.n_avg_hb = 0;
    d.sum_n_taps = 0;
    d.n_anodes_set = 0.0;	  /* 14/11/89 IDJ */
    d.sum_totalore = 0.0;


/*  d.avg_shift_ce_prev = 0.0;			   Commented out by PLB 24/11/89 */

    d.ce_effect_feed = 0.0;
    d.n_ce_effect_feed = 0;  /* PLB 27/11/89 */
    d.wt_shift_al2o3 = 0.0;	  /* 14/11/89 IDJ */
    d.avg_goodsearch = 0.0;
    d.other_shift_addns = 0.0;
    d.avg_res = d.sum_avg_res  = 0.0;
    d.avg_shift_ce = d.sum_avg_shift_ce = 0.0;
    d.avg_rtarg = d.sum_avg_rtarg  = 0.0;
    d.avg_acd = d.sum_avg_acd  = 0.0;
    d.avg_avail = d.sum_avg_avail  = 0.0;
    d.avg_qtarg = d.sum_avg_qtarg  = 0.0;
    d.avg_qintegral = d.sum_avg_qintegral  = 0.0;
    d.avg_qdelta = d.sum_avg_qdelta  = 0.0;
    d.avg_qintegral = d.sum_avg_qintegral  = 0.0;
    d.sum_al2o3_addition = 0.0;
    d.sum_al2o3_consum = 0.0;
}

void init_prev_shift_accumulators()
{	/* called at cold start */
		  d.n_anodes_set_prev = 0.0;
		  d.prev_sum_totalore = 0.0;
		  d.sum_n_taps_prev = 0;
		  d.avg_shift_ce_prev = 0.0;
		  d.ce_effect_feed_prev = 0.0;
		  d.wt_shift_al2o3_prev = 0.0;	     /* 14/11/89 IDJ */
		  d.avg_goodsearch_prev = 0.0;
		  d.other_shift_addns_prev = 0.0;
		  d.avg_res_prev = 0.0;
		  d.avg_rtarg_prev = 0.0;
		  d.avg_acd_prev = 0.0;
		  d.avg_avail_prev = 0.0;
		  d.avg_qtarg_prev = 0.0;
		  d.avg_qintegral_prev = 0.0;
	  d.avg_qdelta_prev = 0.0;
	  d.avg_qintegral_prev = 0.0;
}
