/*------------------------------------------------------------------ MCBB.C
 |																																				|
 |  Communication routines using Link Level Protocol.                     |
 |																																		  	|
 -------------------------------------------------------------------------*/

#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"
#include <ctype.h>			
#include <pacmth.h>		/* PACLIB math header */
#include "com_comm.h"

/*-----------------------------------------------------------------------
 |	communication routines for EMC pc, using Link Level Specification.  |
 |	   		31/03/90
 -----------------------------------------------------------------------*/

		/*-----------------------------------
		|  characters, and error code defs  |
		|  for communications.	      	    |
		------------------------------------*/
#define STX	'\x02'
#define ETX	'\x03'
#define ENQ	'\x05'
#define ACK	'\x06'
#define DLE	'\x10'
#define DC1	'\x11'
#define XOFF '\x11'
#define DC2	'\x12'
#define DC3	'\x13'
#define XON '\x13'
#define DC4	'\x14'
#define NAK	'\x15'
#define NIL	'\0'
#define FALSE  0
#define NOERR	0
/*
OVERRUN  1	USART
PARITY	 2	  "
FRAMING  3	  "
*/
#define PCA_PCVERSION	1
#define LEDERR	 4
#define DATERR	 5
#define CODERR	 6
#define NODATA	 7
#define PCERRS	 8
#define INDEX_STEP 200
#define GROUPS	14
#define NULL (void *)0

		/*----------------------------------------------
		|  number of accessible indices per structure  |
		|  group, to check access request.		         |
		-----------------------------------------------*/
static short size[GROUPS] =
			{
	P_SHORTS,	   /* p short   */
	P_FLOATS,	   /* p float   */
	D_SHORTS,	   /* d short   */
	D_FLOATS,	   /* d float   */
	E_SHORTS,	   /* e short   */
	E_FLOATS,	   /* e float   */
	S_SHORTS,	   /* s short   */
	S_FLOATS,	   /* s float   */
	T_SHORTS,	   /* t short   */
	T_FLOATS,	   /* t float   */
	LS_SHORTS,	 /* ls short   */
	LS_FLOATS,	 /* ls float   */
	LT_SHORTS,	 /* lt short   */
	LT_FLOATS	   /* lt float   */
};

static unsigned char fromsc[1024], tosc[1024];
static short error, inlength, outlength, *sptr;
static float *fptr;
static struct pkt_header *inhead = (struct pkt_header *) fromsc;
static char *indata;
static struct pkt_header *outhead = (struct pkt_header *) tosc;
static char *outdata;
static struct mack_pkt_header *synchead = (struct mack_pkt_header *) tosc;
static struct version_numbers vers = {0,PCA_PCVERSION};
float uncnv_float();
static long last_request;
int port_b_stopped; // stopped flag for port b
int fptr_flag;
int pwr_fail;        // power fail flag


/*----------------------- CLEARBUFFS ------------------------------
	clears LOC buffer when required for safety or other reasons...

	called at interrupt level AND normal level

-------------------------------------------------------------------*/

void clearbuffs(port)
int port;
{
int qid,perr;
		qid = 0;

		if(port == CON)
			qid = 9;
		if(port == LPT)
			qid = 8;

		do
   {
			sc_qaccept(qid,&perr);
   }
		while( ! perr ); 
}


/*--------------------------- SCTALK ------------------------------------
 |																																			|
 |	interrupted when ETX is detected on COM0,		    										|
 |																																			|
 -----------------------------------------------------------------------*/

void sctalk()
{
 void sctopc();
 char msg;
	short i, j;
 int perr;
 fpini();	// initialize FP stack pointer
 while(1)
   {
   inlength = 0;
	  indata = (char *) (fromsc + sizeof(*inhead));
	  outdata = (char *) (tosc + sizeof(*inhead));
   do
    {
    msg = sc_qpend(9,0L,&perr);
    fromsc[inlength++] = msg;
    }
   while ( msg != ETX );
		sctopc();
	  }
}

/*----------------------- STUFFDLES --------------------------------------
 |																																			 |
 |  To condition buffer by deconfusing...																 |
 |																																			 |
 ------------------------------------------------------------------------*/

void stuffdles()
{
   unsigned char    *iptr, *jptr;
   int	    i, dle_count = 0;

/*    FIRST COUNT 'CONTROL' CHARACTERS IN STRING FROM HEAD		*/
   for(i=0, iptr = tosc; i<outlength; i++, iptr++) {
      switch((*iptr) & 0x7F) {
      case DLE:
      case ETX:
      case DC1:
      case DC3:
         dle_count++;
      }
   }

/*    NOW WORKING BACKWARDS WE STUFF DLES PRECEDING THESE CHARACTERS	*/
   outlength += dle_count;
   jptr = iptr + dle_count;
   while((iptr != tosc) && dle_count) {
      *(--jptr) = *(--iptr);
      switch((*iptr) & 0x7F) {
      case DC1:
      case DC3:
      case ETX:
      case DLE:
         *jptr |= 0x40;	/* turn into 'Q' or 'S' */
         *(--jptr) = DLE;
         dle_count--;
         break;
      }
   }
}

