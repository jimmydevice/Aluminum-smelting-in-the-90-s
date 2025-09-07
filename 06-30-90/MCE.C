/*------------------------------------------------ MODULE MCE.C
	:ts=2
	the main control functions for EMC pc.	03/01/89
----------------------------------------------------------------*/

#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"
#include <ctype.h>			
#include <pacmth.h>		/* PACLIB math header */


/*------------------------- GOCHECKMAX -------------------------
	used when on ultra high or high feed modes,
	to decide when to go to the next mode.
		called by dofeed() while countmaxdumps is counting down.

	called at interrupt level

---------------------------------------------------------------*/

void gocheckmax()
{
    if(!--d.countmaxdumps) {
	if(TESTBIT(e.feedflags,FASTFD)) {
	    d.ndumps = 0 ;
	    SETBIT(e.feedflags,NOMINALFD);
	    e.feedtime = p.nomfeedtime ;
	    RESETBIT(e.feedflags,FASTFD);
	    RESETBIT(e.feedflags,SEARCHREQ);
	    d.timesearch = MAX(d.timesearch,p.afrsearchtime) ;
	    e.smoothslope = 0.0 ;
	} else if(TESTBIT(e.feedflags,AEFD)) {
	    d.ndumps = 0 ;
	    SETBIT(e.feedflags,NOMINALFD);
	    e.feedtime = p.nomfeedtime ;
	    if(TESTBIT(e.feedflags,AEPFD)) {
		RESETBIT(e.feedflags,SEARCHREQ);
		d.timesearch = MAX(d.timesearch,p.aepsearchtime) ;
	    }
	    RESETBIT(e.feedflags,AEFD+AEPFD);
	    e.smoothslope = 0.0 ;
	}
    }
}


/*-------------------------- DOFEED ----------------------------
	normal and rapid feeding, including diagnostic feeds.

	feedsequence = 0 to perform crust breaking,
	feedsequence = 1 to perform ore feeding,
	feedsequence = 2 to check for stuck beam,
	feedsequence = 3 to release air valve,
	feedsequence = 4 to check for latch failure.

	called at interrupt level

----------------------------------------------------------------*/

void dofeed()
{
    short action,ftimer;

    if(TESTBIT(e.pcflags,ONMAN) ||
     TESTBIT(e.feedflags,LOAIR) ||
     TESTBIT(e.voltflags,LINEOUT) ||
     !TESTBIT(p.scflags,ENFEED)) {
	if(d.feedsequence < 3) {			    /* REV 3.2 */
	    dot(OUTS,TEDE,0);				    /* REV 3.2 */
	    d.feedelay = p.airoff;			    /* REV 3.2 */
	    d.feedsequence = 3; 			    /* REV 3.2 */
	}						    /* REV 3.2 */
	return;
    }
    if(--d.feedelay)
	return; 			 /* wait for next step */
    action = 0;
    switch(d.feedsequence) {

    case 0: /* do crust breaking if any nbrks */
	if(d.nbrks) {
	    action = e.teorde & TEBRK+DEBRK;
	    d.feedelay = p.breakpause + p.breaktime/10;
	    ftimer = p.breaktime;
	    d.nbrks--;
	}
	if(!d.nbrks)
	    d.feedsequence = 1;
	break;

    case 1: /* do ore dumps if any ndumps */
	if(d.ndumps) {
	    action = e.teorde & TEDUMP+DEDUMP;
	    d.feedelay = p.dumppause + p.dumptime/10;
	    ftimer = p.dumptime;
	    d.ndumps--;
	}
	if(d.countmaxdumps)
	    gocheckmax();
	if(!d.ndumps)
	    d.feedsequence = 2;
	break;

    case 2: /* if beam stuck, try to fix it */
	if(TESTBIT(e.feedflags,BEAMSTUCK)) {
	    d.feedelay = 1;
	    dobs(TRUE);
	} else if((e.feedtimer + p.airoff) < e.feedtime) {
	    d.feedelay = p.airoff;
	    d.feedsequence = 3;
	} else
	    RESETBIT(e.feedflags,ONFEED);
	break;

    case 3: /* release the air valve */
	dot(OUTS,AIRCHAN,0);
	d.feedelay = 3;
	d.feedsequence = 4;
	break;

    case 4: /* check for latch failure and terminate feeding */
	if(TESTBIT(d.port0,BEAMSW)) {
	    SETBIT(e.feedflags,LATCHFAIL);
	    SETBIT(d.event6,FAILATCH);
	    dot(OUTS,AIRCHAN,AIR);
	} else
	    RESETBIT(e.feedflags,LATCHFAIL);

	RESETBIT(e.feedflags,ONFEED);
	return;
    }
    if(action) {
	d.slopedelay = p.feedcalcdelay ;
	d.outimer = ftimer;
	d.outputs = action;
	dot(OUTS,TEDE,action);
    }
    if(!d.feedelay)
	d.feedelay = 1;
}


