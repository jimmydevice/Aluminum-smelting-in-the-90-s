/*--------------------- MCVARS.H ------------------------------
        :ts=2
   definition of EMC pc variables

Revision :

Author   Date     Description
------   -------  ---------------------------------------------
???      03/11/88 labels in structured form.   
JPD      8/22/89  Init params for heatbalance calculations
---------------------------------------------------------------*/

typedef unsigned char byte;
typedef unsigned char flag;
static int *__tmp;

struct params  {
    short scflags;
    short lovoltcount;
    short ifaultcount;
    short lineoutcount;
    short validcount;
    short avctime;
    short raisedelay;
    short lowerdelay;
    short maxraisetime;
    short consecraisedur;
    short conseclowerdur;
    short maxlowertime;
    short minjacktime;
    short jackcalcdelay;
    short sv1;
    short sv2;
    short acdraisedelay;
    short acdlowerdelay;
    short maxmanjack;
    short nomfeedtime;
    short nomdumps;
    short altfeedtime;
    short altfeeddumps;
    short altdumpsmax;
    short aefeedtime;
    short aedumps;
    short aedumpsmax;
    short afrsearchtime;
    short aetdumpsmax;
    short maxhisrchfeedtime;
    short aepdisabletime;
    short maxlosrchfeedtime;
    short airtime;
    short airoff;
    short brkcount;
    short breaktime;
    short breakpause;
    short dumptime;
    short dumppause;
    short feedcalcdelay;
    short aehivoltcount;
    short manaetime;
    short maxaepcount;
    short aepsearchtime;
    short noisewaitime;
    short rangetime;
    short noisetime;
    short noisycount;
    short quietcount;
    short longnoisetime;
    short searchinitime;
    short goodsearchtime;
    short maxsearchtime;
    short cancsearchtime;
    short sv5;
    short srchrampontime;
    short srchholdtime;
    short srchrampofftime;
    short tappingtime;
    short taprampontime;
    short tapholdtime;
    short taprampofftime;
    short tapcalcdelay;
    short anodesettime;
    short setrampontime;
    short setholdtime;
    short setrampofftime;
    short setcalcdelay;
    short beamraisetime;
    short bscounts;
    short bsbrktime;
    short bswaitime;
    short timeforbs;
    short bstries;
    short addncalcdelay;
    short mancalcdelay;
    short manorecalcdelay;
    short oringcalcdelay;
    short f1time;
    short f2time;
    short f3time;
    short s1time;
    short s2time;
    short s3time;
    short ofcsearchtime;
    short waitaetime;
    short safetypulsetime;
    short aetwait0;
    short maxxshrs;
    short maxbeambuz;
    short loaebeamlimit;
    short hiaebeamlimit;
    short loaewait;
    short aebeampause;
    short aemontime;
    short aetfailtime;
    short tvcperiod;
    short maxbadslopes;
    short badslopescalcdelay;
    short switchontime;
    short richdumps;
    short leandumps;
    short timesteady;
    short maxadjtime;
    short setsearchtime;
    short maxtimeonman;
    short maxtimenocomms;
	 short anode_rota;
	 short n_set;
	 short n_anodes;
	 short t_pre;
	 short rmean_period;
	 short imean_period;
    short spares[6];
    long  lzero;
    float megampfactor;
    float voltdelay;
    float lovoltlimit;
    float loamplimit;
    float hiamplimit;
    float dumpweight;
    float gearfactor;
    float burnrate;
    float backemf;
    float resgamma1;
    float resgamma2;
    float resgamma3;
    float minslope;
    float maxslope;
    float slopegamma1;
    float slopegamma2;
    float slopegamma3;
    float baserestarget;
    float avcband;
    float avcraisetime;
    float avclowertime;
    float loreslimit;
    float hireslimit;
    float manhivlim;
    float manlovlim;
    float manhiacdlim;
    float manloacdlim;
    float baseacdtarget;
    float acdband;
    float minacdlimit;
    float maxacdlimit;
    float backuprestarget;
    float aevoltage;
    float manualaelimit;
    float inom;
    float nomce;
    float aepmaxslope;
    float mildlevel;
    float severelevel;
    float basesearchslope;
    float targetsearchslope;
    float srchacdoffset;
    float critslope;
    float tapacdoffset;
    float setacdoffset;
    float feedfactor;
    float hifeedpct;
    float lofeedpct;
    float acdraisetime;
    float acdlowertime;
    float aetermlimit;
    float aetermband;
    float tvcresoffset;
    float maxtvcres;
    float maxvalidelta;
    float richslopelimit;
    float maxvalidstep;
    float dr1;
    float dr2;
    float dr3;
    float dr4;
    float dr5;
    float difeedmax;
    float minacdalarm;
	 float maxxsore;
	 float t2_feed;
	 float t2_qintegral;
	 float t2_setting;
	 float t2_additions;
	 float alpha_anticipation;
	 float min_set_freq;
	 float alf3_per_tonne;
	 float alpha_addn;
	 float alpha_ae;
	 float alpha_feed;
	 float alpha_set;
	 float anode_vol;
	 float ce;
	 float cry_per_tonne;
	 float max_r_change;
	 float max_r_target;
	 float max_q_target;
	 float min_calc_volts;
	 float min_r_target;
	 float min_q_target;
	 float no_unsched_set;
	 float params_aevoltage;
	 float params_backemf;
	 float params_inom;
	 float params_loamplimit;
	 float percent_theo_feedrate;
	 float q_integral_max;
	 float q_integral_min;
	 float q_target;
	 float rext;
	 float r_delta;
	 float t2_feed;
	 float t2_qintegral;
	 float t2_setting;
	 float t2_additions;
	 float p_integral_max;
	 float p_integral_min;
	 float sparef[6];
};


