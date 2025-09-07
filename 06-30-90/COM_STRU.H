struct additions_comms {
    float  hbore;
    float  uhbore;
    float  hb_alf3addns;
    float  hb_cryaddns;
    short  hb_nsetting;
};

struct aemap_comms {
    short  aemap[24];
    short  aesperhour;
    short  hours;
};

struct ae_comms {
    short  aesperhour;
    float  avgaevolt;
    float  avgaeamp;
    float  aedur;
    float  vae;
    float  pctaehiv;
    float  maxaevolt;
};

struct analog_comms {
    short  probemv[26];
};

struct current_comms {
    float  megamp;
};

struct eng_comms {
    short  scflags;
    short  avcdelay;
    short  acdcdelay;
    short  movement;
    short  timelastraise;
    short  whenlastraise;
    short  timelastlower;
    short  whenlastlower;
    short  feedtime;
    short  feedtimer;
    short  teorde;
    short  aetimer;
    short  aehivoltime;
    short  rangedelay;
    short  noisedelay;
    short  noisebits;
    short  searchtimer;
    short  pcflags;
    short  voltflags;
    short  feedflags;
    float  volts;
    float  megamp;
    float  resistance;
    float  res1;
    float  res2;
    float  smoothres;
    float  restarget;
    float  resdeviation;
    float  acdtarget;
    float  acddeviation;
    float  acd;
    float  slope;
    float  slope1;
    float  slope2;
    float  smoothslope;
    float  minres;
    float  maxres;
    float  minres1;
    float  maxres1;
    float  hifrnoise;
    float  lofrnoise;
    float  maxaevolt;
    float  aekwh;
    float  baselevelres;
    float  slopebaselevel;
    float  minacd;
    float  maxacd;
};

struct event_comms {
    short  events[7];
};

struct hb1_comms {
    float  avg_acd_prev;
    float  alpha_ae;
    float  max_r_target;
    float  min_r_target;
    short  n_anodes;
    float  no_unsched_set;
    short  min_set_freq;
    short  anode_rota;
    short  rmean_period;
    short  imean_period;
    float  min_calc_volts;
    float  alf3_per_tonne;
    float  cry_per_tonne;
    float  rext;
    float  alpha_feed;
    float  alpha_set;
    float  alpha_addn;
    float  max_q_target;
    float  min_q_target;
    float  ce;
    short  t_pre;
    float  max_r_change;
    float  p_additions;
    float  p_feed;
    float  p_setting;
    float  q_integral;
    float  p_absorb;
    float  p_additions_avg;
    float  p_cell;
    float  p_feed_avg;
    float  p_reaction;
    float  p_reaction_avg;
    float  p_setting_avg;
    float  q_avail;
    float  q_delta;
    float  q_integral_max;
    float  q_integral_min;
};

struct hb2_comms {
    float  q_target;
    float  r_delta;
    float  r_mean;
    float  i_mean;
    float  r_target;
    float  p_feed_total;
    float  p_setting_total;
    float  p_additions_total;
    float  wt_al2o3_accum;
    float  sum_al2o3_addition;
    float  sum_al2o3_consum;
    float  percent_theo_feedrate;
    float  totalore;
    float  total_umore;
    float  additions_alf3addns;
    float  additions_cryaddns;
    short  tapsw;
    short  setsw;
    float  t2_feed;
    float  t2_qintegral;
    float  t2_setting;
    float  t2_additions;
    float  alpha_anticipation;
    float  heat_anticipation;
    float  p_setting_transfer;
    float  p_additions_transfer;
    float  p_feed_transfer;
    short  timeraises;
    short  timelowers;
    short  tmanraise;
    short  tmanlower;
    short  timeaehivolt;
    short  goodsearchtime;
    float  p_ae;
    float  anode_vol;
    short  n_set;
    float  qintegral_decay;
    short  shaftcounter;
};

struct hbres_comms {
    float  prev_baserestarget;
    float  baserestarget;
};

struct hbshift_comms {
    short  n_anodes_set;
    short  n_anodes_set_prev;
    short  sum_n_taps;
    short  sum_n_taps_prev;
    float  avg_shift_ce;
    float  avg_shift_ce_prev;
    float  wt_al2o3_accum;
    float  wt_shift_al2o3_prev;
    float  percent_theo_feedrate;
    float  ce_effect_feed_prev;
    float  avg_goodsearch;
    float  avg_goodsearch_prev;
    float  other_shift_addns;
    float  other_shift_addns_prev;
    float  avg_res;
    float  avg_res_prev;
    float  avg_rtarg;
    float  avg_rtarg_prev;
    float  avg_acd;
    float  avg_acd_prev;
    float  avg_avail;
    float  avg_avail_prev;
    float  avg_qtarg;
    float  avg_qtarg_prev;
    float  avg_qdelta;
    float  avg_qdelta_prev;
    float  avg_qintegral;
    float  avg_qintegral_prev;
};

struct value_comms {
    short  pcflags;
    short  voltflags;
    short  feedflags;
    float  volts1min;
    float  amps1min;
    float  acd1min;
    float  slope1min;
};

struct log_comms {
    long   nvolt;
    long   namp;
    long   nres;
    long   nacd;
    long   nlonoise;
    long   nhinoise;
    float  sumvolt;
    float  sqvolt;
    float  sumamp;
    float  sqamp;
    float  sumres;
    float  sqres;
    float  sumacd;
    float  sqacd;
    float  sumlonoise;
    float  sqlonoise;
    float  sumhinoise;
    float  sqhinoise;
};

struct mack_pkt_header {
    unsigned char stx;
    unsigned char control;
};

struct monitor_comms {
    short  mindex;
    float  mvolts[15];
    float  mres[15];
    float  mssp[15];
};

struct pcclock_comms {
    short  hrs;
    short  mins;
    short  secs;
};

struct pkt_header {
    unsigned char stx;
    unsigned char control;
    long   time;
    long   request;
    short  status;
};

struct pkt_trailer {
    short  bcc;
    unsigned char control;
    long   time;
    long   request;
    short  status;
};

struct ramdump {
   short index;
   short number;
};

struct ramload {
   short index;
};

struct report_comms {
   short naes;
   short nmanaes;
   short nsearchaes;
   short nsearch;
   short countraises;
   short timeraises;
   short countlowers;
   short timelowers;
   short hoursnoae;
   short timeeahivolt;
   short nmanraise;
   short tmanraise;
   short nmanlower;
   short tmanlower;
   short nsumnoises;
   short nsearchtime;
   short timepotout;
   long tman;
   long toffline;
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


struct scflags_comms {
    short  scflags;
};

struct status_comms {
    short  pcflags;
    short  voltflags;
    short  feedflags;
    float  volts1min;
    float  amps1min;
    float  acd1min;
    float  slope1min;
};

struct therm_comms {
    short  tcs[50];
    short  fluxmv[4];
};

struct version_numbers {
    unsigned char minor_vers;
    unsigned char major_vers;
};