/*---------------------------- REMOVEDLE --------------------------------
 |																																			|
 |      Remove stuffed DLEs												|
 |																																			|
 -----------------------------------------------------------------------*/

void removedle()
{
   unsigned char    *iptr, *jptr;
   int	    i;

/*    UNSTUFF FROM HEAD OF DATA					*/
   for(i=0, iptr=jptr=fromsc; i<inlength; i++, iptr++, jptr++) {

/*    IF DLE IN STREAM...						*/
      if(((*iptr) & 0x7F) == DLE) {

/*    HANDLE ^S, ^Q AND OTHERS					*/
         switch((*++iptr) & 0x7F) {
         case 'Q':	    /* XON */
         case 'S':	    /* XOFF */
         case 'C':	    /* ETX */
         case 'P':	    /* DLE */
            *jptr = *iptr & ~(0x40);
            break;
         default:
            *jptr = *iptr;
         }
         i++;

/*    OTHERWISE JUST COPY DATA					*/
      } else {
         *jptr = *iptr;
      }
   }

/*    RETURN STATUS AND LENGTH					*/
   inlength = jptr - fromsc;
}

/*------------------------------- CHECKECC ------------------------------
 |																																			|
 |  Verify ECC (checksum) of incoming message, and squawk if an error 	|
 |  is detected.																												|
 |																																			|
 -----------------------------------------------------------------------*/

short checkecc()
{
short calcbcc();
	short	*msgbcc;
	int		msglen = inlength - 1 - sizeof(*msgbcc);

/*		LOCATE MESSAGE BCC												*/
	msgbcc = (short *) &fromsc[msglen];

/*		CALCULATE BCC													*/
	if(*msgbcc == calcbcc(fromsc,msglen))
		return(ERR_NORMAL);
	else
		return(ERR_CHECKSUM);
}

/*-------------------------- DOECC ----------------------------------------
 |																																				|
 |  To calculate ErrorCheckCode (checksum) of output message.							|
 |																																				|
 -------------------------------------------------------------------------*/

void doecc()
{
	short *outecc;
 short calcbcc();

/*		CALCULATE BCC AND INSERT IN BUFFER							*/
	outecc = (short *) (tosc + outlength);
	*outecc = calcbcc(tosc,outlength);
	outlength += sizeof(*outecc);
}

/*----------------------------- CALCBCC ---------------------------------
|
|  Calculates the checksum of a block of data
|
-----------------------------------------------------------------------*/
short calcbcc(buffer,length)
unsigned char *buffer;
int		length;
{
   short bcc = 0;

   if(!buffer)
      return(0);
   while(length--)
      bcc += *buffer++;  /* Sum all len octets */
   bcc = -bcc;   /* 2's complement the sum */
   return(bcc);
}

/*----------------------------- PCTOSC ----------------------------------
 |																																			|
 |  To pass back answers for SC requests.																|
 |																																			|
 -----------------------------------------------------------------------*/

void pctosc()
{
 int i;
	doecc();					/* INSERT CHECKSUM	*/
	stuffdles();		 		/* STUFF DLEs		*/
	tosc[outlength++] = ETX;	/* INSERT ETX		*/
 for(i=0;i<=outlength;i++)
		 	putc_b(tosc[i]);
}

/*------------------------- GETPTR -------------------------------------
 |	get short and float pointers to structures.												 |
 |	There could be a more efficient way of establishing those					 |
 |	pointers, but the method used makes it absolutely clear.					 |
 ----------------------------------------------------------------------*/

void getptr(index)
short index;
{
	static void *grpptrs[14] = {
		&p.scflags,
		&p.megampfactor,
		&d.pcnumber,
		&d.deviation,
		&e.avcdelay,
		&e.volts,
		&s.naes,
		&s.nvolts,
		&t.naes,
		&t.nvolts,
		&ls.naes,
		&ls.nvolts,
		&lt.naes,
		&lt.nvolts
	};
	short	group; 
	short	offset;

	group = index / INDEX_STEP;
	offset = index % INDEX_STEP;

	fptr_flag = FALSE;

	if(group < GROUPS) {
		if(group % 2) {
			fptr = (float *) grpptrs[group];
			fptr = &fptr[offset];
     fptr_flag = TRUE;
		} else {
			sptr = (short *) grpptrs[group];
			sptr = &sptr[offset];
		}
	}
}

/*--------------------------GETVALUE-------------------------------------
|
| Returns a value referred to by the index and increments the value
|  pointer
|
-----------------------------------------------------------------------*/
getvalue(index,ptr)
int	index;
void	**ptr;
{
	float	*fp = (float *) *ptr;
	int		*sp = (int *) *ptr;

	getptr(index);
	if(fptr_flag) {
		cnv_float(fp++,*fptr);
		*ptr = (float *) fp;
	} else {
		*sp++ = *sptr;
		*ptr = (short *) sp;
	}
}
/*--------------------------SETVALUE-------------------------------------
|
| Sets a value referred to by the index and increments the value
|  pointer
|
-----------------------------------------------------------------------*/
setvalue(index,ptr)
int	index;
char **ptr;
{
	float    *fp = (float *) *ptr;
	int		*sp = (int *) *ptr;

	if(index == 0) {
		setscflags_service(sp++);
		*ptr = (char *) sp;
	} else {
		getptr(index);
		if(fptr_flag) {
			*fptr = uncnv_float(fp++);
			*ptr = (char *) fp;
		} else {
         *sptr = *sp++;
			*ptr = (char *) sp;
		}
	}
}
		