/*----------------------------- MANAES -------------------------
	to perform manual AE supervision.
	and do a little timing check and all that...

	called at interrupt level

---------------------------------------------------------------*/

void manaes()
{
    if(e.volts > p.manualaelimit) {
	d.manaetimer = p.manaetime;
	if(!(d.manaedelay = ++d.manaedelay % 180)) {
	    SETBIT(d.event5,AESNOT);
	    SETBIT(e.pcflags,RING);
	}
    } else if(!--d.manaetimer) {

	       /* terminating manual AE supervision */

	RESETBIT(e.pcflags,AEMAN);
	d.avgaevolt = d.sumaevolt / d.aedur;
	d.avgaeamp = d.sumaeamp / d.aedur * 1000;
	d.vae = (d.avgaevolt - (e.restarget * p.inom +
	 p.backemf)) * d.aedur / 86400;
	d.pctaehiv = 100 * e.aehivoltime / d.aedur;
	s.sumvae += d.vae;
	s.sumaedur += d.aedur;
	s.pctaehiv += d.pctaehiv;
	s.sumaevoltmax += e.maxaevolt;
	t.sumvae += d.vae;
	t.sumaedur += d.aedur;
	t.pctaehiv += d.pctaehiv;
	t.sumaevoltmax += e.maxaevolt;
	SETBIT(d.event2,ENDAE);
    }
}


/*--------------------------- DONOISE ----------------------------
	task to activate noisecalc
------------------------------------------------------------------*/
void donoise()
{
void noisecalc();
	int perr;
	 fpini();
	 while(1)
	 {
		 	sc_tsuspend(0,0,&perr);
	 		noisecalc();
		}
	}