#define P_SHORTS 121
#define P_FLOATS 106

struct dynamic {
    short pcnumber;
    short hours;
    short minutes;
    short tenminutes; 		/* heatbal 9/7/89 */
    short seconds;
    short hivoltage;
    short countlovolt;
    short countifault;
    short countlineout;
    short countvalid;
    short paneleds;
    short outputs;
    short jackouts;
    short port0;
    short lastport0;
    short port1;
    short lastport1;
    short outimer;
    short motortimer;
    short jacktimer;
    long  shaftcounter;
    long  savshaftcounter;
    short countbs;
    short bsdelay;
    short countbsbreak;
    short countbstries;
    short nbrks;
    short ndumps;
    short feedsequence;
    short feedelay;
    short fdumps;
    short ifeed;
    short countmild;
    short countsevere;
    short onseveretimer;
    short tconsecraises;
    short tconseclowers;
    short countaevolt;
    short manaetimer;
    short aesperhour;
    short aes24hr;
    short stabiltimer;
    short taptimer;
    short countmaxdumps;
    short setimer;
    short sv0;
    short searchinitimer;
    short whensearch;
    short timesearch;
    short beamraisetimer;
    short message;
    short resets;
    short tleds;
    short bit;
    short event1;
    short event2;
    short event3;
    short event4;
    short event5;
    short event6;
    short savevents[6];
    flag fcom;
    flag ftouch;
    flag fdosec;
    flag fdomin;
    flag fdotenmin;
    flag fdohr;
    flag asearch;
    short adindex;
    short mvindex;
    short slopedelay;
    short nsumminv;
    short nsummini;
    short nsumminacd;
    short nsumminslope;
    short timesincelastsearch;
    short acdrampontimer;
    short acdholdtimer;
    short acdrampofftimer;
    short srchfeedtimer;
    short pindex;
    short countaep;
    short nsumampsh;
    short endpoint;
    short nsetting;
    short manaedelay;
    short adjtime;
    short uhbore_old;
    short netpulse;
    short timenocomms;
    short aepdelay ;
    short hb_nsetting;
	 short additions_nsetting;
	 short data_count;