/*------------------------- RAMDUMP -------------------------------------
 |	to decode a RAM dump request, and give back a valid answer.					|
 -----------------------------------------------------------------------*/

void ramdump(indices,count,data)
int		*indices, count;
char	*data;
{
	short	i;
	char	*data2 = data;

	for(i=0; i<count; i++)
		getvalue(indices[i],&data2);
	outlength += (data2 - data);
}

/*--------------------------- RAMLOAD ----------------------------------
 |	to change PC RAM values upon SC request...												 |
 |	This procedure works in a fashion similar to ramdump(),						 |
 |	except that new value takes place of number of values.						 |
 |	RAM values are done one at a time.																 |
 ----------------------------------------------------------------------*/

void ramload(indices,count,data)
int *indices,count;
char *data;
{
	short	i;
   char *data2 = data;

	for(i=0; i<count; i++)
		setvalue(indices[i],&data2);
}

/*---------------------------------SERVICE_VERSION----------------------
|
| Send reply to version request
|
----------------------------------------------------------------------*/
service_version(data)
struct version_numbers *data;
{
	data->minor_vers = vers.minor_vers;
	data->major_vers = vers.major_vers;
	outlength += sizeof(*data);
}

/*----------------------------MIDNIGHT_SERVICE--------------------------
|
| Service midnight synch request
|
----------------------------------------------------------------------*/
midnight_service()
{
	time.hrs = d.hours = 0;
	time.min = d.minutes = 02;
	time.sec = d.seconds = 0;
	stime(&time);
}

/*----------------------------BASERES_SERVICE--------------------------
|
| service base resistance update request
|
---------------------------------------------------------------------*/
baseres_service(data)
struct hbres_comms *data;
{
	cnv_float(&data->prev_baserestarget,d.prev_baserestarget);
	cnv_float(&data->baserestarget,p.baserestarget);
	outlength += sizeof(*data);
}

/*-----------------------------HBSHIFT_SERVICE--------------------------
|
| Service request for heat balance shift accumulators
|
----------------------------------------------------------------------*/
hbshift_service(data)
struct hbshift_comms *data;
{
	data->n_anodes_set = d.n_anodes_set;
	data->n_anodes_set_prev = d.n_anodes_set_prev;
	data->sum_n_taps = d.sum_n_taps;
	data->sum_n_taps_prev = d.sum_n_taps_prev;
	cnv_float(&data->avg_shift_ce,d.avg_shift_ce);
	cnv_float(&data->avg_shift_ce_prev,d.avg_shift_ce_prev);
	cnv_float(&data->wt_al2o3_accum,d.wt_al2o3_accum);
	cnv_float(&data->wt_shift_al2o3_prev,d.wt_shift_al2o3_prev);
	cnv_float(&data->percent_theo_feedrate,d.percent_theo_feedrate);
	cnv_float(&data->ce_effect_feed_prev,d.ce_effect_feed_prev);
	cnv_float(&data->avg_goodsearch,d.avg_goodsearch);
	cnv_float(&data->avg_goodsearch_prev,d.avg_goodsearch_prev);
	cnv_float(&data->other_shift_addns,d.other_shift_addns);
	cnv_float(&data->other_shift_addns_prev,d.other_shift_addns_prev);
	cnv_float(&data->avg_res,d.avg_res);
	cnv_float(&data->avg_res_prev,d.avg_res_prev);
	cnv_float(&data->avg_rtarg,d.avg_rtarg);
	cnv_float(&data->avg_rtarg_prev,d.avg_rtarg_prev);
	cnv_float(&data->avg_acd,d.avg_acd);
	cnv_float(&data->avg_acd_prev,d.avg_acd_prev);
	cnv_float(&data->avg_avail,d.avg_avail);
	cnv_float(&data->avg_avail_prev,d.avg_avail_prev);
	cnv_float(&data->avg_qtarg,d.avg_qtarg);
	cnv_float(&data->avg_qtarg_prev,d.avg_qtarg_prev);
	cnv_float(&data->avg_qdelta,d.avg_qdelta);
	cnv_float(&data->avg_qdelta_prev,d.avg_qdelta_prev);
	cnv_float(&data->avg_qintegral,d.avg_qintegral);
	cnv_float(&data->avg_qintegral_prev,d.avg_qintegral_prev);

	outlength += sizeof(data);
}

