/*--------------------- MCVINI.H ------------------------------
   definition of EMC pc variables - for ROM version
   initialization part for mcg.c 01/11/88
---------------------------------------------------------------*/

struct params k =
	{
	ENACDC+ENFEED+ENAEP+ENSTABIL+ENTAP+	 /* scflags */
	ENSEARCH+SFS+ENANSET+ENBEAMRS+ENHBC,
	10,					 		/* lovoltcount */
	10,					 		/* ifaultcount */
	5,					 		/* lineoutcount */
	5,					 		/* validcount */
	300,				 		/* avctime */
	0,					 		/* raisedelay */
	0,					 		/* lowerdelay */
	50,					 		/* maxraisetime */
	165,				 		/* consecraisedur */
	165,				 		/* conseclowerdur */
	50,					 		/* maxlowertime */
	1,					 		/* minjacktime */
	30,					 		/* jackcalcdelay */
	0,					 		/* sv1 */
	0,					 		/* sv2 */
	0,					 		/* acdraisedelay */
	0,					 		/* acdlowerdelay */
	0,					 		/* maxmanjack */
	200,				 		/* nomfeedtime */
	2,					 		/* nomdumps */
	35,					 		/* altfeedtime */
	2,					 		/* altfeeddumps */
	12,					 		/* altdumpsmax */
	27,					 		/* aefeedtime */
	2,					 		/* aedumps */
	18,					 		/* aedumpsmax */
	60,					 		/* afrsearchtime */
	0,					 		/* aetdumpsmax */
	30,					 		/* maxhisrchfeedtime */
	0,					 		/* aepdisabletime */
	120,				 		/* maxlosrchfeedtime */
	3,					 		/* airtime */
	4,					 		/* airoff */
	1,					 		/* brkcount */
	30,					 		/* breaktime */
	4,					 		/* breakpause */
	30,					 		/* dumptime */
	3,					 		/* dumppause */
	30,					 		/* feedcalcdelay */
	2,					 		/* aehivoltcount */
	30,					 		/* manaetime */
	3,					 		/* maxaepcount */
	60,					 		/* aepsearchtime */
	60,					 		/* noisewaitime */
	60,					 		/* rangetime */
	3,					 		/* noisetime */
	3,					 		/* noisycount */
	6,					 		/* quietcount */
	60,					 		/* longnoisetime */
	30,					 		/* searchinitime */
	120,				 		/* goodsearchtime */
	90,					 		/* maxsearchtime */
	60,					 		/* cancsearchtime */
	0,					 		/* sv5 */
	10,					 		/* srchrampontime */
	50,					 		/* srchholdtime */
	20,					 		/* srchrampofftime */
	45,					 		/* tappingtime */
	0,					 		/* taprampontime */
	0,					 		/* tapholdtime */
	0,					 		/* taprampofftime */
	30,					 		/* tapcalcdelay */
	30,					 		/* anodesettime */
	1,					 		/* setrampontime */
	30,					 		/* setholdtime */
	29,					 		/* setrampofftime */
	300,				 		/* setcalcdelay */
	40,					 		/* beamraisetime */
	2,					 		/* bscounts */
	10,					 		/* bsbrktime */
	3,					 		/* bswaitime */
	20,					 		/* timeforbs */
	3,					 		/* bstries */
	60,					 		/* addncalcdelay */
	30,					 		/* mancalcdelay */
	5,					 		/* manorecalcdelay */
	180,				 		/* oreingcalcdelay */
	1,					 		/* f1time */
	1,					 		/* f2time */
	1,					 		/* f3time */
	1,					 		/* s1time */
	1,					 		/* s2time */
	1,					 		/* s3time */
	30,					 		/* ofcsearchtime */
	0,					 		/* waitaetime */
	0,					 		/* safetypulsetime */
	0,					 		/* aetwait0 */
	0,					 		/* maxxshrs 1/11/88 GIB */
	0,					 		/* maxbeambuz */
	0,					 		/* loaebeamlimit */
	0,					 		/* hiaebeamlimit */
	0,					 		/* loaewait */
	0,					 		/* aebeampause */
	0,					 		/* aemontime */
	0,					 		/* aetfailtime */
	0,					 		/* tvcperiod */
	5,					 		/* maxbadslopes */
	30,					 		/* badslopescalcdelay */
	10,					 		/* switchontime */
	0,					 		/* richdumps */
	0,					 		/* leandumps */
	0,					 		/* timesteady */
	0,					 		/* maxadjtime */
	30,					 		/* setsearchtime */
	15,					 		/* maxtimeonman */
	60,					 		/* maxtimenocomms */
	0,0,0,0,0,0, 		/* spares[6] */
	0,					 		/* lzero */
	42,					 		/* anode_rota */
	1,					 		/* n_set   */
	26,					 		/* n_anodes */
	20,					 		/* t_pre */
	10,					 		/* rmean_period  */
	10,					 		/* imean_period */
	20,					 		/* min_set_freq */

	0.1002, 			 	/* megampfactor  was .01002 ( fix for nox ) */
	0.080,				 	/* voltdelay */
	2.00,				 	 	/* lovoltlimit */
	0.050,				 	/* loamplimit */
	0.125,				 	/* hiamplimit */
	1.500,				 	/* dumpweight */
	0.0114, 			 	/* gearfactor */
	0.014,				 	/* burnrate */
	1.650,				 	/* backemf */
	0.100,				 	/* resgamma1 */
	0.050,				 	/* resgamma2 */
	0.095,				 	/* resgamma3 */
	-2.50,				 	/* minslope */
	2.50,				   	/* maxslope */
	0.020,				 	/* slopegamma1 */
	0.010,				 	/* slopegamma2 */
	0.005,				 	/* slopegamma3 */
	29.00,				 	/* baserestarget */
	0.15,				   	/* +/- avcband */
	14.00,				 	/* avcraisetime */
	10.00,				 	/* avclowertime */
	16.00,				 	/* loreslimit */
	42.00,				 	/* hireslimit */
	7.950,				 	/* manhivlim */
	3.00,				   	/* manlovlim */
	11.00,				 	/* manhiacdlim */
	2.50,					 	/* manloacdlim */
	2.75,					 	/* baseacdtarget */
	0.020,				 	/* acdband */
	2.50,					 	/* minacdlimit */
	11.00,				 	/* maxacdlimit */
	27.00,				 	/* backuprestarget 21/10/88 GIB*/
	9.00,					 	/* aevoltage */
	6.00,					 	/* manualaelimit */
	0.1040, 			 	/* inom */
	0.950,				 	/* nomce */
	0.050,				 	/* aepmaxslope */
	1.000,				 	/* mildlevel */
	2.000,				 	/* severelevel */
	0.010,				 	/* basesearchslope */
	0.020,				 	/* targetsearchslope */
	0.00,					 	/* srchacdoffset */
	0.035,				 	/* critslope */
	0.00,					 	/* tapacdoffset */
	0.00,					 	/* setacdoffset */
	1.00,					 	/* feedfactor */
	0.75,					 	/* hifeedpct */
	1.25,					 	/* lofeedpct */
	200.00, 			 	/* acdraisetime */
	210.00, 			 	/* acdlowertime */
	0.0,					 	/* aetermlimit */
	0.0,					 	/* aetermband */
	0.0,					 	/* tvcresoffset */
	0.0,					 	/* maxtvcres */
	0.0,					 	/* maxvalidelta */
	0.0,					 	/* richslopelimit */
	0.0,					 	/* maxvalidstep */
	0.0,					 	/* dr1 */
	0.0,					 	/* dr2 */
	0.0,					 	/* dr3 */
	0.0,					 	/* dr4 */
	0.0,					 	/* dr5 */
	0.0,					 	/* difeedmax */
	2.50,					 	/* minacdalarm */
	0.0,					 	/* maxxsore 1/11/88 GIB */

	0.0,0.0,0.0,0.0,0.0,0.0,	 /* spare */
	10.0,				 		/* t2_feed */
	120.0,					/* t2_qintegral */
	100.0,					/* t2_setting */
	10.0,				 		/* t2_additions */
	1.0,				 		/* alpha_anticipation */
	20.0,				 		/* alf3_per_tonne */
	1.0,				 		/* alpha_addn */
	.5,				 			/* alpha_ae */
	1.0,				 		/* alpha_feed */
	1.0,				 		/* alpha_set  */
	0.13,				 		/* anode_vol  */
	88.0,				 		/* ce	*/
	10.0,				 		/* cry_per_tonne  */
	0.5,				 		/* max_r_change */
	27.5,				 		/* max_r_target */
	200.0,			  	/* max_q_target */
	2.0,				 		/* min_calc_volts */
	24.5,				 		/* min_r_target */
	185.0,			  	/* min_q_target */
	0.0,				 		/* no_unsched_set */
	250.0,			  	/* q_integral_max */
	-200.0, 		  	/* q_integral_min */
	190.0,			  	/* q_target */
	2.38,				 		/* rext */
	0.0				 			/* q_integral */
};

struct params p;

struct dynamic d;

struct englog e;

struct datalog s;

struct datalog t;

struct datalog ls;

struct datalog lt;

struct dlarray a;

struct datalog nul =
	{
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0L,0L,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0
};

struct rctime time;

struct monvr vr;

struct monvr zvr =
	{
	0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0
};

struct current ri;

struct mvad mv;

struct mvad zmv =
	{
	0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0
};

struct maps m;

struct maps zm =
	{
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,
	0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0
};

struct logvals logg =
	{ 0,	    0,	      0,	0,	  0,	    0,
	  0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