    float deviation;
    float pres;
    float pres1;
    float pres2;
    float pslope;
    float pslope1;
    float pslope2;
    float hifrange;
    float lofrange;
    float meanhifrnoise;
    float meanlofrnoise;
    float offsetacd;
    float sumaevolt;
    float sumaeamp;
    float avgaevolt;
    float avgaeamp;
    float aedur;
    float vae;
    float pctaehiv;
    float sumkws;
    float nkws;
    float hrsecs;
    float kwh24h;
    float sumkwh24h;
    float sumamp24hrs;
    float summinv;
    float summini;
    float summinacd;
    float summinslope;
    float volts1min;
    float amps1min;
    float acd1min;
    float slope1min;
    float alf3addns;
    float cryaddns;
    float ramponinc;
    float rampoffdec;
    float sumampsh;
    float cfeed;
    float hbore;
    float acdoffset;
    float deltares;
    float startres;
    float stepres;
    float saveres[5];
    float ifeed_onemin[10];
    float uhbore;

	 /* heat balance dynamics  9/15/89 */

	 float sum_al2o3_addition; 
	 float sum_alf3_addition; 
	 float sum_cry_addition; 
	 float sum_al2o3_consum;
	 float wt_al2o3_accum;
	 float percent_theo_feedrate;
	 float hb_alf3addns; 
	 float hb_cryaddns; 
	 float totalore;
	 float umore;
	 float p_feed_total;
	 float p_setting_total;
	 float p_additions_total;
	 float p_reaction;
  	 float p_ae;
	 float no_unsched_set;
  	 float p_cell;
	 float p_absorb;
	 float q_avail;
	 float q_integral;
	 float q_delta;
	 float p_feed;
    float p_setting;
	 float p_additions;
	 float p_feed_old;
	 float p_setting_old;
	 float p_additions_old;
	 float p_reaction_avg;
	 float p_feed_avg;
	 float p_setting_avg;
	 float p_additions_avg;
	 float i_mean;
	 float r_mean;
	 float r_target;
	 float additions_alf3addns; 
	 float additions_cryaddns;
	 float additions_totalore;
    float additions_umore;
	 float p_integral;
	 float p_setting_transfer;
	 float p_additions_transfer;
	 float p_integral;
	 float p_feed_transfer;
	 float i_onemin[120];
	 float r_onemin[120];
};




/*--------------------- MCVINI.H ------------------------------
   definition of EMC pc variables - for ROM version
   initialization part for mcg.c 01/11/88
---------------------------------------------------------------*/