/*----------------------------HBDATA2_SERVICE---------------------------
|
| Service request for second set of heat balance data
|
----------------------------------------------------------------------*/
hbdata2_service(data)
struct hb2_comms *data;
{
	cnv_float(&data->q_target,p.q_target);
	cnv_float(&data->r_delta,d.r_delta);
	cnv_float(&data->r_mean,d.r_mean);
	cnv_float(&data->i_mean,d.i_mean);
	cnv_float(&data->r_target,d.r_target);
	cnv_float(&data->p_feed_total,d.p_feed_total);
	cnv_float(&data->p_setting_total,d.p_setting_total);
	cnv_float(&data->p_additions_total,d.p_additions_total);
	cnv_float(&data->wt_al2o3_accum,d.wt_al2o3_accum);
	cnv_float(&data->sum_al2o3_addition,d.sum_al2o3_addition);
	cnv_float(&data->sum_al2o3_consum,d.sum_al2o3_consum);
	cnv_float(&data->percent_theo_feedrate,d.percent_theo_feedrate);
	cnv_float(&data->totalore,d.totalore);
	cnv_float(&data->total_umore,d.total_umore);
	cnv_float(&data->additions_alf3addns,d.additions_alf3addns);
	cnv_float(&data->additions_cryaddns,d.additions_cryaddns);
	data->tapsw = d.tapsw;
	data->setsw = d.setsw;
	data->t2_feed = p.t2_feed;
	data->t2_qintegral = p.t2_qintegral;
	data->t2_setting = p.t2_setting;
	data->t2_additions = p.t2_additions;
	cnv_float(&data->alpha_anticipation,p.alpha_anticipation);
	cnv_float(&data->heat_anticipation,d.heat_anticipation);
	cnv_float(&data->p_setting_transfer,d.p_setting_transfer);
	cnv_float(&data->p_additions_transfer,d.p_additions_transfer);
	cnv_float(&data->p_feed_transfer,d.p_feed_transfer);
	data->timeraises = s.timeraises;
	data->timelowers = s.timelowers;
	data->tmanraise = s.tmanraise;
	data->tmanlower = s.tmanlower;
	data->timeaehivolt = s.timeaehivolt;
	data->goodsearchtime = p.goodsearchtime;
	cnv_float(&data->p_ae,d.p_ae);
	cnv_float(&data->anode_vol,p.anode_vol);
	data->n_set = p.n_set;
	cnv_float(&data->qintegral_decay,d.qintegral_decay);
	data->shaftcounter = d.shaftcounter;
	
	outlength += sizeof(*data);
	d.totalore = d.total_umore = 0;
	d.additions_cryaddns = d.additions_alf3addns = 0;
}

/*---------------------------HBDATA1_SERVICE--------------------------
|
| Service request for first set of heat balance data
|
--------------------------------------------------------------------*/
hbdata1_service(data)
struct hb1_comms *data;
{
	cnv_float(&data->avg_acd_prev,d.avg_acd_prev);
	cnv_float(&data->alpha_ae,p.alpha_ae);
	cnv_float(&data->max_r_target,p.max_r_target);
	cnv_float(&data->min_r_target,p.min_r_target);
	data->n_anodes = p.n_anodes;
	data->no_unsched_set = d.no_unsched_set;
	data->min_set_freq = p.min_set_freq;
	data->anode_rota = p.anode_rota;
	data->rmean_period = p.rmean_period;
	data->imean_period = p.imean_period;
	cnv_float(&data->min_calc_volts,p.min_calc_volts);
	cnv_float(&data->alf3_per_tonne,p.alf3_per_tonne);
	cnv_float(&data->cry_per_tonne,p.cry_per_tonne);
	cnv_float(&data->rext,p.rext);
	cnv_float(&data->alpha_feed,p.alpha_feed);
	cnv_float(&data->alpha_set,p.alpha_set);
	cnv_float(&data->alpha_addn,p.alpha_addn);
	cnv_float(&data->max_q_target,p.max_q_target);
	cnv_float(&data->min_q_target,p.min_q_target);
	cnv_float(&data->ce,p.ce);
	data->t_pre = p.t_pre;
	cnv_float(&data->max_r_change,p.max_r_change);
	cnv_float(&data->p_additions,d.p_additions);
	cnv_float(&data->p_feed,d.p_feed);
	cnv_float(&data->p_setting,d.p_setting);
	cnv_float(&data->q_integral,p.q_integral);
	cnv_float(&data->p_absorb,d.p_absorb);
	cnv_float(&data->p_additions_avg,d.p_additions_avg);
	cnv_float(&data->p_cell,d.p_cell);
	cnv_float(&data->p_feed_avg,d.p_feed_avg);
	cnv_float(&data->p_reaction,d.p_reaction);
	cnv_float(&data->p_reaction_avg,d.p_reaction_avg);
	cnv_float(&data->p_setting_avg,d.p_setting_avg);
	cnv_float(&data->q_avail,d.q_avail);
	cnv_float(&data->q_delta,d.q_delta);
	cnv_float(&data->q_integral_max,p.q_integral_max);
	cnv_float(&data->q_integral_min,p.q_integral_min);

	outlength += sizeof(*data);
}

/*---------------------------GETCURRENT_SERVICE-------------------------
|
| Service request for current data
|
----------------------------------------------------------------------*/
getcurrent_service(data)
struct current_comms *data;
{
	cnv_float(&data->megamp,e.megamp * 1000);

	outlength += sizeof(*data);
}

/*-----------------------------SETSCFLAGS_SERVICE----------------------
|
| Service request to update SCFLAGS
|
---------------------------------------------------------------------*/
setscflags_service(data)
struct scflags_comms *data;
{
	short	oldscflags, ret;

