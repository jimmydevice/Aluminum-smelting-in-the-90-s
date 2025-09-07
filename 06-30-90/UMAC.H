//	umac.h	include file

extern int atype(), clearint(), clrtypes(), com(), din(), dot(),
           dtype(), echo(), evload(), evset(), evstart(), evstop(),
						iain(), inb(), listen(), loc(), lout(), setint(),
						vsignal(), timeout();
extern float ain(), lin(), temp(), timer();
extern void watchdog();

#define SIG_PER0		1
#define SIG_PER1		2
#define CON        0
#define RPT        1
#define LPT        2
#define NON        0
#define OFF        0
#define ON         1
#define SIG_COM0   3


#define	  SCHEDULER_ID      1
#define	  GETAMP_ID         2
#define	  GETRES_ID         3
#define	  SCTALK_ID         4
#define	  SCTOPC_ID         5
#define	  TOUCHME_ID        6
#define	  SENSORS_ID        7
#define	  CHKAEV_ID         8
#define	  DOSECOND_ID       9
#define	  DOFEED_ID         10
#define	  DOSEARCH_ID       11
#define	  DONOISE_ID        12
#define	  DOAVC_ID          13
#define	  DOACDC_ID         14
#define	  MANAES_ID         15
#define	  ONEMIN_CALC_ID    16
#define	  TENMIN_CALC_ID    17
#define	  HBDATA_ID         18
#define	  DOMINUTE_ID       19
#define	  DOHOUR_ID         20
#define	  COM0_IN_ID        21
#define	  VDISPLAY_ID       22
#define	  SCBUFF_ID         23
#define    MAIN_ID           63