/*--------------------------- NOISECALC ----------------------------
	to perform noise calculations, do some accounting,
	and attempt some decisions making.
------------------------------------------------------------------*/

	void noisecalc()
	{
 float rangehif;
 static int counter;
    if(TESTBIT(e.pcflags,ONMAN+OFFCONTROL+ONTAP+ONSET+AEMAN))
				return;  /* noise calculations ignored */

    if(TESTBIT(p.scflags,ENAVC))
				e.noisedelay = e.avcdelay;
    else if(TESTBIT(p.scflags,ENACDC))
				e.noisedelay = e.acdcdelay;
    if(e.noisedelay > (p.avctime - p.noisewaitime)) {
				counter = 0;
		return;  /* not yet time for elongation */
    }

    if(!--e.rangedelay) {
	rangehif = e.maxres - e.minres;
	d.hifrange += rangehif;
	d.lofrange += e.maxres1 - e.minres1;
	counter ++;
	initnoise(2);
	if(rangehif >= p.severelevel)
	    d.countsevere++;
	else if(rangehif >= p.mildlevel)
	    d.countmild++;
	if(e.noisedelay < p.rangetime) {
	    e.hifrnoise = d.hifrange / counter;
	    d.hifrange = 0;
	    if(e.hifrnoise < 0)
		e.hifrnoise = 0;
	    e.lofrnoise = d.lofrange / counter;
	    d.lofrange = 0;
	    counter = 0;
	    if(e.lofrnoise < 0)
		e.lofrnoise = 0;
	    logg.nhinoise++;				  /* REV 3 */
	    logg.sumhinoise += e.hifrnoise;		  /* REV 3 */
	    logg.sqhinoise += e.hifrnoise*e.hifrnoise;	  /* REV 3 */
	    logg.nlonoise++;				  /* REV 3 */
	    logg.sumlonoise += e.lofrnoise;		  /* REV 3 */
	    logg.sqlonoise += e.lofrnoise*e.lofrnoise;	  /* REV 3 */
	    if(TESTBIT(e.voltflags,ONNOISE)) {
		s.sumhinoise += e.hifrnoise;
		t.sumhinoise += e.hifrnoise;
		s.sumlonoise += e.lofrnoise;
		t.sumlonoise += e.lofrnoise;
		s.nsumnoises++;
		t.nsumnoises++;
		if(d.countsevere >= p.noisycount) {
		    SETBIT(e.voltflags,HINOISE);
		    RESETBIT(e.voltflags,LONOISE);
		    SETBIT(d.event1,SEVERE);
		} else if(d.countmild >= p.noisycount) {
		    SETBIT(e.voltflags,LONOISE);
		    RESETBIT(e.voltflags,HINOISE);
		    SETBIT(d.event1,MILD);
		} else if(TESTBIT(e.voltflags,HINOISE)) {
		    if(TESTBIT(e.voltflags,LONGNOISE)) {
			d.onseveretimer = 0;
			SETBIT(d.event1,LONGOK);
		    }
		    RESETBIT(e.voltflags,HINOISE+LONGNOISE);
		    SETBIT(d.event1,SEVEREOK);
		} else if(TESTBIT(e.voltflags,LONOISE)) {
		    RESETBIT(e.voltflags,LONOISE);
		    SETBIT(d.event1,MILDOK);
		}
		if(TESTBIT(e.voltflags,HINOISE+LONOISE))
		    e.noisebits = (e.noisebits << 1) + 1;
		else
		    e.noisebits <<= 1;
	    }
	    initnoise(TRUE);
	    d.countmild = d.countsevere = 0;
		}
	}
}


/*----------------------------- SEARCHEND -----------------------
	accounting, etc... at the end of a succesful search

	called at interrupt level

----------------------------------------------------------------*/

void searchend(which)		    /* REV 3 */
short which;			    /* REV 3 */
{
    RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
    SETBIT(d.event3,ENDSEARCH);
    RESETBIT(e.feedflags,SEARCHREQ);
    d.timesearch = p.goodsearchtime;
    d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
    s.nsearchtime++;
    s.sumsearchtime += e.searchtimer;
    s.sssearchtime += e.searchtimer * e.searchtimer;
    t.nsearchtime++;
    t.sumsearchtime += e.searchtimer;
    t.sssearchtime += e.searchtimer * e.searchtimer;
    d.asearch = TRUE;
    setaesper(0x70);
    if(which)
	setfeed(0);			/* REV 3 */

/* Added by P. L. Braham 27 Nov 89 */

    d.avg_goodsearch = ( d.avg_goodsearch + d.timesearch ) / t.nsearchtime;

/* End of add */

}


/*----------------------------- SEARCHSTOP ----------------------
	accounting, etc... at the end of an unsuccesful search

	called at interrupt level

----------------------------------------------------------------*/

void searchstop()
{
    RESETBIT(e.feedflags,ONSEARCH+LOSRCHFD+HISRCHFD+NILFD);
    if( ! TESTBIT(e.feedflags,FASTFD+AEFD)) {
	 SETBIT(e.feedflags,SEARCHSTOP+FASTFD);
	 d.countmaxdumps = p.altdumpsmax;
	 setfeed(0) ;
    }
    SETBIT(d.event3,SSTIME);
    d.acdoffset = d.offsetacd = d.ramponinc = d.rampoffdec = 0;
    RESETBIT(e.feedflags,SEARCHREQ);
    d.timesearch = p.cancsearchtime;

    setaesper(0x80);
}