	oldscflags = p.scflags;
	p.scflags = data->scflags;
	if(!TESTBIT(oldscflags,ENFEED) && TESTBIT(p.scflags,ENFEED))
		if( ! TESTBIT(e.feedflags,AEFD+FASTFD))
 			SETBIT(e.feedflags,NOMINALFD);
	ret = ENFEED+ENAEP+ENSTABIL+ENSEARCH+ENTAP+ENANSET;

	if((p.scflags & ret) == ret && TESTBIT(p.scflags,ENAVC+ENACDC))
		RESETBIT(e.pcflags,OFFAUTO);
	else
		SETBIT(e.pcflags,OFFAUTO);

	if(TESTBIT(p.scflags,POTOUT))
		RESETBIT(p.scflags,ENAVC+ENACDC+ENFEED+ENAEP+ENSTABIL+ENSEARCH
								     		+ENTAP+ENANSET);
	RESETBIT(e.pcflags,ONAVC+ONACDC);

	if(TESTBIT(p.scflags,ENAVC))
		SETBIT(e.pcflags,ONAVC);
	else if(TESTBIT(p.scflags,ENACDC))
		SETBIT(e.pcflags,ONACDC);

/*   if heat balance or avc is on and the other is enabled
	then set then r_target resistance to r_mean. */

	if( ! TESTBIT(oldscflags,ENHBC) && TESTBIT(p.scflags,ENHBC) &&
			TESTBIT(p.scflags,ENAVC) || ! TESTBIT(oldscflags,ENAVC) &&
	 		TESTBIT(p.scflags,ENAVC) && TESTBIT(p.scflags,ENHBC) ) 
		d.r_target = p.baserestarget;
}

/*--------------------------STARTSCH_SERVICE----------------------------
|
| Service request to start a search
|
----------------------------------------------------------------------*/
startsch_service()
{
	if(TESTBIT(p.scflags,ENSEARCH))
		tosc[outlength] = 599;
	else {
		SETBIT(e.feedflags,SEARCHREQ);
		d.timesearch = 1;
		tosc[outlength] = 0;
	}
}

/*---------------------------GETAEMAP_SERVICE--------------------------
|
| Service request for AE map information
|
---------------------------------------------------------------------*/
getaemap_service(data)
struct aemap_comms *data;
{
	short	i;

	for(i = 0; i < 24; i++)
		data->aemap[i] = m.aemap[i];
	data->aesperhour = d.aesperhour;
	data->hours = d.hours;
	outlength += sizeof(*data);
}

/*-------------------------- GETREPORT_SERVICE --------------------------
 |	to pass on data reports when requested. 			struct							 |
 |	Whichlog = 0 yields current shift accumulators,    s							 |
 |	Whichlog = 1 yields current day accumulators,	   t								 |
 |	Whichlog = 2 yields last shift accumulators,			ls							 |
 |	Whichlog = 3 yields last day accumulators,			lt								 |
 |		to get selected structure, it is transferred to  a.							 |
 ----------------------------------------------------------------------*/

getreport_service(whichlog,data)
short *whichlog;
struct datalog *data;
{
	float	*iptr;
	int		i;

	switch(*whichlog) {

/*		CURRENT SHIFT												*/
	case 0:
		*data = s;
		outlength += sizeof(*data);
		break;

/*		CURRENT DAY													*/
	case 1:
		*data = t;
		outlength += sizeof(*data);
		break;

/*	    LAST SHIFT													*/
	case 2:
		*data = ls;
		outlength += sizeof(*data);
		break;

/*		LAST DAY													*/
	case 3:
		*data = lt;
		outlength += sizeof(*data);
		break;

/*		INVALID														*/
	default:
		reply_status(ACK,ERR_INVPARAM);
		break;
	}

	data->summegamp *= 1000.;	  

/*		CONVERT TO DEC FORMAT										*/
	for(iptr = &(data->nvolts), i=0; i<24; i++, iptr++)
		cnv_float(iptr,*iptr);
	
	outlength += sizeof(*data);
}

/*--------------------------- ENGLOG -----------------------------------
 |	to send out requested getenglog_service data.																 |
 |	This includes scflags, and all of getenglog_service structure.								 |
 ----------------------------------------------------------------------*/

void getenglog_service(data)
struct eng_comms *data;
{
	float	*iptr, *optr;
	int		i;

	data->scflags = p.scflags;
    data->avcdelay = e.avcdelay;
    data->acdcdelay = e.acdcdelay;
    data->movement = e.movement;
    data->timelastraise = e.timelastraise;
    data->whenlastraise = e.whenlastraise;
    data->timelastlower = e.timelastlower;
    data->whenlastlower = e.whenlastlower;
    data->feedtime = e.feedtime;
    data->feedtimer = e.feedtimer;
    data->teorde = e.teorde;
    data->aetimer = e.aetimer;
    data->aehivoltime = e.aehivoltime;
    data->rangedelay = d.timesearch;
    data->noisedelay = e.noisedelay;
    data->noisebits = e.noisebits;
    data->searchtimer = e.searchtimer;
    data->pcflags = e.pcflags;
    data->voltflags = e.voltflags;
    data->feedflags = e.feedflags;

