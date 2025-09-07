/* =========================================================================

	    H	 E    A    T	B    A	  L    .    C

 This port derived from version 3.2 on VSC1, Comalco Ltd. Bell Bay Tas.
	Ported by Realtime engineering, Goldendale Wa. USA, (509) 773-3796

Modified:
	14/11/89	IDJ
	07/12/89	IDJ		Fix up handling of Al2O3
					Removal of heat integral zeroing
	28/12/89	IDJ		Reinstallation of q_integral zeroing

========================================================================= */

float decay();
#include <pacmth.h>		/* PACLIB math header */
#include	<stdio.h>
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"
/* #define debug */

#define VERSION_NUMBER 4.00	/* future version number */
#define BRTARGET_DEV 0.01	 /* deviation in baserestarget before event */

/*	PROCESS CONSTANTS	 */

#define CONSTANT_A	      126000.			       /* kJ/mol */
#define CONSTANT_B		 (4222.8 - 5.*H_ALO_DISS)   /* kJ/Mole */
#define FARADAYS_CONSTANT    9.64867e4		       /* Coulombs/mol */
#define H_ALO_DISS		 185.76 		       /* kJ/Mole */
#define M_ALO			    (102./1000.)		    /* kg/Mole */
#define H_CARB			 17.41				  /* kJ/Mole */
#define M_CARB			 (12./1000.)		       /* kg/Mole */
#define DENSITY_CARB	      1500.
#define H_ALF3			 123.3				  /* kJ/Mole  */
#define M_ALF3			 (84./1000.)		       /* kg/Mole */
#define H_CRY			    298.2				  /* kJ/Mole  */
#define M_CRY			    (210./1000.)		    /* kg/Mole */

#define SIZE_SAVEDATA	      120	   /* MINUTE PERIODS */
#define SPREAD_PERIOD	   96	      /* TEN-MINUTE PERIODS */
#define SECS_PER_SHIFT	      8*3600.	/* SECONDS */
#define ONE_MINUTE		 60.	   /* SECONDS */
#define TEN_MINUTE		 600.	   /* SECONDS */
#define NUM_1MIN_READINGS    10       /* FOR A TEN MIN. ROLLING AVG. */
#define AE_RES_OFFSET	      40.	   /* 5Ohms	*/
#define DATA_COUNT_LIMIT     500      /* PREVENTS CNT ROLL TO ZERO */
#define MAX_DOWN_TIME	      60	      /* MINS POT OFF_LINE BEFORE HB VARS ZEROed */
#define TWENTY_4_HRS	      24	      /* SET REGISTERED ONLY ONCE EVERY 24hrs */
#define  J_CONV 			 0.6	   /* CONVERSION FACTOR kW.10min TO MJ	*/
#define  MAX_V		      100.     /* MAX. POSSIBLE POT VOLTAGE */
#define MAX_I		     0.15     /* MAX. POSSIBLE POT MAMPS      */
#define  MIN_CALC_AMPS	      0.005    /* MIN. MAMPS IF VOLTS > 'min_calc_volts'                */

static short low_load_flag;
static short ae_flag;
static short pot_down_count;
static short pot_time_up;
static short setting_timer;
static short minute_index;
static float i_onemin[120];
static float r_onemin[120];

/* =======================================================================

ROUTINE:	onemin_calc()

INPUTS: 	none

OUTPUTS:	none

SIDE_EFFECTS:
		Updates heatbal accumulators from global section representing
		accumulated power calculations of the pot.

DESCRIPTION:
		This routine periodically updates the accumulated power
		inputs and consumption of the reduction cell and copies
		data from the global structure to the heatbal structure.

=========================================================================
*/