/*----------------------------- DOSEARCH --------------------------
	to do search for alumina content,
	using either FDS or SFS.

	called at interrupt level

-------------------------------------------------------------------*/

void dosearch()
{
    static unsigned short    casetimer ;
    float  factor;

    if(TESTBIT(p.scflags,ENSEARCH)) {	       /* Search is enabled */

	if(TESTBIT(p.scflags,FDS)) {
	    switch(d.endpoint) {
	    case 0:
		if(e.smoothslope > p.basesearchslope) {
		    RESETBIT(e.feedflags,LOSRCHFD+NOMINALFD);
		    SETBIT(e.feedflags,HISRCHFD);
		    d.endpoint = 1;
		    casetimer = p.maxhisrchfeedtime * 60 ;
		} else if(e.smoothslope < p.basesearchslope) {
		    RESETBIT(e.feedflags,HISRCHFD+NOMINALFD);
		    SETBIT(e.feedflags,LOSRCHFD);
		    d.endpoint = 2;
		    casetimer = p.maxlosrchfeedtime * 60 ;
		}
		break;
	    case 1:
		if((e.smoothslope <= p.basesearchslope)) {
		    RESETBIT(e.feedflags,HISRCHFD+NOMINALFD);
		    SETBIT(e.feedflags,LOSRCHFD);
		    d.endpoint = 3;
		    casetimer = p.maxlosrchfeedtime * 60 ;
		} else if( ! --casetimer)
		    searchstop() ;
		break;
	    case 2:
		if(e.smoothslope <= p.basesearchslope)
		    d.endpoint = 3;
		else if( ! --casetimer)
		    searchstop() ;
		break;
	    case 3:
		if((e.smoothslope>p.targetsearchslope)) {
		    SETBIT(e.feedflags,NOMINALFD);
		    searchend(1);		/* REV 3 */
		} else if( ! --casetimer)
		    searchstop() ;
		break;
	    }
	} else if(TESTBIT(p.scflags,SFS)) {
	    if(e.smoothslope > p.critslope) {
		SETBIT(e.feedflags,AEFD+AEPFD);
		RESETBIT(e.feedflags,NILFD);
		d.countmaxdumps = p.aedumpsmax;
		searchend(1);			/* REV 3 */
	    }

/*  inclusion of FSR code REV 3 				    */
	} else if(TESTBIT(p.scflags,FSR)) {
	    switch(d.endpoint) {

	    case 0:
		if(!--e.srchwait) {
		    d.startres = e.smoothres;
		    e.srchwait = p.timesteady;
		    d.endpoint = 1;
		}
		break;

	    case 1:
		if(!--e.srchwait) {
		    d.deltares = e.smoothres - d.startres;
		    d.saveres[1] = d.startres;
		    d.saveres[2] = d.deltares;
		    d.saveres[3] = e.smoothslope;
		    d.saveres[4] = e.smoothres;
		    if(ABS(d.deltares) > p.maxvalidelta) {
			RESETBIT(e.feedflags,ONSEARCH);
			SETBIT(d.event6,SSDELTA);
			RESETBIT(e.feedflags,SEARCHREQ);
			d.timesearch = p.cancsearchtime;
		    } else {
			d.startres = e.smoothres;
			e.srchwait = p.timesteady;
			d.endpoint = 2;
			RESETBIT(e.feedflags,NOMINALFD);
			SETBIT(e.feedflags,AEFD);
			if(e.smoothslope < p.richslopelimit) {
			    d.countmaxdumps = p.richdumps;
			    factor = p.leandumps/p.richdumps;
			} else {
			    d.countmaxdumps = p.leandumps;
			    factor = 1;
			}
		    }
		}
		break;

	    case 2:
		if(!--e.srchwait) {
		    d.stepres = e.smoothres - (d.startres + d.deltares);
		    d.stepres *= factor;
		    d.saveres[0] = d.stepres;
		    if(ABS(d.stepres) > p.maxvalidstep) {
			RESETBIT(e.feedflags,ONSEARCH);
			SETBIT(d.event6,SSSTEPR);
		    } else {
			if(d.stepres <= p.dr1) {
			    SETBIT(d.event6,LOWORE);
			    RESETBIT(e.feedflags,AEFD);
			    d.countmaxdumps = p.aedumps * 2;
			    searchend(1);
			    RESETBIT(e.feedflags,SEARCHREQ);
			    d.timesearch = p.aepsearchtime;
			} else if((d.stepres > p.dr1) && (d.stepres <= p.dr2)) {
			    RESETBIT(e.feedflags,NOMINALFD);
			    SETBIT(e.feedflags,AEFD);
			    d.countmaxdumps = p.aedumps;
			    searchend(1);
			} else if((d.stepres > p.dr2) && (d.stepres <= p.dr3)) {
			    searchend(1);
			} else {
			    SETBIT(e.feedflags,NOMINALFD);
			    d.adjtime = (p.aedumpsmax * p.nomfeedtime) /
			     p.nomdumps;
			    if((d.stepres > p.dr3) && (d.stepres <= p.dr4)) {
				d.adjtime *= 0.5;
			    } else if((d.stepres > p.dr4) &&
			     (d.stepres <= p.dr5)) {
				d.adjtime *= 1.5;
			    } else if(d.stepres > p.dr5) {
				SETBIT(d.event6,HIORE);
				d.adjtime *= 1.5;
			    }
			    if(d.adjtime > p.maxadjtime)
				d.adjtime = p.maxadjtime;
			    e.feedtime = d.adjtime;
			    searchend(0);
			}
		    }
		}
	    }
	}
/*  end inclusion of FSR code for REV 3 			    */

    } else
		    /* searching not enabled or disabled */
	RESETBIT(e.feedflags,ONSEARCH);
}