	for(iptr = &e.volts, optr = &(data->volts), i=0; i<27; i++)
		cnv_float(optr++,*iptr++);
    cnv_float(&data->megamp,e.megamp * 1000.);

	outlength += sizeof(*data);
}

/*-----------------------------MASTERESET_SERVICE-----------------------
|
| Service a request to set the PC clock
|
----------------------------------------------------------------------*/
mastereset_service(data)
struct pcclock_comms *data;
{
	time.hrs = d.hours = data->hrs;
	time.min = d.minutes = data->mins;
	time.sec = d.seconds = data->secs;
}

/*--------------------------PCCLOCK_SERVICE---------------------------
|
| Service request to get PC clock values
|
--------------------------------------------------------------------*/
pcclock_service(data)
struct pcclock_comms *data;
{
	data->hrs = time.hrs;
	data->mins = time.min;
	data->secs = time.sec;
}

/*--------------------------GETTHERM_SERVICE-------------------------
|
| Service request for thermocouple data
|
-------------------------------------------------------------------*/
gettherm_service(data)
struct therm_comms *data;
{
	short	index, ret;

	for(index = 0; index < 50; index++) {
		data->tcs[index] = mv.tcs[index];
	}

	for(index = 0; index < 4; index++) {
		ret = (mv.fluxmv[index]+0.0000005)*1000000;
		if(ABS(ret) > 32000)
			ret = 9999;
		data->fluxmv[index] = ret;
	}
	outlength += sizeof(*data);
}

/*------------------------------GETLOGDATA_SERVICE----------------------
|
| Service request for periodic logging data
|
---------------------------------------------------------------------*/
getlogdata_service(data)
struct log_comms *data;
{
	data->nvolt = logg.nvolt;
	data->namp = logg.namp;
	data->nres = logg.nres;
	data->nacd = logg.nacd;
	data->nlonoise = logg.nlonoise;
	data->nhinoise = logg.nhinoise;
	cnv_float(&data->sumvolt,logg.sumvolt);
	cnv_float(&data->sqvolt,logg.sqvolt);
	cnv_float(&data->sumamp,logg.sumamp);
	cnv_float(&data->sqamp,logg.sqamp);
	cnv_float(&data->sumres,logg.sumres);
	cnv_float(&data->sqres,logg.sqres);
	cnv_float(&data->sumacd,logg.sumacd);
	cnv_float(&data->sqacd,logg.sqacd);
	cnv_float(&data->sumlonoise,logg.sumlonoise);
	cnv_float(&data->sqlonoise,logg.sqlonoise);
	cnv_float(&data->sumhinoise,logg.sumhinoise);
	cnv_float(&data->sqhinoise,logg.sqhinoise);

	outlength += sizeof(*data);
}

/*--------------------------GETAEDATA_SERVICE--------------------------
|
| Service request for AE data
|
---------------------------------------------------------------------*/
getaedata_service(data)
struct ae_comms *data;
{
	data->aesperhour = d.aesperhour;
	cnv_float(&data->avgaevolt,d.avgaevolt);
	cnv_float(&data->avgaeamp,d.avgaeamp);
	cnv_float(&data->aedur,d.aedur);
	cnv_float(&data->vae,d.vae);
	cnv_float(&data->pctaehiv,d.pctaehiv);
	cnv_float(&data->maxaevolt,e.maxaevolt);

	outlength += sizeof(*data);
}

/*------------------------------EVENTSOK_SERVICE-----------------------
|
| Service request to clear events
|
---------------------------------------------------------------------*/
eventsok_service()
{
	int		i;

	for(i=0; i<6; i++)
		d.savevents[i] = 0;
}

/*-------------------------GETADDITIONS_SERVICE------------------------
|
| Service request for additions data
|
---------------------------------------------------------------------*/
getadditions_service(data)
struct additions_comms *data;
{
	data->hbore = d.hbore;
    data->uhbore = d.uhbore;
	cnv_float(&data->hb_alf3addns,d.hb_alf3addns);
	cnv_float(&data->hb_cryaddns,d.hb_cryaddns);
	data->hb_nsetting = d.hb_nsetting;

	outlength += sizeof(*data);
}

/*--------------------------GETANALOGS_SERVICE------------------------
|
| Service request for analog MV channels data
|
--------------------------------------------------------------------*/
getanalogs_service(data)
struct analog_comms *data;
{
	int		i;
	for(i = 0; i < 26; i++)	
		cnv_float(&data->probemv[i],(mv.probemv[i]+0.00005)*10000);
	outlength += sizeof(*data);
}

/*---------------------------GETEVENTS_SERVICE----------------------
|
| Service request for events data
|
------------------------------------------------------------------*/
getevents_service(data)
struct event_comms *data;
{
	short	*events, i;

	events = &d.event1;
	for(i=0; i<6; i++) {
		d.savevents[i] |= *(events+i);
		*(events+i) = 0;
		data->events[i] = d.savevents[i];
	}
	data->events[6] = 0;
	outlength += sizeof(*data);
}