onemin_calc()
{
    short	i, j;
    float	set_energy;		/*	kW	*/
    float	local_hbore;

/*  ENSURE INTERRUPTS DONT UPSET ORE COUNTERS			*/
    local_hbore = d.pc_hbore;
    d.pc_hbore = 0.0;

/*  IF ONE MINUTE VALUE OF CURRENT IS ZERO, DO NOT
	 PERFORM ONE MINUTE CALCULATIONS			*/

    if( ( d.amps1min  > 0. ) &&
      ( d.amps1min  < MAX_I ) &&
      ( d.volts1min > 0. ) &&
      ( d.volts1min < MAX_V ) ) {

/*	COUNT ACCUMULATED DATA */
	d.data_count++;

/*	ENSURE COUNTER DOES NOT ROLL AROUND TO ZERO			*/
	if( d.data_count > DATA_COUNT_LIMIT )
	    d.data_count = DATA_COUNT_LIMIT;

/*	SET THE CURRENT MINUTE INDEX		*/
	minute_index = ( minute_index + 1) % SIZE_SAVEDATA;

/*	STORE CURRENT AMPERAGE AND RESISTANCE	*/
/*	- if voltage is less than 'min_calc_volts' there is a potential
	  calculation error; hence estimate resistance as target.
	- if amperage is less than 'MIN_CALC_AMPS' ( and voltage >
	  'min_calc_volts') there is a potential error; hence assume
	  amperage acquisition error and save nominal amperage. 	*/

	if(d.volts1min < p.min_calc_volts) {
	    r_onemin[minute_index] =  d.r_target ;
	    i_onemin[minute_index] = ( d.amps1min * 1.0e3 );
	} else if( d.amps1min < MIN_CALC_AMPS ) {
	    r_onemin[minute_index] = (d.volts1min - p.backemf) / p.inom;
	    i_onemin[minute_index] = (p.inom * 1.0e3);
	} else {
	    r_onemin[minute_index] = (d.volts1min - p.backemf) / d.amps1min;
	    i_onemin[minute_index] = (d.amps1min * 1.0e3);
	}

/*	ACCUMULATE p_feed	*/
	d.p_feed += ( local_hbore + d.pc_uhbore ) *
	  ( H_ALO_DISS ) / (M_ALO * TEN_MINUTE);

/*	ACCUMULATE p_setting	*/
/*	- ensure that setting is not normally registered more than once
     in 'min_set_frequency' hrs n.b. count-up timer used.
	- the heat integral is zeroed on setting and the energy needed
	  for this subtracted from the 'instantaneous' setting energy   */

	if(d.nsetting && (setting_timer > (p.min_set_freq * 60))) {
	    setting_timer = 0;

	    set_energy = p.n_set * DENSITY_CARB * p.anode_vol * H_CARB *
	      ( 970 - p.t_pre ) / ( M_CARB * 1000 );

 /*	Integral zeroed 						   */
	    if((p.q_integral > 0.) && (p.alpha_set > 0.1)) {
		if(p.q_integral <= (( set_energy / 1000.) * p.alpha_set)) {
		    set_energy -= p.q_integral * 1000. / p.alpha_set ;
		    p.q_integral = 0.;
		} else if(p.q_integral > (set_energy/1000.)*p.alpha_set) {
		    p.q_integral -= ( set_energy / 1000.) * p.alpha_set ;
		    set_energy = 0. ;
		}
	    }

/*	Distribute setting energy	*/
	    d.p_setting += set_energy / TEN_MINUTE;

/*	Increment timer */
	} else if(setting_timer <= (p.min_set_freq * 60))
	    setting_timer++;
	else
	    setting_timer = p.min_set_freq * 60 + 1;
	d.nsetting = 0;

/*	ACCUMULATE p_additions	*/
	d.p_additions += d.alf3addns * H_ALF3 / M_ALF3 / TEN_MINUTE;
	d.p_additions += d.cryaddns * H_CRY / M_CRY / TEN_MINUTE;

/*	ACCUMULATE MATERIAL MASS ADDITIONS	*/

/*	ACCUMULATE sum_al2o3_addition	*/
	d.sum_al2o3_addition += local_hbore + d.pc_uhbore;

/*	SET FLAGS ON DETECTION OF LOW LOAD & ANODE EFFECT		*/
/*	- only one occurance of these exceptional conditions is required
	  to set the appropriate flag. Once set, the flag will remain set
	  until reset in tenmin_calc.	*/

	if((d.amps1min < p.loamplimit) || (low_load_flag))
	    low_load_flag = 1;
	else
	    low_load_flag = 0;

	if((d.volts1min > p.aevoltage ) || (ae_flag))
	    ae_flag = 1;
	else
	    ae_flag = 0;

/*	CALCULATE AE ENERGY (MJ) DURING THE MINUTE	*/
	if(d.volts1min > p.aevoltage)
	    d.p_ae += 60 * (r_onemin[minute_index] - d.r_target)
	     * d.amps1min * d.amps1min	;
    }

/*	7-DEC-89 IDJ ACCUMULATE VALUES				*/
    d.sum_totalore += local_hbore;
    d.sum_umore += d.pc_uhbore;
    d.totalore += local_hbore;
    d.total_umore += d.pc_uhbore;
    d.additions_cryaddns += d.cryaddns;
    d.additions_alf3addns += d.alf3addns;
    d.n_anodes_set += d.nsetting;  /* heatbal, shift total */
    d.other_shift_addns += d.cryaddns + d.alf3addns;
    d.pc_uhbore = 0.0;
    d.alf3addns = d.cryaddns = 0.0;
}