/*----------------------------CHKMANV ----------------------------
	check for high or low voltage while on manual mode.
	since doavc() is not entered in that mode.
----------------------------------------------------------------*/

void chkmanv()
{
    static short alternatet2;
    float manresdev;

    manresdev = e.restarget - e.resistance;
    alternatet2 ^= 1;
    if(alternatet2) {
	if(manresdev < -p.manhivlim) {
	    SETBIT(e.pcflags,MHIV+RING);
	    RESETBIT(e.pcflags,MLOV);
	    SETBIT(d.event5,MANHIV);
	} else if(manresdev > p.manlovlim) {
	    SETBIT(e.pcflags,MLOV+RING);
	    RESETBIT(e.pcflags,MHIV);
	    SETBIT(d.event5,MANLOV);
	} else
	    RESETBIT(e.pcflags,MHIV+MLOV);
    }
    if(e.acd > p.manhiacdlim)
	SETBIT(d.event5,MANHIACD);
    else if(e.acd < p.manloacdlim)
	SETBIT(d.event5,MANLOACD);
}


/*----------------------------- SETSEARCH ------------------------
	to setup Search from AVC or ACDC.

	called at interrupt level
-----------------------------------------------------------------*/

void setsearch()
{
    if(TESTBIT(e.feedflags,SEARCHREQ)) {
	if(!TESTBIT(e.voltflags,HINOISE) &&
	 TESTBIT(p.scflags,ENFEED+ENSEARCH) &&
	 TESTBIT(e.feedflags,NOMINALFD)) {
	    RESETBIT(e.feedflags,SEARCHREQ+SEARCHSTOP);
	    SETBIT(e.feedflags,ONSEARCH);
	    if(TESTBIT(e.pcflags,ONACDC) && !TESTBIT(p.scflags,FSR)) {/*REV 3*/
		d.acdoffset = 0;
		d.offsetacd = p.srchacdoffset;
		d.acdrampontimer = p.srchrampontime;
		d.acdholdtimer = p.srchholdtime;
		d.acdrampofftimer = p.srchrampofftime;
		d.ramponinc = d.offsetacd / p.srchrampontime;
		d.rampoffdec = d.offsetacd / p.srchrampofftime;
	    }
	    initnoise(FALSE);
	    SETBIT(d.event2,TOSEARCH);
	    d.searchinitimer = e.searchtimer = d.endpoint = 0;
	    if(TESTBIT(p.scflags,SFS)) {
		RESETBIT(e.feedflags,NOMINALFD);
		SETBIT(e.feedflags,ONSEARCH+NILFD);
	    } else if(TESTBIT(p.scflags,FSR)) { 	/* REV 3 */
		SETBIT(e.feedflags,NOMINALFD);		/* REV 3 */
		e.srchwait = p.timesteady;		/* REV 3 */
	    }
	} else {
	    SETBIT(d.event2,HOLDSRCH);
	    if(!d.searchinitimer)
		d.searchinitimer = p.searchinitime;
	}
    }
}