/*------------------------------GETSTATUS_SERVICE----------------------
|
| Service request for engineering status values
|
---------------------------------------------------------------------*/
getstatus_service(data)
struct status_comms *data;
{
	data->pcflags = e.pcflags;
	data->voltflags = e.voltflags;
	data->feedflags = e.feedflags;
	cnv_float(&data->volts1min,d.volts1min);
	cnv_float(&data->amps1min,d.amps1min);
	cnv_float(&data->acd1min,d.acd1min);
	cnv_float(&data->slope1min,d.slope1min);

	outlength += sizeof(*data);
}

/*---------------------------------GETVALUES_SERVICE------------------
|
| Service HB status information request
|
----------------------------------------------------------------------*/
getvalues_service(data)
struct value_comms *data;
{
	data->pcflags = e.pcflags;
	data->voltflags = e.voltflags;
	data->feedflags = e.feedflags;
	cnv_float(&data->volts1min,d.volts1min);
	cnv_float(&data->amps1min,d.amps1min);
	cnv_float(&data->acd1min,d.acd1min);
	cnv_float(&data->slope1min,d.slope1min);

	outlength += sizeof(*data);
}

/*----------------------------GETMONITOR_SERVICE-----------------------
|
| Service request for monitoring data
|
---------------------------------------------------------------------*/
getmonitor_service(data)
struct monitor_comms *data;
{
	short	index;

	data->mindex = vr.mindex;

	for(index = 0; index <= data->mindex; index++) {
		cnv_float(&data->mvolts[index],vr.mvolts[index]);
		cnv_float(&data->mres[index],vr.mres[index]);
		cnv_float(&data->mssp[index],vr.mssp[index]);
	}
	outlength += sizeof(*data);
}

/*----------------------------REPLY_STATUS------------------------------
|
| Send an error (NAK/ACK) reply to the master with a status code
|
----------------------------------------------------------------------*/
reply_status(control,error)
int control,error;
{
	outhead->control = control;
	if(inhead->control & 0x80)
		outhead->control |= 0x80;
	outhead->status = error;
}

/*----------------------------------- SCTOPC ---------------------------
 |	to answer SC outside Com interrupt. i.e. when a buffer is in.			 |
 |	answer with code 499 indicates and invalid request...							 |
 |	otherwise each code is briefly outlined...												 |
 ----------------------------------------------------------------------*/