/*=======================================================================

ROUTINE:	tenmin_calc()

INPUTS: 	none

OUTPUTS:	none

SIDE_EFFECTS:
		Calculates results of a heat balance equation, and optionally
		communicates the results to the pot computer.

DESCRIPTION:
		This routine performs the heat balance calculation to
		produce a new target resistance.  This target resistance
		is optionally sent to the pot computer for closed-loop
		control, but is always available in the global section
		for display.

=========================================================================
*/

tenmin_calc()
{
    short	i, j, k, l;
    float	mean_buf();
    float	calc_p_absorb();
    float	event_data;
    static float old_baserestarget = 0.0;	/* 14/11/89 IDJ */

/* -----------------------------------------------------------------------
	MAKE LONG TERM HEAT BALANCE CALCULATIONS ( CHANGE Q_TARGET )
----------------------------------------------------------------------- */

/*	LIMIT CHECK FOR MANUAL CHANGES Q_TARGET 			*/
       if ( p.q_target < p.min_q_target ) {
	  p.q_target = p.min_q_target ;
       } else {
	  if ( p.q_target > p.max_q_target )
	     p.q_target = p.max_q_target ;
       }

/* -----------------------------------------------------------------------
	MAKE SHORT TERM HEAT BALANCE CALCULATIONS ( CHANGE RES_TARGET )
----------------------------------------------------------------------- */

/*	DETERMINE HEAT BALANCE PERIOD		*/

/*	CALCULATE r_mean AND i_mean FOR CALCULATION OF r_target 	*/

       d.r_mean = mean_buf(r_onemin,SIZE_SAVEDATA,
	MIN(p.rmean_period,d.data_count), minute_index);

       d.i_mean = mean_buf(i_onemin,SIZE_SAVEDATA,
	MIN(p.imean_period,d.data_count), minute_index);

       if(!d.p_feed_old)
	   d.p_feed_old = d.p_feed;

       if(!d.p_setting_old)
	   d.p_setting_old = d.p_setting;

       if(!d.p_additions_old)
	   d.p_additions_old = d.p_additions;

/*	SUM THEORETICAL WEIGHT OF Al2O3 CONSUMED			*/
       d.sum_al2o3_consum += M_ALO * ( d.i_mean * 1000. ) /
	   (6.0 * FARADAYS_CONSTANT) * ( p.ce / 100. ) * TEN_MINUTE;

/*	CALCULATE THE WEIGHT OF Al2O3 ACCUMULATED IN SOLN. UP TO PRESENT */
       d.wt_al2o3_accum = d.sum_al2o3_addition - d.sum_al2o3_consum;

/*	CALCULATE THE RATIO OF ADDED Al2O3 TO CONSUMED Al2O3 AND	*/
/*	EXPRESS AS PERCENTAGE OF THEORETICAL FEED RATE			*/
       if(d.sum_al2o3_consum != 0.0)
	   d.percent_theo_feedrate =
	    ( d.sum_al2o3_addition / d.sum_al2o3_consum ) * p.ce;
       else
	   d.percent_theo_feedrate = 0.0;

/*	CALCULATE p_absorb, HENCE q_avail	*/
      d.p_absorb = calc_p_absorb();

/*	CALCULATE POWER INPUT TO CELL ( LESS EXTERN AND AE HEAT LOSSES) IN kW */
      d.p_cell = ((d.i_mean * d.r_mean) + (p.backemf * 1.0e3) -
	(d.i_mean * p.rext)) * d.i_mean * 1.0e-3 -
	(d.p_ae / J_CONV) * (1.0 - p.alpha_ae);

       d.q_avail = d.p_cell - d.p_absorb;
       d.q_background = d.p_cell - d.p_background ;

/*	CALCULATE POWER DIFFERENCE AND ENERGY INTEGRAL EXCESS/DEFICIT	*/
       d.q_delta = d.q_avail - p.q_target;
       d.dq_background = d.q_background - p.q_target ;

       p.q_integral += d.q_delta * J_CONV;
       d.qintegral_decay = decay(p.q_integral, p.t2_qintegral );
       p.q_integral -= d.qintegral_decay;

       if(p.q_integral > p.q_integral_max)
	   p.q_integral = p.q_integral_max;
       else if(p.q_integral < p.q_integral_min)
	   p.q_integral = p.q_integral_min;

/*	CALCULATE r_delta IN uOhms  (n.b. parameter inom is Mamps)     */
       if(d.i_mean) {
	   d.heat_anticipation = p.alpha_anticipation * d.dq_background;
	   d.r_delta = - (d.heat_anticipation +
	    p.q_integral / J_CONV) * 1.0e3 / (p.inom * p.inom * 1.0e6);
       } else
	   d.r_delta = 0.0;

/*	RESTRICT THE MAX CHANGE OF NEW r_target IN TEN MIN PERIOD	*/
       if( fabs( d.r_delta ) < p.max_r_change )
	   d.r_target = d.r_target + d.r_delta;
       else if(d.r_delta < 0.0)
	   d.r_target = d.r_target - p.max_r_change;
       else
	   d.r_target = d.r_target + p.max_r_change;

/*	LIMIT ABSOLUTE VALUE OF R_TARGET	*/
       if(d.r_target > p.max_r_target)
	   d.r_target = p.max_r_target;
       if(d.r_target < p.min_r_target)
	   d.r_target = p.min_r_target;

	/* update the heat balance base res target */
       if( TESTBIT(p.scflags,ENHBC) ) {
	   p.baserestarget = d.r_target;
	   d.deviation = ABS(p.baserestarget - e.smoothres);
	   if(d.deviation > p.avcband)
	       e.avcdelay = 10;

/* 14/11/89 IDJ modification start					*/
	   if(ABS(p.baserestarget - old_baserestarget) > BRTARGET_DEV) {
	       d.prev_baserestarget = old_baserestarget;  /* PLB 7-DEC-1989 */
	       SETBIT(d.event4,HBRESTARG);
	       old_baserestarget = p.baserestarget;
	   }
/* 14/11/89 IDJ modification end					*/
       }

/*	RESET AE & LOW LOAD FLAGS		*/

/*	- if conditions still exist, these flags will be set in onemin_calc */

      ae_flag = 0;
      low_load_flag = 0;

/* compute heat balance averages for shift */
/* sums maintain accumulated totals, reset as shift boundry, avg is
	running average over shift, calculated at tem minute intervals */

      d.sum_avg_avail+= d.q_avail;
      d.sum_avg_qdelta += d.q_delta;
      d.sum_avg_qintegral += p.q_integral;
      d.sum_avg_qtarg += p.q_target;
      d.sum_avg_res += d.r_mean;
      d.sum_avg_rtarg += d.r_target;
      d.sum_avg_shift_ce += p.ce;
      d.n_avg_hb++; /* N counts */
      d.avg_res = d.sum_avg_res / d.n_avg_hb;
      d.avg_rtarg = d.sum_avg_rtarg / d.n_avg_hb;
      d.avg_avail = d.sum_avg_avail / d.n_avg_hb;
      d.avg_qtarg = d.sum_avg_qtarg / d.n_avg_hb;
      d.avg_qdelta = d.sum_avg_qdelta / d.n_avg_hb;
      d.avg_qintegral = d.sum_avg_qintegral / d.n_avg_hb;
      d.avg_shift_ce = d.sum_avg_shift_ce / d.n_avg_hb;
      init_accumulators();    /* clear out one minute accumulators */
}