struct params k =
	{
	ENACDC+ENFEED+ENAEP+ENSTABIL+ENTAP+	    /* scflags */
	ENSEARCH+SFS+ENANSET+ENBEAMRS+ENHBC,
	10,					 /* lovoltcount */
	10,					 /* ifaultcount */
	5,					    /* lineoutcount */
	5,					    /* validcount */
	300,					 /* avctime */
	0,					    /* raisedelay */
	0,					    /* lowerdelay */
	50,					 /* maxraisetime */
	60,					 /* consecraisedur */
	60,					 /* conseclowerdur */
	50,					 /* maxlowertime */
	1,					    /* minjacktime */
	10,					 /* jackcalcdelay */
	0,					    /* sv1 */
	0,					    /* sv2 */
	0,					    /* acdraisedelay */
	0,					    /* acdlowerdelay */
	0,					    /* maxmanjack */
	110,					 /* nomfeedtime */
	2,					    /* nomdumps */
	35,					 /* altfeedtime */
	3,					    /* altfeeddumps */
	12,					 /* altdumpsmax */
	27,					 /* aefeedtime */
	3,					    /* aedumps */
	18,					 /* aedumpsmax */
	60,					 /* afrsearchtime */
	0,					    /* aetdumpsmax */
	30,					 /* maxhisrchfeedtime */
	0,					    /* aepdisabletime */
	120,					 /* maxlosrchfeedtime */
	3,					    /* airtime */
	4,					    /* airoff */
	1,					    /* brkcount */
	30,					 /* breaktime */
	3,					    /* breakpause */
	30,					 /* dumptime */
	3,					    /* dumppause */
	5,					    /* feedcalcdelay */
	3,					    /* aehivoltcount */
	120,					 /* manaetime */
	3,					    /* maxaepcount */
	60,					 /* aepsearchtime */
	60,					 /* noisewaitime */
	60,					 /* rangetime */
	3,					    /* noisetime */
	3,					    /* noisycount */
	6,					    /* quietcount */
	60,					 /* longnoisetime */
	30,					 /* searchinitime */
	120,					 /* goodsearchtime */
	60,					 /* maxsearchtime */
	60,					 /* cancsearchtime */
	0,					    /* sv5 */
	15,					 /* srchrampontime */
	45,					 /* srchholdtime */
	1,					    /* srchrampofftime */
	20,					 /* tappingtime */
	0,					    /* taprampontime */
	0,					    /* tapholdtime */
	0,					    /* taprampofftime */
	120,					 /* tapcalcdelay */
	30,					 /* anodesettime */
	1,					    /* setrampontime */
	30,					 /* setholdtime */
	29,					 /* setrampofftime */
	300,					 /* setcalcdelay */
	40,					 /* beamraisetime */
	2,					    /* bscounts */
	10,					 /* bsbrktime */
	3,					    /* bswaitime */
	20,					 /* timeforbs */
	3,					    /* bstries */
	60,					 /* addncalcdelay */
	5,					    /* mancalcdelay */
	5,					    /* manorecalcdelay */
	180,					 /* oreingcalcdelay */
	1,					    /* f1time */
	1,					    /* f2time */
	1,					    /* f3time */
	1,					    /* s1time */
	1,					    /* s2time */
	1,					    /* s3time */
	30,					 /* ofcsearchtime */
	0,					    /* waitaetime */
	0,					    /* safetypulsetime */
	0,					    /* aetwait0 */
	0,					    /* maxxshrs 1/11/88 GIB */
	0,					    /* maxbeambuz */
	0,					    /* loaebeamlimit */
	0,					    /* hiaebeamlimit */
	0,					    /* loaewait */
	0,					    /* aebeampause */
	0,					    /* aemontime */
	0,					    /* aetfailtime */
	0,					    /* tvcperiod */
	5,					    /* maxbadslopes */
	30,					 /* badslopescalcdelay */
	10,					 /* switchontime */
	0,					    /* richdumps */
	0,					    /* leandumps */
	0,					    /* timesteady */
	0,					    /* maxadjtime */
	30,					 /* setsearchtime */
	15,					 /* maxtimeonman */
	60,					 /* maxtimenocomms */
	42, 					 /* anode_rota   */ 
	1, 					 /* n_set   */ 
	26,					 /* n_anodes */ 
	20, 					 /* t_pre */ 
	10, 		 			 /* rmean_period  */ 
	10, 				 	 /* imean_period */
	0,0,0,0,0,0,		 /* spares[6] */
	0,					    /* lzero */
	0.102,				 /* megampfactor */
	0.080,				 /* voltdelay */
	2.00,					 /* lovoltlimit */
	0.050,				 /* loamplimit */
	0.125,				 /* hiamplimit */
	1.215,				 /* dumpweight */
	0.009,				 /* gearfactor */
	0.011,				 /* burnrate */
	1.650,				 /* backemf */
	0.100,				 /* resgamma1 */
	0.050,				 /* resgamma2 */
	0.095,				 /* resgamma3 */
	-2.50,				 /* minslope */
	2.50,					 /* maxslope */
	0.020,				 /* slopegamma1 */
	0.010,				 /* slopegamma2 */
	0.005,				 /* slopegamma3 */
	29.00,				 /* baserestarget */
	0.15,					 /* +/- avcband */
	14.00,				 /* avcraisetime */
	10.00,				 /* avclowertime */
	16.00,				 /* loreslimit */
	42.00,				 /* hireslimit */
	7.950,				 /* manhivlim */
	3.00,					 /* manlovlim */
	11.00,				 /* manhiacdlim */
	2.50,					 /* manloacdlim */
	2.75,					 /* baseacdtarget */
	0.020,				 /* acdband */
	2.50,					 /* minacdlimit */
	11.00,				 /* maxacdlimit */
	27.00,				 /* backuprestarget 21/10/88 GIB*/
	9.00,					 /* aevoltage */
	6.00,					 /* manualaelimit */
	0.1040, 				 /* inom */
	0.950,				 /* nomce */
	0.050,				 /* aepmaxslope */
	1.000,				 /* mildlevel */
	2.000,				 /* severelevel */
	0.010,				 /* basesearchslope */
	0.020,				 /* targetsearchslope */
	0.00,					 /* srchacdoffset */
	0.035,				 /* critslope */
	0.00,					 /* tapacdoffset */
	0.00,					 /* setacdoffset */
	1.00,					 /* feedfactor */
	0.75,					 /* hifeedpct */
	1.25,					 /* lofeedpct */
	200.00, 				 /* acdraisetime */
	210.00, 				 /* acdlowertime */
	0.0,					 /* aetermlimit */
	0.0,					 /* aetermband */
	0.0,					 /* tvcresoffset */
	0.0,					 /* maxtvcres */
	0.0,					 /* maxvalidelta */
	0.0,					 /* richslopelimit */
	0.0,					 /* maxvalidstep */
	0.0,					 /* dr1 */
	0.0,					 /* dr2 */
	0.0,					 /* dr3 */
	0.0,					 /* dr4 */
	0.0,					 /* dr5 */
	0.0,					 /* difeedmax */
	2.50,					 /* minacdalarm */
	0.0,					 /* maxxsore 1/11/88 GIB */
	10.0,					 /* t2_feed */ 
	120.0,				 /* t2_qintegral */ 
	100.0,				 /* t2_setting  */ 
	10.0,					 /* t2_additions  */ 
	1.0,		 			 /* alpha_anticipation */ 
	.065, 				 /* min_set_freq */
	20.0, 				 /* alf3_per_tonne */ 
	1.0, 					 /* alpha_addn */ 
	.5, 					 /* alpha_ae */ 
	1.0, 					 /* alpha_feed */ 
	1.0, 					 /* alpha_set  */ 
	0.13,					 /* anode_vol  */ 
	88.0, 				 /* ce  */
	10.0, 				 /* cry_per_tonne  */
	0.5, 					 /* max_r_change */
	27.5, 				 /* max_r_target */
	200.0, 				 /* max_q_target */
	2.0, 				 	 /* min_calc_volts */
	24.5, 				 /* min_r_target */ 
	185.0, 				 /* min_q_target */
	0.0,  				 /* no_unsched_set */
	9.0, 				 	 /* params_aevoltage */
	1.65, 				 /* params_backemf */
	.097, 				 /* params_inom */
	.05, 	 				 /* params_loamplimit */
	0.0,  				 /* percent_theo_feedrate */
	250.0, 				 /* q_integral_max */
	-200.0, 			 	 /* q_integral_min */
	190.0, 				 /* q_target */
	2.38,					 /* rext */
	0.0, 					 /* r_delta */
	10.0,					 /* t2_feed */
	120.0, 				 /* t2_qintegral */
	100.0, 				 /* t2_setting */
	10.0, 				 /* t2_additions */
	250.0, 				 /* p_integral_max */
	-200.0, 			 	 /* p_integral_min */
	0.0,0.0,0.0,0.0,0.0,0.0  /* sparer[6] */
};

struct params p;