void sctopc()
{
	short *cptr, size;
	struct req_code {
		int	minor;
		int	major;
	} *req_code;

/*		STRIP DOWN INCOMING PACKET									*/
	removedle();
	outhead->stx = STX;
	reply_status(ACK,ERR_NORMAL);
	outhead->request = inhead->request;
	outlength = sizeof(*outhead);

/*		CHECK BCC - IF ERROR SEND NAK								*/
	if(error = checkecc()) {
		reply_status(NAK,error);

/*		IF DC4 - SEND DC1											*/
/*		IF ENQ - SEND ACK WITH DATA									*/
	} else if ((inhead->control&0x7F) == ENQ) {
#ifdef OK
		req_code = (struct req_code *) &inhead->request;

		switch(req_code->major) {

/*		CONTROL MESSAGES										*/
		case 0:
#endif
			switch( (int) (inhead->request & 0xFFFF) ) {

/*		IF MSYNC - SEND SSYNC						*/
			case RQ_VERSION & 0xFFFF:
				service_version(outdata);
				break;
#ifdef OK
			}

/*		DATA MESSAGES											*/
		case 0x1000:
			switch(req_code->minor) {
#endif
			case RQ_MIDNIGHT & 0xFFFF:
				midnight_service();
				break;

			case RQ_BASERES & 0xFFFF:
				baseres_service(outdata);
				break;

			case RQ_HBSHIFT & 0xFFFF:
				hbshift_service(outdata);
				break;

			case RQ_HBDATA2 & 0xFFFF:
				hbdata2_service(outdata);
				break;

			case RQ_HBDATA1 & 0xFFFF:
				hbdata1_service(outdata);
				break;

			case RQ_GETCURRENT & 0xFFFF:
				getcurrent_service(outdata);
				break;

			case RQ_SETSCFLAGS & 0xFFFF:
				setscflags_service(indata);
				break;

			case RQ_STARTSCH & 0xFFFF:	   /* SC wants some searching !!  */
				startsch_service();
				break;
	
			case RQ_GETAEMAP & 0xFFFF:
				getaemap_service(outdata);
				break;
	
			case RQ_GETREPORT & 0xFFFF:	       /* data report to SC   */
				getreport_service(indata,outdata);
				break;		    

			case RQ_GETENGLOG & 0xFFFF:	       /* give SC data to show engineering log   */
				getenglog_service(outdata);
				break;

			case RQ_MASTERESET & 0xFFFF:
				mastereset_service(indata);
				break;
	
			case RQ_PCCLOCK & 0xFFFF:
				pcclock_service(outdata);
				break;
	
			case RQ_GETTHERM & 0xFFFF:
				gettherm_service(outdata);
				break;
	
			case RQ_GETLOGDATA & 0xFFFF:
				getlogdata_service(outdata);
				break;
	
			case RQ_GETAEDATA & 0xFFFF:
				getaedata_service(outdata);
				break;
	
			case RQ_EVENTSOK & 0xFFFF:
				eventsok_service();
				break;
	
			case RQ_GETADDITIONS & 0xFFFF:
				getadditions_service(outdata);
				break;
	
			case RQ_GETANALOGS & 0xFFFF:
				getanalogs_service(outdata);
				break;

			case RQ_GETEVENTS & 0xFFFF:
				getevents_service(outdata);
				break;
	
			case RQ_GETSTATUS & 0xFFFF:
				getstatus_service(outdata);
				break;
	
			case RQ_UPLOAD & 0xFFFF:
				size = (inlength-sizeof(*inhead)-sizeof(struct pkt_trailer))
				 /sizeof(short);
				ramdump(indata,size,outdata);
				break;
	
			case RQ_DOWNLOAD & 0xFFFF:
				cptr = (short *) indata;
				ramload(&cptr[1],*cptr,&cptr[(*cptr)+1]);
				ramdump(&cptr[1],*cptr,outdata);
				break;
	
			case RQ_GETVALUES & 0xFFFF:
				getvalues_service(outdata);
				break;
	
			case RQ_GETMONITOR & 0xFFFF:
				getmonitor_service(outdata);
				break;
	
			default:
				reply_status(NAK,ERR_INVREQUEST);
				break;
			}
#ifdef OK
			break;

		default:
			reply_status(NAK,ERR_INVREQUEST);
			break;
		}
#endif
		last_request = inhead->request;

/*		IF ACK - COMPLETE THE TRANSACTION							*/
	} else if ((inhead->control&0x7F) == ACK) {
		switch( (int) (last_request & 0xFFFF) ) {

		case RQ_GETLOGDATA & 0xFFFF:		/* CLEAR MONITORING PACKET */
			vr = zvr;
			break;

		case RQ_GETEVENTS & 0xFFFF:			/* RESET EVENTS			*/
			eventsok_service();
			break;

		case RQ_GETADDITIONS & 0xFFFF:		/* RESET ADDITIONS		*/
			d.hb_alf3addns = d.hb_cryaddns = d.uhbore = 0;
			d.hbore = 0;
			d.hb_nsetting = 0 ;

		case RQ_GETVALUES & 0xFFFF:			/* RESET LOGGING		*/
			logg.nvolt = logg.namp = logg.nres = logg.nacd = logg.nlonoise =
			 logg.nvolt = logg.namp = logg.nres = logg.nacd = logg.nlonoise =
			 logg.nhinoise = 0;
			logg.sumvolt = logg.sqvolt = logg.sumamp = logg.sqamp = logg.sumres =
			 logg.sqres = logg.sumacd = logg.sqacd = logg.sumlonoise =
			 logg.sqlonoise = logg.sumhinoise = logg.sqhinoise = 0.0;
			logg.nhinoise = 0;
			logg.sumvolt = logg.sqvolt = logg.sumamp = logg.sqamp = logg.sumres =
			logg.sqres = logg.sumacd = logg.sqacd = logg.sumlonoise =
			logg.sqlonoise = logg.sumhinoise = logg.sqhinoise = 0.0;
			break;
		}
		last_request = 0;

		d.fcom = FALSE;
		return;

/*		NAK all other unrecognised codes							*/
	} else {
		reply_status(NAK,ERR_BADCONTROL);
	}

	pctosc();
}

/*--------------------------- CNV_FLOAT ------------------------------
|
| This routine converts 8086 IEEE floating format to DEC IEEE floating
| format by swapping words and incrementing the exponent
|
--------------------------------------------------------------------*/
cnv_float(dec_value,i8086_value)
float	i8086_value;
struct {
	unsigned himantissa : 8;
	unsigned exponent : 7;
	unsigned sign : 1;
	unsigned lomantissa : 16;
} *dec_value;
{
	union {
		struct {
			unsigned lomantissa : 16;
			unsigned himantissa : 8;
			unsigned exponent : 7;
			unsigned sign : 1;
		} bits;
		float	fvalue;
	} in_value;

	in_value.fvalue = i8086_value;
	dec_value->sign = in_value.bits.sign;
	dec_value->exponent = in_value.bits.exponent+1;
	dec_value->himantissa = in_value.bits.himantissa;
	dec_value->lomantissa = in_value.bits.lomantissa;
}

/*------------------------- UNCNV_FLOAT ------------------------------
|
| This routine converts DEC IEEE floating format to 8086 IEEE floating
| format by swapping words and decrementing the exponent
|
--------------------------------------------------------------------*/
float uncnv_float(dec_value)
struct {
	unsigned himantissa : 8;
	unsigned exponent : 7;
	unsigned sign : 1;
	unsigned lomantissa : 16;
} *dec_value;
{
	union {
		struct {
			unsigned lomantissa : 16;
			unsigned himantissa : 8;
			unsigned exponent : 7;
			unsigned sign : 1;
		} bits;
		float	fvalue;
	} out_value;

	out_value.bits.sign = dec_value->sign;
	out_value.bits.exponent = dec_value->exponent-1;
	out_value.bits.himantissa = dec_value->himantissa;
	out_value.bits.lomantissa = dec_value->lomantissa;
	return(out_value.fvalue);
}