/* =======================================================================

ROUTINE:	init_accumulators()

INPUTS: 	none

OUTPUTS:	none

SIDE_EFFECTS:
		Resets all the accumulated data back to 0

DESCRIPTION:
		This routine cleans up after all accumulated data has been
		processed in tenmin_calc.

=========================================================================
*/

init_accumulators()
{
    short i, j;

/*	ZERO THE ACCUMULATED VALUES		*/
    d.p_reaction = 0.;
    d.p_ae = 0.;
    p.no_unsched_set = 0.;
    d.p_feed_old = d.p_feed;
    d.p_setting_old = d.p_setting;
    d.p_additions_old = d.p_additions;
}


/* =======================================================================

ROUTINE:	init_hbdata()

INPUTS: 	none

OUTPUTS:	none

SIDE_EFFECTS:
		Resets heatbal data count to zero and accumulated values to zero

DESCRIPTION:
	This routine is called at main to initialize the heat balance data.

=========================================================================
*/

init_hbdata()
{
    short	i, j;

    d.data_count = 0;
    minute_index = 0;
    pot_time_up = 0;
    setting_timer = p.min_set_freq * 60 ;

/*	ZERO THE MATERIAL BALANCE ACCUMULATORS	*/
    d.sum_al2o3_addition = 0.0;
    d.sum_al2o3_consum = 0.0;

/*	ZERO P_ABSORB COMPONENTS		*/
    d.p_feed_total = 0.0;
    d.p_setting_total = 0.0;
    d.p_additions_total = 0.0;
    d.p_reaction = 0.0;
    d.p_ae = 0.;
    p.no_unsched_set = 0.;

/*	ZERO HEAT BALANCE QUANTITIES		*/
    d.p_cell = 0.;
    d.p_absorb = 0.0;
    d.q_avail = 0.0;
    p.q_integral = 0.0;
    d.q_delta = 0.0;

/*	ZERO THE ACCUMULATED SPREAD VALUES	*/
    d.p_feed = 0.;
    d.p_setting = 0.;
    d.p_additions = 0.;
    d.p_feed_old = 0.0;
    d.p_setting_old = 0.0;
    d.p_additions_old = 0.0;

/*	ZERO THE AVERAGED VALUES		*/
    d.p_reaction_avg = 0.;
    d.p_feed_avg = 0.;
    d.p_setting_avg = 0.;
    d.p_additions_avg = 0.;

/*	ZERO AVERAGES OF CURRENT & RESISTANCE	*/
    d.i_mean = 0.0;
    d.r_mean = 0.0;
    d.r_target = p.baserestarget;
    d.prev_baserestarget = 0.0;

/*	ZERO ONEMIN CURRENT & RESISTANCE ARRAY	*/
    for(j=0; j<SIZE_SAVEDATA; j++) {
	r_onemin[j] = 0.0;
	i_onemin[j] = 0.0;
    }

/*	ZERO AE & LOW LOAD DETECTION FLAGS	*/
    ae_flag = 0;
    low_load_flag = 0;

}