/*------------------------------- DOAVC ------------------------
	to check for and do AVC, also starts search when pot
	is within avc band and there is a search request.

	called at interrupt level

----------------------------------------------------------------*/

void doavc()
{
    short hilo;

    if(e.avcdelay > 0 ) {
	if(--e.avcdelay)
	    return;	 /* not time yet */
    }
    nominal(2);
    if(!TESTBIT(p.scflags,ENAVC)) {
	RESETBIT(e.pcflags,ONAVC);
	return;
    }
    if(TESTBIT(e.pcflags,ONMAN)) {
	chkmanv();
	return;
    }
    if(TESTBIT(e.pcflags,ONTAP+ONSET) || TESTBIT(e.voltflags,NONVALID)) {
	if(TESTBIT(e.feedflags,SEARCHREQ)) {
	    if(!d.searchinitimer)
		d.searchinitimer = p.searchinitime;
	    SETBIT(d.event2,HOLDSRCH);
	}
	return;  /* no AVC and hold search if requested */
    }
    if(TESTBIT(e.voltflags,MOTORTO+RSBEAM))
	return;

	    /*-------------------------------------
	    |  check if resistance within	 |
	    |  permissible limits		 |
	    -------------------------------------*/
    if(e.smoothres > p.hireslimit) {
	SETBIT(e.voltflags,RESHI);
	SETBIT(e.pcflags,RING);
	RESETBIT(e.voltflags,RESLO);
	SETBIT(d.event4,HIRES);
	return;
    } else if(e.smoothres < p.loreslimit) {
	SETBIT(e.voltflags,RESLO);
	SETBIT(e.pcflags,RING);
	RESETBIT(e.voltflags,RESHI);
	SETBIT(d.event4,LORES);
	return;

		    /* it is permissible, do it */
    } else
	RESETBIT(e.voltflags,RESLO+RESHI);
    e.resdeviation = e.restarget - e.smoothres;
    e.movement = 0;
    if(e.resdeviation >= 0)
	hilo = 1;	       /* a jack raise is indicated */
    else
	hilo = -1;	/* a jack lower is indicated */

    d.deviation = ABS(e.resdeviation);
    if(d.deviation > p.avcband)
	setavc(hilo);
    if(e.movement)
	avctimer();

/*	check for searching			   REV 4.11 */
    setsearch();
}


/*----------------------------- DOACDC ---------------------------
	to check for and do acd control.

	called at interrupt level

-----------------------------------------------------------------*/

