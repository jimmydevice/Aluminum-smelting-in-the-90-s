	/*--------------------- HBMCVARS.H ------------------------------------
  | 	definition of EMC pc variables																		|
	 |																																		|
	 |	Revision :																												|
	 |																																		|
	 |	Author	 Date	  Description																				|
	 |	------	 -------  ------------------------------------------------|
	 |	CS    01/27/90 revisions for VRTX       													|
	 |	JPD	  8/22/89 Dynamics and params for heat balance								|
	 ---------------------------------------------------------------------*/

	typedef unsigned char byte;
	typedef unsigned char flag;
	static int *__tmp;

	struct params  {
   	long  scflags;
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
   	short sv2;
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
   	short spares[6];
   	long  lzero;
			short anode_rota;
			short n_set;
			short n_anodes;
			short t_pre;
			short rmean_period;
			short imean_period;
			short min_set_freq;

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
			float sparef[6];
			float t2_feed;
			float t2_qintegral;
			float t2_setting;
			float t2_additions;
			float alpha_anticipation;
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
			float q_integral_max;
			float q_integral_min;
			float q_target;
			float rext;
			float q_integral;
	};

	#define P_SHORTS 120
	#define P_FLOATS 96

	struct dynamic {
   	short pcnumber;
   	short hours;
   	short minutes;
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
   	unsigned long savevents[4];
   	short asearch;
   	short flag_spare;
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
   	short sumdumps;
   	short timenocomms;
   	short aepdelay ;
   	short hb_nsetting;
			short additions_nsetting;
			short data_count;
			short n_anodes_set;
			short n_anodes_set_prev;
			short sum_n_taps;
			short sum_n_taps_prev;
   	short tenminutes;
   	short tapsw;
   	short setsw;
			short n_avg_acd;
			short n_avg_hb;
			short n_ce_effect_feed;
			short ignore_com0;
			short ignore_com1;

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
			float rdata29;

	 	/* heat balance dynamics  9/15/89 */

			float heat_anticipation;
			float sum_al2o3_addition;
			float sum_alf3_addition;
			float sum_cry_addition;
			float sum_al2o3_consum;
			float wt_al2o3_accum;
			float sum_umore;
			float sum_totalore;
			float prev_sum_totalore;
			float sum_avg_shift_ce;
			float hb_alf3addns;
			float hb_cryaddns;
			float totalore;
			float total_umore;
			float p_feed_total;
			float p_setting_total;
			float p_additions_total;
			float p_reaction;
			float p_ae;
			float no_unsched_set;
			float p_cell;
			float p_absorb;
			float q_avail;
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
			float pc_hbore;
			float pc_uhbore;
			float p_integral;
			float p_setting_transfer;
			float p_additions_transfer;
			float p_feed_transfer;
			float percent_theo_feedrate;
			float avg_shift_ce;
			float avg_shift_ce_prev;
			float wt_shift_al2o3;
			float wt_shift_al2o3_prev;
			float ce_effect_feed;
			float ce_effect_feed_prev;
			float avg_goodsearch;
			float avg_goodsearch_prev;
			float other_shift_addns;
			float other_shift_addns_prev;
			float avg_res;
			float avg_res_prev;
			float avg_rtarg;
			float avg_rtarg_prev;
			float avg_acd;
			float avg_acd_prev;
			float avg_avail;
			float avg_avail_prev;
			float avg_qtarg;
			float avg_qtarg_prev;
			float avg_qdelta;
   	float avg_qdelta_prev;
			float avg_qintegral;
			float avg_qintegral_prev;
   	float p_background;
   	float dq_background;
   	float q_background;
   	float r_delta;
			float sumacd;
			float sumavail;
			float sumgoodsearch;
			float sumqdelta;
			float sumqintegral;
			float sumqtarg;
			float sumres;
			float sumrtarg;
			float sum_avg_acd;
			float sum_avg_avail;
			float sum_avg_goodsearch;
			float sum_avg_qdelta;
			float sum_avg_qintegral;
			float sum_avg_qtarg;
			float sum_avg_res;
			float sum_avg_rtarg;
			float prev_baserestarget;
			float qintegral_decay;
	};

	#define D_SHORTS 101
	#define D_FLOATS 153

	struct englog {
    	short avcdelay;
    	short acdcdelay;
    	short movement;
    	short timelastraise;
    	short whenlastraise;
    	short timelastlower;
    	short whenlastlower;
    	short feedtime;
    	short feedtimer;
    	short teorde;
    	short aetimer;
    	short aehivoltime;
    	short rangedelay;
    	short noisedelay;
    	short noisebits;
    	short searchtimer;
    	short slopetime;
    	short filtertime;
    	short shaftime;
    	short srchwait;
			unsigned long bitmap[6];			/*	pcflags   / voltflags
																				feedflags / spares
																				scflags   / spares
																				events1   / events2
																				events3   / events4	
																				events5   / events6
																				events6   / spares   */

    	float volts;
    	float megamp;
    	float resistance;
    	float res1;
    	float res2;
    	float smoothres;
    	float restarget;
    	float resdeviation;
    	float acdtarget;
    	float acddeviation;
    	float acd;
    	float slope;
    	float slope1;
    	float slope2;
    	float smoothslope;
    	float minres;
    	float maxres;
    	float minres1;
    	float maxres1;
    	float hifrnoise;
    	float lofrnoise;
    	float maxaevolt;
    	float aekwh;
    	float baselevelres;
    	float slopebaselevel;
    	float fpct;
    	float sumfpct;
    	float nfpct;
    	float fpct1h;
    	float fpct24h;
    	float sumfpct24h;
	};

	#define E_SHORTS 20
	#define E_LONGS  	6
	#define E_FLOATS 31

	struct datalog {
    	short naes;
    	short nmanaes;
    	short nsearchaes;
    	short nsearch;
    	short countraises;
    	short timeraises;
    	short countlowers;
    	short timelowers;
    	short hoursnoae;
    	short timeaehivolt;
    	short nmanraise;
    	short tmanraise;
    	short nmanlower;
    	short tmanlower;
    	short nsumnoises;
    	short nsearchtime;
    	short timepotout;
    	long  tman;
    	long  toffline;

    	float nvolts;
    	float nmegamp;
    	float summegamp;
    	float nsumres;
    	float nrestarget;
    	float sumsearchtime;
    	float sssearchtime;
    	float sumaekwh;
    	float sumaevoltmax;
    	float sumaedur;
    	float sumkwh;
    	float kwsecs;
    	float logsecs;
    	float amp24hrs;
    	float sumvolts;
    	float sumres;
    	float sumrestarget;
    	float totalore;
    	float manore;
    	float ore24hrs;
    	float sumhinoise;
    	float sumlonoise;
    	float sumvae;
    	float pctaehiv;
	};


	#define S_SHORTS 17
	#define S_FLOATS 24
	#define T_SHORTS 17
	#define T_FLOATS 24
	#define LS_SHORTS 17
	#define LS_FLOATS 24
	#define LT_SHORTS 17
	#define LT_FLOATS 24

	#define REPORT_SHORTS 17
	#define REPORT_LONGS 2
	#define REPORT_FLOATS 24

	struct monvr {
    	short mindex;
    	float mvolts[15];
    	float mres[15];
    	float mssp[15];
	};

	struct mvad {
    	short channel;
	  	float tcs[56];
	  	float probemv[26];
	  	float fluxmv[4];
	};

	struct mvarray {
    	short channel;
    	float mvtcs[86];
	};

	struct current {
    	float mamps[60];
    	float ifeed;
	};

	struct maps {
    	short aemap[24];
    	float kwhmap[24];
    	float ampmap[24];
    	float oremap[24];
    	float fpctmap[24];
	};

	struct logvals {
    	unsigned long nvolt;
    	unsigned long namp;
    	unsigned long nres;
    	unsigned long nacd;
    	unsigned long nlonoise;
    	unsigned long nhinoise;
    	float sumvolt;
    	float sqvolt;
    	float sumamp;
    	float sqamp;
    	float sumres;
    	float sqres;
    	float sumacd;
    	float sqacd;
    	float sumlonoise;
    	float sqlonoise;
    	float sumhinoise;
    	float sqhinoise;
	};

	struct buffer
		{
		short size;
		unsigned char message[512];
	};