/* =======================================================================

FUNCTION:	decay();

INPUTS: Value to be decayed, time constant in minutes.
OUTPUTS:	Amount of decay

SIDE_EFFECTS:	none

DESCRIPTION:
		This routine calculates the exp decy for ten minute period.

=========================================================================
*/

float decay(a,b)
float a,b;
{
    return(a*(1-exp((TEN_MINUTE/ONE_MINUTE) * -0.6931 / b )));
}

/* =======================================================================

ROUTINE:	calc_p_absorb();

OUTPUTS:	absorbed power for pot

SIDE_EFFECTS:	none

DESCRIPTION:
		This routine calculates the power absorbed in the pot.

=========================================================================
*/

float calc_p_absorb()
{
   short   j;

/*	CALCULATE p_reaction_avg IN kW		*/
    d.p_reaction_avg = d.i_mean *
     ( CONSTANT_A + CONSTANT_B * p.ce ) / ( 3. * FARADAYS_CONSTANT );

/* n.b. inom is in Mamps			*/
    d.p_background = p.inom * 1.0e3 *
     ( CONSTANT_A + CONSTANT_B * p.ce ) / ( 3. * FARADAYS_CONSTANT);

/*	CALCULATE p_feed_avg			*/
    d.p_feed_avg = 10. * p.ce * d.i_mean * ( H_ALO_DISS ) /
     (3.*FARADAYS_CONSTANT * 2. );

/*	n.b. inom is in Mamps			*/
    d.p_background += 10. * p.ce * p.inom * 1.0e3 *
      H_ALO_DISS / ( 3.* FARADAYS_CONSTANT * 2. ) * (1.- p.alpha_feed);

/*	CALCULATE p_setting_avg 		*/
    d.p_setting_avg = p.n_anodes / ( p.anode_rota * SECS_PER_SHIFT) *
      DENSITY_CARB * p.anode_vol * (970 - p.t_pre) *
       H_CARB / ( M_CARB * 1000.);

    d.p_background += p.n_anodes / ( p.anode_rota * SECS_PER_SHIFT) *
      DENSITY_CARB * p.anode_vol * ( 970 - p.t_pre ) *
       H_CARB / ( M_CARB * 1000. ) * ( 1. - p.alpha_set ) ;

/*	CALCULATE p_additions_avg		*/
    d.p_additions_avg = p.alf3_per_tonne * 9.0 *
      d.i_mean * p.ce / 9.65e9 * H_ALF3 / M_ALF3 *
      + p.cry_per_tonne * 9.0 * d.i_mean * p.ce / 9.65e9 * H_CRY / M_CRY;

/*	n.b. inom is in Mamps			*/
    d.p_background += p.alf3_per_tonne * 9.0 *
      p.inom * 1.0e3 * p.ce / 9.65e9 * H_ALF3 / M_ALF3 * (1.- p.alpha_addn)
      + p.cry_per_tonne * 9.0 *
      p.inom * 1.0e3 * p.ce / 9.65e9 * H_CRY / M_CRY * (1.- p.alpha_addn) ;

/*	ENERGY DISTRIBUTION FOR SPECIAL SETTING CASE e.g. burnoffs.
	  Note that the spread is  divided by 'alpha_set' so all the
	  required heat is added to the pot (ie no background). 	*/

    if(( p.no_unsched_set > 0.) && ( p.alpha_set > 0.1))
	d.p_setting += p.no_unsched_set * DENSITY_CARB * p.anode_vol *
	 (970 - p.t_pre) * H_CARB/ (M_CARB * 1000) / (TEN_MINUTE * p.alpha_set);

/*	SUM INTERMITTANT & CONTINUOUS COMPONENTS
		CONVERT TO UNITS OF POWER , kW		    */
    d.p_feed_transfer = decay(d.p_feed,p.t2_feed);
    d.p_feed -= d.p_feed_transfer;

    d.p_feed_total = (p.alpha_feed * d.p_feed_transfer +
       ( 1. - p.alpha_feed) * d.p_feed_avg);

    d.p_background += d.p_feed_transfer * p.alpha_feed;

    d.p_setting_transfer =  decay(d.p_setting,p.t2_setting);
    d.p_setting -= d.p_setting_transfer;

    d.p_setting_total = (p.alpha_set * d.p_setting_transfer +
      ( 1. - p.alpha_set) * d.p_setting_avg);

    d.p_background += d.p_setting_transfer * p.alpha_set;

    d.p_additions_transfer = decay(d.p_additions,p.t2_additions);
    d.p_additions -= d.p_additions_transfer;

    d.p_additions_total = (p.alpha_addn * d.p_additions_transfer +
      ( 1. - p.alpha_addn) * d.p_additions_avg);

    d.p_background += d.p_additions_transfer * p.alpha_addn;

    return(d.p_reaction_avg + d.p_feed_total +
      d.p_setting_total + d.p_additions_total);
}


/* =======================================================================

ROUTINE:	mean_buf(array,size,period,cur_ptr);

INPUTS: 	array	- address of ( pointer to ) floating array
		size	- size of floating array
			period	- no. of points to average over
			cur_ptr - current array pointer

OUTPUTS:	mean of supplied data

SIDE_EFFECTS:	none

DESCRIPTION:
		This routine calculates a mean of a set of data within
		a circular buffer.

=========================================================================
*/

float mean_buf(array,size,period,cur_ptr)
float	array[];
short	size, period, cur_ptr;
{
    short		i, j;
    float	value = 0.;
    if(!period)
	return(0.0);
    for(i=0, j=(cur_ptr + size - period+1)%size; i < period; i++, j=(j+1)%size)
	value += array[j];
    return(value/period);
}