void doacdc()
{
    if(e.acdcdelay > 0 ) {
	if(--e.acdcdelay)
	    return;
    }
    nominal(2);
    if(!TESTBIT(p.scflags,ENACDC)) {
	RESETBIT(e.pcflags,ONACDC);
	return;
    }
    if(TESTBIT(e.pcflags,ONMAN)) {
	chkmanv();
	return;
    }
    if(TESTBIT(e.pcflags,ONTAP+ONSET) || TESTBIT(e.voltflags,NONVALID)) {
	if(TESTBIT(e.feedflags,SEARCHREQ)) {
	    if(!d.searchinitimer)
		d.searchinitimer = p.searchinitime;
	    SETBIT(d.event2,HOLDSRCH);
	}
	return;  /* no AVC and hold search if requested */
    }
    if(TESTBIT(e.voltflags,MOTORTO+RSBEAM))
	return;
    e.acdtarget = p.baseacdtarget + d.acdoffset;
    e.acddeviation = e.acdtarget - e.acd;
    if(e.acddeviation >= 0)
	e.movement = 1;  /* raising acd is indicated */
    else
	e.movement = -1;	/* lowering acd is indicated */
    d.deviation = ABS(e.acddeviation);
    if(d.deviation > p.acdband) {
	switch(e.movement) {
	case 1:
	    d.jacktimer = p.acdraisetime * d.deviation;
	    d.jackouts = RAISE + PERMISSIVE;
	    break;
	case -1:
	    d.jacktimer = p.acdlowertime * d.deviation;
	    d.jackouts = LOWER + PERMISSIVE;
	    break;
	}
	acdtimer();
	if(TESTBIT(e.feedflags,SEARCHREQ)) {
	    if(!d.searchinitimer)
		d.searchinitimer = p.searchinitime;
	    SETBIT(d.event2,HOLDSRCH);
	}
    } else {
	e.movement = 0;
	setsearch();
    }
}


/*---------------------------- AEPREDICT -------------------------
	to check for incipient onset of an anode effect

	called at interrupt level

----------------------------------------------------------------*/

void aepredict()
{
/* Check if ae onset slope attained */

    if(e.smoothslope > p.aepmaxslope)
	d.countaep++;
    else
	d.countaep = 0;

/* AE predicted,  start aep feed cycle if not already started */
    if( ! TESTBIT( e.feedflags,AEFD+AEPFD)) {
	if(d.countaep >= p.maxaepcount) {
	    SETBIT(d.event5,AEP);
	    d.countaep = 0;
	    d.aepdelay = 0;
	    RESETBIT(e.feedflags,ONSEARCH+NOMINALFD+FASTFD
	     +LOSRCHFD+HISRCHFD+NILFD);
	    SETBIT(e.feedflags,AEFD+AEPFD);
	    d.countmaxdumps = p.aedumpsmax;
	    setfeed(0);
	    e.smoothslope = 0 ;
	}
    }
}


/*----------------------------- CONTROL --------------------------
	Task to activate docontrol
------------------------------------------------------------------*/

void control()
{
void docontrol();
	int perr;
		fpini();
		while(1)
		{
			sc_tsuspend(0,0,&perr);
			docontrol();
		}
	}

/*----------------------------- DOCONTROL ------------------------
	not too much, just some checking...
	and prioritizing,,,,

	called at interrupt level

------------------------------------------------------------------*/

void docontrol()
{
    if(TESTBIT(e.pcflags,AEMAN)) {
	manaes();
	return;  /* AE manual monitoring only */
    }

    if(TESTBIT(e.pcflags,OFFCONTROL) || TESTBIT(p.scflags,POTOUT))
	return;  /* no controls allowed */

    if(TESTBIT(p.scflags,BAKING))
	return;  /* nothing doing for that pot */

    if(TESTBIT(e.feedflags,ONFEED))
	dofeed();

    if(TESTBIT(e.feedflags,ONSEARCH))
	dosearch();
    else if(TESTBIT(p.scflags,ENAEP) && (d.aepdelay >= p.aepdisabletime))
	aepredict();

    if(TESTBIT(e.feedflags,ONSEARCH) && TESTBIT(p.scflags,FSR)) /* REV 3 */
	return; 						/* REV 3 */

    if(TESTBIT(e.pcflags,ONAVC))
	doavc();
    else if(TESTBIT(e.pcflags,ONACDC))
	doacdc();
}
