/*-----------------------------------------------------------------
	communication routines for EMC pc.
			   21/10/88
-----------------------------------------------------------------*/

#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"
#include <ctype.h>			
#include <pacmth.h>		/* PACLIB math header */


		/*-----------------------------------
		|  characters, and error code defs  |
		|  for communications.		    |
		-----------------------------------*/
#define ACK	'\x06'
#define COMA	 ','
#define EOT	'%'
#define NIL	'\0'
#define NOERR	 0
#define LEDERR	 4
#define DATERR	 5
#define CODERR	 6
#define NODATA	 7
#define PCERRS	 8
#define INDEX_STEP 200
#define GROUPS	14
		/*----------------------------------------------
		|  number of accessible indices per structure  |
		|  group, to check access request.		   |
		----------------------------------------------*/
static short size[GROUPS] = {
    P_SHORTS,	   /* p short */
    P_FLOATS,	   /* p float */
    D_SHORTS,	   /* d short */
    D_FLOATS,	   /* d float */
    E_SHORTS,	   /* e short */
    E_FLOATS,	   /* e float */
    S_SHORTS,	   /* s short */
    S_FLOATS,	   /* s float */
    T_SHORTS,	   /* t short */
    T_FLOATS,	   /* t float */
    LS_SHORTS,	  /* ls short */
    LS_FLOATS,	  /* ls float */
    LT_SHORTS,	  /* lt short */
    LT_FLOATS	  /* lt float */
    };

char fromsc[256], tosc[2048], *strcat(), *strcpy();
short ecount[PCERRS];
int port_b_stopped; // stopped flag for port b
int pwr_fail;        // power fail flag

extern void dumpvars();

/*----------------------- CLEARBUFFS ------------------------------
	clears LOC buffer when required for safety or other reasons...

	called at interrupt level AND normal level

-------------------------------------------------------------------*/

void clearbuffs(port)
int port;
{
int qid,perr;
int num, ret,i;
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


/*---------------------- BADCHAR ---------------------------------
	to test for kosher incoming messages code.
	said code can only be signed numeric with ',' separators.
------------------------------------------------------------------*/

int badchar(c)
char c;
{
    switch(c)
		{
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
	case ',':
	case '-':
	case '.':
	case ' ':
			return (FALSE);
	default:
			return (TRUE);
    }
}


/*-------------------------- STRIPEOT ---------------------------
	to clean up buffer, strip terminating EOT, make sure a NUL
	byte is appended, and check for leading characters validity.

	called at interrupt level

-----------------------------------------------------------------*/

int stripeot(msg,nc)
char *msg;
int nc;
{
    int ret, i, suspect;
		 msg[nc] = NIL;
    msg[nc+1] = NIL;
    suspect = FALSE;
    for(i = 0; msg[i]; i++)
 	 {
		  if(msg[i] == EOT)
 		  {
		    msg[i] = NIL;
		    break;
		  }
		  else
			  if(badchar (msg[i]))
			  suspect = TRUE;
	   }

   if(suspect)
		return (DATERR);
   else
		return (NOERR);
}


/*-------------------------- SKIPCHR --------------------------
	exactly what it implies: skip along a string s, past a
	given character c.
	this is used to decode successive fields of an incoming com.
---------------------------------------------------------------*/

char *skipchr(msg,c)
char *msg,c;
{
int i; // max count for field before fail 
    while(*msg != c )
		++msg;
    return (++msg);
}


/*------------------------ PCTOSC ------------------------------
	to pass back answers for SC request to me personally.
	i.e. directed to my own PC number.
	The answer was encoded in sctalk() or sctopc().
----------------------------------------------------------------*/

void pctosc()
{
int i;
    d.timenocomms = 0;
		 i = 0;
	   strcat(tosc,"%\015\n");	/* while debugging: CR,LF */
    while(tosc[i] != NIL )
    {
		 	putc_b(tosc[i++]);
    }
}


/*------------------------- CHECKINDEX -------------------------
	to verify validity of data dump or load address.
----------------------------------------------------------------*/

int checkindex(index,group)
short *index, group;
{
   if(group)
		*index %= (group * INDEX_STEP);
   if(group > GROUPS || (*index > size[group] - 1))
		{
		ecount[CODERR]++;
		return (FALSE);
	}
	else
		return (TRUE);
}


/*----------------------- CHECKNUMBER --------------------------
	to clamp number of values requested to a max so as not to
	exceed the lout buffer (254 max).
----------------------------------------------------------------*/

int checknumber(index,number,group)
short index,number,group;
{
    int maxnumber;

    maxnumber = size[group] - index;
    if(group % 2)
		maxnumber += size[group+1];
    return (number > maxnumber ? maxnumber : number);
}


/*------------------------- GETPTR -----------------------------
	get short and float pointers to structures.
	There could be a more efficient way of establishing those
	pointers, but the method used makes it absolutely clear.
----------------------------------------------------------------*/

int getptr(group,sptr,fptr)
short group;
float *fptr;
short *sptr;
{

   switch(group)
		{
	case 0:
			sptr = &p.scflags;
		break;
	case 1:
			fptr = &p.megampfactor;
		break;
	case 2:
			sptr = &d.pcnumber;
		break;
	case 3:
			fptr = &d.deviation;
		break;
	case 4:
			sptr = &e.avcdelay;
		break;
	case 5:
			fptr = &e.volts;
		break;
	case 6:
			sptr = &s.naes;
		break;
	case 7:
			fptr = &s.nvolts;
		break;
	case 8:
			sptr = &t.naes;
		break;
	case 9:
			fptr = &t.nvolts;
		break;
	case 10:
			sptr = &ls.naes;
		break;
	case 11:
			fptr = &ls.nvolts;
		break;
	case 12:
			sptr = &lt.naes;
		break;
	case 13:
			fptr = &lt.nvolts;
		break;
	default:
		break;
	}
 return( ! (group % 2) );
}


/*------------------------- RAMDUMP ----------------------------
	to decode a RAM dump request, and give back a valid answer.
	In case the user get carried away and requests more values
	than can fit into one lout buffer, a check is made to ensure
	that long answers are chopped off...
----------------------------------------------------------------*/

void ramdump(pos)
char *pos;
{
float *fptr;
short *sptr;
char *skipchr();
short index, number, i, group;
char aval[32];

			/*--------------------------------------------------
			|  index is the first parameter after the pcnumber	|
			|  and how many values are wanted (number) is the	|
			|  next parameter after that... 	     |
			---------------------------------------------------*/
	index = atoi(pos);
	group = index / INDEX_STEP;		/* = 0 >= 14 */
	if(checkindex(&index,group)) {
		pos = skipchr(pos,COMA);		/* skip index */
		number = atoi(pos);
		number = checknumber(index,number,group);
		if(getptr(group,&sptr,&fptr))
			{	       /* get "short" data types */
		  sptr += index;
		  i = number;
		  while(i--)
				{
				sprintf(aval,"%d,",*sptr++);
				strcat(tosc,aval);
				if(strlen(tosc) > 245)
					{
				  i = -1;
				  break;
					}
			}
			}
		else
			{	       /* the request is for "float" data types */
		fptr += index;
		i = number;
		while(i--)
				{
				sprintf(aval,"%f,",*fptr++);
				strcat(tosc,aval);
				if(strlen(tosc) > 240)
				break;
			}
			}
		}
	else
		strcpy(tosc,"499,");
}


/*--------------------------- RAMLOAD ----------------------------
	to change PC RAM values upon SC request...
	This procedure works in a fashion similar to ramdump(),
	except that new value takes place of number of values.
	RAM values are done one at a time.
------------------------------------------------------------------*/

void ramload(pos)
char *pos;
{
float *fptr;
short *sptr;
char *skipchr();
int index, group;
char aval[2];

    aval[0] = NIL;
    index = atoi(pos);
    group = index / INDEX_STEP; 		    /* = 0->7 */
    if(checkindex(&index,group))
		    {
		    pos = skipchr(pos,COMA);		/* skip index */
		    if(getptr(group,&sptr,&fptr))
		    sptr[index] = atoi(pos);
		    else
		    fptr[index] = atof(pos);
		    sprintf(aval,"%c,",ACK);
		    strcat(tosc,aval);
 	    }
	  else
		  strcpy(tosc,"499,");
 }


/*--------------------------- ENGLOG -----------------------------
	to send out requested englog data.
	This includes scflags, and all of englog structure.
------------------------------------------------------------------*/

void englog(sptr,fptr)
float *fptr;
short *sptr;
{
int i;
char aval[32];

    sprintf(aval,"%d,",p.scflags);
    strcat(tosc,aval);
    getptr(4);

    for(i = 0; i <= 18; i++)
		{
		if(i == 12)
			{ /*27/4/88  replace 'rangedelay' with 'timesearch'*/
		sprintf(aval,"%d,",d.timesearch);
		strcat(tosc,aval);

			}
		else
			{
		sprintf(aval,"%d,",sptr[i]);
		strcat(tosc,aval);
			}
	}

    getptr(5);
    for(i = 0; i <= 26; i++)
		{
		if(i == 1)
		sprintf(aval,"%.3f,",fptr[i]*1000.0);
		else
			if(i == 14)
			sprintf(aval,"%.3f,",fptr[i]) ;
			else
			sprintf(aval,"%.2f,",fptr[i]);
		strcat(tosc,aval);
	}
}


/*-------------------------- SUMSLOG ----------------------------
	to pass on data reports when requested. 			struct
	Whichlog = 0 yields current shift accumulators,    s
	Whichlog = 1 yields current day accumulators,	   t
	Whichlog = 2 yields last shift accumulators,			ls
	Whichlog = 3 yields last day accumulators,			lt
	  to get selected structure, it is transferred to  a.
------------------------------------------------------------------*/

void sumslog(whichlog)
int whichlog;
{
    int i;
    char aval[32];

    switch(whichlog)
		{
	case 0:
//			a = s;
		break;

	case 1:
//			a = t;
		break;

	case 2:
//			a = ls;
		break;

	case 3:
//			a = lt;
		break;
	}

    a.floats[2] *= 1000.;			    /* REV 3 */
    for(i = 0; i < REPORT_SHORTS; i++)
		{
		sprintf(aval,"%d,",a.shorts[i]);
		strcat(tosc,aval);
	}

/*  sprintf(aval,"%ld,%ld",a.longs[0],a.longs[1]);        REV 3
    strcat(tosc,aval);
*/
    for(i = 0; i < REPORT_LONGS; i++)
		{     /* REV 3 */
		sprintf(aval,"%ld,",a.longs[i]);
		strcat(tosc,aval);
	}

    for(i = 0; i < REPORT_FLOATS; i++)
		{
				/*	if(i == 2)					    REV 3
					a.floats[i] *= 1000.0;
				*/

		if(i < 12)
			sprintf(aval,"%.0f,",a.floats[i]);
		else
			sprintf(aval,"%.2f,",a.floats[i]);
		strcat(tosc,aval);
	}
}


/*--------------------------- SCTALK -----------------------------
	interrupted when EOT is detected on COM0,
	checks if message is for me, if it is, check its validity,
	to send back the answer.

	called at interrupt level

------------------------------------------------------------------*/

void sctalk()
{
extern int port_b_stopped;
int perr,i;
long msg;
int nc;
void dosctalk();

  fpini();	// initialize FP stack pointer

	while(1)
		{
		nc = 0;

   tosc[0]=0;tosc[1]=0;
		do    // strip leading garbage off
     {
       msg = sc_qpend(9,0L,&perr);
     } while( msg != '-' && ! isdigit(msg) ); // - or digit is ok
   fromsc[nc++] = msg;

		do   // buffer the characters to fromsc
     {
       msg = sc_qpend(9,0L,&perr);
       fromsc[nc++] = msg;
     } while ( msg != '%' && nc < 1023 );
		dosctalk(fromsc,nc);
	}
}

/*--------------------------- DOSCTALK -----------------------------

------------------------------------------------------------------*/
void dosctalk(msg,nc)
char *msg;
int nc;
{
void sctopc();
char *skipchr();
int ret, code, pcnum;
int stime();
float current;

    ecount[0]++;
		 ret = stripeot(msg,nc);
		 if(ret)
		 {
		 	ecount[ret]++;
		 	return;
		 }
		 else
		 {
		 /*---------------------------------------------
		 |  this looks like an acceptable message, it  |
		 |  always starts with CODE, and is usually	  |
		 |  followed by a pc number...		 |
		 ---------------------------------------------*/
		 		code = atoi(msg);
		 		msg = skipchr(msg,COMA);	/* point to second param */
		 		pcnum = atoi(msg);	      /* just in case */
		 	}

			if((code >= 400 && code < 440) && pcnum != d.pcnumber)
				return;
		      /*-------------------------------
		      |   this message is not for me  |
		      |   it probably is for someone  |
		      |   else down the line...!      |
		      -------------------------------*/

		switch(code)
		{
		case 440:			       /* midnite synch */
		time.hrs = d.hours = 0;
		time.min = d.minutes = 02;
		time.sec = d.seconds = 0;
		ret = stime(&time);
		return;

		default:
		strcpy(tosc,fromsc);
   sctopc(msg,code,pcnum);
		return;
		}
}


/*----------------------------------- SCTOPC ---------------------
	to answer SC outside Com interrupt. i.e. when bid by pctosp
	answer with code 499 indicates and invalid request...
	otherwise each code is briefly outlined...
------------------------------------------------------------------*/

void sctopc(pos,code,pcnum)
char *pos;
int code,pcnum;
{
float *fptr;
short *sptr;
char *skipchr(), buf[256];
int index, ret, i, hr, min, sec, seq, what, oldscflags, idata;
short *events;
float rsec, current, local_hbore;


    switch(code) {

       /* heatbal dynamic variables. polled on demand, section 1 of 2 */

	    /*
	    Added by PLB 7-DEC-89
	    - added case 441 to return old and new baserestarget
	    */

    case 441:
	    sprintf(buf,"%.2f,%.2f,",d.prev_baserestarget,p.baserestarget);
	    strcat(tosc,buf);
	    break;

    case 439:
    dumpvars();
	    break;

    case 431:			   /* heatbal, ver 1.0 29/9/89 */
	    sprintf(buf,"%.2f,%.2f,%.2f,%.2f,%d,%.2f,%d,%d,%d,%d,%.2f,"
		  "%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%d,%.2f,%.2f,%.2f,"
		  "%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,",	    d.avg_acd_prev,p.alpha_ae,p.max_r_target,p.min_r_target,
	    p.n_anodes,d.no_unsched_set,p.min_set_freq,p.anode_rota,
	    p.rmean_period,p.imean_period,p.min_calc_volts,p.alf3_per_tonne,
	    p.cry_per_tonne,p.rext,p.alpha_feed,p.alpha_set,p.alpha_addn,
	    p.max_q_target,p.min_q_target,p.ce,p.t_pre,p.max_r_change,
	    d.p_additions,d.p_feed,d.p_setting,p.q_integral,d.p_absorb,
	    d.p_additions_avg,d.p_cell,d.p_feed_avg,d.p_reaction,
	    d.p_reaction_avg,d.p_setting_avg,d.q_avail,d.q_delta,
	    p.q_integral_max,p.q_integral_min );
	    strcat(tosc,buf);
 	break;

    /* heatbal dynamic variables. polled on demand, section 2 of 2 */

    case 432:				       /* heatbal, ver 1.0 29/9/89 */
	    sprintf(buf,"%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,"
		    "%.2f,%.3f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%d,%d,%.2f,"
		    "%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%d,%d,%d,%d,"
		    "%d,%d,%.2f,%.2f,%d,%.2f,%d,",
	    p.q_target,d.r_delta,d.r_mean,d.i_mean,d.r_target,d.p_feed_total,
	    d.p_setting_total,d.p_additions_total,d.wt_al2o3_accum,
	    d.sum_al2o3_addition,d.sum_al2o3_consum,d.percent_theo_feedrate,
	    d.totalore,d.total_umore,d.additions_alf3addns,d.additions_cryaddns,
	    d.tapsw,d.setsw,
	    p.t2_feed,p.t2_qintegral,p.t2_setting,p.t2_additions,
	    p.alpha_anticipation,d.heat_anticipation,d.p_setting_transfer,
	    d.p_additions_transfer,d.p_feed_transfer,s.timeraises,
	    s.timelowers,s.tmanraise,s.tmanlower,s.timeaehivolt,
	    p.goodsearchtime,d.p_ae,p.anode_vol,p.n_set,d.qintegral_decay,
	    d.shaftcounter);
	    strcat(tosc,buf);
	   d.totalore = d.total_umore = 0;
	   d.additions_cryaddns = d.additions_alf3addns = 0;
	  break;

    /* heatbal shift variables, polled on demand */

    case 433:					     /* heatbal, ver 1.0 29/9/89 */
	    sprintf(buf,"%d,%d,%d,%d,%.3f,%.3f,%.3f,%.3f,"
     "%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,"
     "%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,",
	    d.n_anodes_set,d.n_anodes_set_prev,d.sum_n_taps,d.sum_n_taps_prev,
	    d.avg_shift_ce,d.avg_shift_ce_prev,d.wt_al2o3_accum,
	    d.wt_shift_al2o3_prev,d.percent_theo_feedrate,d.ce_effect_feed_prev,
	    d.avg_goodsearch,d.avg_goodsearch_prev,d.other_shift_addns,
	    d.other_shift_addns_prev,d.avg_res,d.avg_res_prev,d.avg_rtarg,
	    d.avg_rtarg_prev,d.avg_acd,d.avg_acd_prev,d.avg_avail,
	    d.avg_avail_prev,d.avg_qtarg,d.avg_qtarg_prev,d.avg_qdelta,
	    d.avg_qdelta_prev,d.avg_qintegral,d.avg_qintegral_prev);
	    strcat(tosc,buf);
	  break;

    case 430:	    /* give accumulated com errors and zero them */
	      for(i = 0; i < PCERRS; i++)
         {
	          sprintf(buf,"%d,",ecount[i]);
	          strcat(tosc,buf);
	          ecount[i] = 0;
	        }
	    break;

    case 429:		   /* all-right pass on line current */
	      current = e.megamp * 1000;
	      sprintf(buf,"%.3f,",current);
	      strcat(tosc,buf);
    break;

    case 428:		   /* stop that pc NOW */
	      // clearint(SIG_PER1); fix fix fix ######			     /* stop clock */
	      sprintf(buf,"%c,",ACK);
	      strcat(tosc,buf);
	      break;

    case 427:		   /* change scflags */
	      oldscflags = p.scflags;
	      p.scflags = atoi(skipchr(pos,COMA));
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
	      else
	            if(TESTBIT(p.scflags,ENACDC))
		        SETBIT(e.pcflags,ONACDC);

	        /*	   if heat balance or avc is on and the other is enabled
			        then set then r_target resistance to r_mean. */

	      if( ! TESTBIT(oldscflags,ENHBC) && TESTBIT(p.scflags,ENHBC) &&
	      TESTBIT(p.scflags,ENAVC) || ! TESTBIT(oldscflags,ENAVC) &&
	      TESTBIT(p.scflags,ENAVC) && TESTBIT(p.scflags,ENHBC) ) {
	          d.r_target = p.baserestarget;
	      }

	    sprintf(buf,"%c,",ACK);
	    strcat(tosc,buf);
	    break;

    case 426:		   /* SC wants some searching !! */
			if(!TESTBIT(p.scflags,ENSEARCH))
			strcpy(tosc,"599,");
			else
				{
			SETBIT(e.feedflags,SEARCHREQ);
			d.timesearch = 1;
			sprintf(buf,"%c,",ACK);
			strcat(tosc,buf);
				}
		break;

	case 425:	       /* a good guess, it is the aemap */
			for(i = 0; i < 24; i++)
				{
			    sprintf(buf,"%d,",m.aemap[i]);
			    strcat(tosc,buf);
				}
			sprintf(buf,"%d,%d,",d.aesperhour,d.hours);
			strcat(tosc,buf);
		break;

	case 424:	       /* to fix ri.ifeed array */
			d.cfeed = ri.ifeed = p.inom;
			for(i = 0; i < 60; i++)
 			ri.mamps[i] = ri.ifeed;
			sprintf(buf,"%c,",ACK);
			strcat(tosc,buf);
		break;

	case 423:	       /* data report to SC */
			pos = skipchr(pos,COMA);
			what = atoi(pos);
			if(what < 0 || what > 3)
				{
	  		strcpy(tosc,"499,");
		  	break;
				}
			sumslog(what);
		break;		    /*	REV 3 */

	case 422:	       /* give SC data to show engineering log */
			englog(&sptr,&fptr);
			break;

		case 421:	      /* periodic heatbal status report */
			sprintf(buf,"%d,%d,%d,%f,%f,%f,%f,",e.pcflags,e.voltflags,e.feedflags
				,d.volts1min,d.amps1min,d.acd1min,d.slope1min);
			strcat(tosc,buf);
		break;

	case 420:	       /* please reset my internal clock */
			pos = skipchr(pos,COMA);
			time.hrs = d.hours = atoi(pos);
			pos = skipchr(pos,COMA);
			time.min = d.minutes = atoi(pos);
			pos = skipchr(pos,COMA);
			time.sec = d.seconds = atoi(pos);
			ret = stime(&time);
			sprintf(buf,"%c,",ACK);
			strcat(tosc,buf);
		break;

	case 418:	       /* to check PC realtime from SC */
			sprintf(buf," %d:%d:%d,",time.hrs,time.min,time.sec);
			strcat(tosc,buf);
		break;

	case 417:	       /* giving a picture of the current TCS */
			for(index = 0; index < 50; index++)
				{
 			if(index < 8)
					sprintf(buf,"%.2f,",mv.tcs[index]);
	  		else
					{
		  			ret = mv.tcs[index];
			  		sprintf(buf,"%d,",ret);
					}
			  strcat(tosc,buf);
				}

			for(index = 0; index < 4; index++)
				{
		  	ret = (mv.fluxmv[index]+0.0000005)*1000000;
			  if(ABS(ret) > 32000)
					ret = 9999;
			  sprintf(buf,"%d,",ret);
			  strcat(tosc,buf);
				}
		break;

	case 416:
				/*-------------------------------------
			|  getting pot monitoring data. Data  |
			|  collection is started when MONITOR |
			|  is set in scflags. Reset will stop |
			|  the process. 			 |
			-------------------------------------*/

		ret = vr.mindex;
		sprintf(buf,"%d,",ret);
		strcat(tosc,buf);

		for(index = 0; index <= ret; index++)
			{
		sprintf(buf,"%.3f,%.3f,%.3f,",vr.mvolts[index]
			,vr.mres[index],vr.mssp[index]);
		strcat(tosc,buf);
			}
		vr = zvr;	/* clear monitor structure */
		break;

	case 415:	       /* special post-ae data */
		sprintf(buf,"%d,%.2f,%.3f,%.0f,%.3f,%.1f,%.1f,",
		d.aesperhour,d.avgaevolt,d.avgaeamp,
		d.aedur,d.vae,d.pctaehiv,e.maxaevolt);
		strcat(tosc,buf);
		break;

	case 414:	/* SC acknowleges valid events, clear them  */
	    for(i=0; i<6; i++)
		d.savevents[i] = 0;
	    sprintf(buf,"%c,",ACK);
	    strcat(tosc,buf);
	    break;

	case 413:	       /* send bath addition data & clear */
	    local_hbore = d.hbore;
	    d.hbore = 0;
	    sprintf(buf,"%.3f,%.3f,%.1f,%.1f,%d,",local_hbore,
	      d.uhbore,d.hb_alf3addns,d.hb_cryaddns,d.hb_nsetting);
	    strcat(tosc,buf);
	    d.hb_alf3addns = d.hb_cryaddns = d.uhbore = 0;
	    d.hb_nsetting = 0 ;
	    break;

		case 412:	       /* send 26 probe mvs channels */
			for(i = 0; i < 26; i++)
				{
			ret = (mv.probemv[i]+0.00005)*10000;
			sprintf(buf,"%d,",ret);
			strcat(tosc,buf);
				}
		break;

	case 411:	       /* only for work-station debug */
			sprintf(buf,"%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,",
				d.event1,d.event2,d.event3,d.event4,d.event5,d.event6,
				e.pcflags,e.voltflags,e.feedflags,p.scflags);
				strcat(tosc,buf);
			events = &d.event1;
			for(i=0; i<6; i++)
			d.savevents[i] = *(events+i) ;
		break;

	case 410:	       /* get events, and save them  |
				|  a dummy event7 is sent for |
				|  compatibility wth pot 40.. */
		events = &d.event1;
			for(i=0; i<6; i++)
				{
			d.savevents[i] |= *(events+i);
			*(events+i) = 0;
			sprintf(buf,"%d,",d.savevents[i]);
			strcat(tosc,buf);
				}
			sprintf(buf,"%d,",0);
			strcat(tosc,buf);
		break;

	case 409:					 /* REV 3 */
			sprintf(buf,"%ld,%ld,%ld,%ld,%ld,%ld,"
				"%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f",
			logg.nvolt,logg.namp,logg.nres,logg.nacd,logg.nlonoise,logg.nhinoise,
			logg.sumvolt,logg.sqvolt,logg.sumamp,logg.sqamp,logg.sumres,logg.sqres,
			logg.sumacd,logg.sqacd,logg.sumlonoise,logg.sqlonoise,logg.sumhinoise,
			logg.sqhinoise);
			logg.nvolt = logg.namp = logg.nres = logg.nacd = logg.nlonoise =
			logg.nhinoise = 0;
			logg.sumvolt = logg.sqvolt = logg.sumamp = logg.sqamp = logg.sumres =
			logg.sqres = logg.sumacd = logg.sqacd = logg.sumlonoise = logg.sqlonoise =
			logg.sumhinoise = logg.sqhinoise = 0.0;
			strcat(tosc,buf);
		break;

	case 400:	       /* periodic status report */
			sprintf(buf,"%d,%d,%d,%f,%f,%f,%f,",
				e.pcflags,e.voltflags,e.feedflags
				,d.volts1min,d.amps1min,d.acd1min,d.slope1min);
			strcat(tosc,buf);
		break;

	default:
			pcnum = ABS(code);
			/*-----------------------------------------
			|  an acceptable pc number between 1 and  |
			|  HIPCNUM. If it positive, the customer  |
			|  wants a RAMDUMP, but if it is negative |
			|  it is because he wants to change one   |
			|  of my RAM values.		      |
			-----------------------------------------*/

			if(pcnum == d.pcnumber)
				{
			if(code < 0)
					ramload(pos);
			else
					ramdump(pos);
				break;
				}
			else
				{
			return; 	    /* ignore request as it was not for me  */
				}
			}
	pctosc();
}

