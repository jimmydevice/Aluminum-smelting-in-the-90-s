/**************************************************************************
  handlers.c  --  "C" level application process control device drivers
  Copyright 1990, Industrial Control Resources
 
  file name:	 handlers.c
 
  Board: 		UMAC 6000
 
  Date:		Jun 19, 1990       
 
**************************************************************************/

#include "7210.h"    /* GPIB contraption */
#include "6242.h"    /* clock */
#include "8254.h"    /* Programmable interval timers */
#include "8255.h"    /* Programmable parallel interface and digital I/O */
#include "88681.h"   /* duart  ( channels 0 and 1 ) */
#include "ad574.h"   /* Analog to digital converter */
#include "8259.h"    /* interrupt status bits for A to D converter */
#include "8251.h"    /* SIO for rtscope or flat display comms */
#include <pacmth.h>		/* PACLIB math header */

#define FALSE 0
#define TRUE -1

int adc_count;
int adc_chan;
int adc_err;
int five_volt;
int analog_inp;
int lamps;
int dio_out[6];
int dio_in[6];
int analog_in_busy;

int evcount_chan0;		// global overflow 
int evcount_chan1;		// global overflow 

	typedef unsigned char byte;

	struct dioTable
		{
		byte iotype;
		byte brd;
		byte port;
		byte data;
	} dios[16];

 short dio_config_val = 0;

	struct scanTable
		{
		byte mode;
		byte brd;
		byte pos;
		byte modtype;
		byte iotype;
	} adScan[24];

	struct evTable
		{
		short mode;
		short pos;
		short port;   // index into phys_ev_table
	} events[8];

 struct phys_ev_table    // ordered for physical port addr ( inxed evTable )
   {
   long ini_count;       // initial count, normally 0 for our application
   long term_count;      // terminal count, updated by evstop
   } phys_table[17];
   
   int dio_chan0;        // channel 0 event ( bit set is event )
   int dio_chan1;        // channel 1 event ( bit set is event )


 struct rctime    // time structure
       {
       int hrs;
       int min;
       int sec;
       };

 struct date
       {
       char *weekday;
       int month;
       int day;
       int year;
       };



	short gerrors;		// global errors !!

	/*---------------------------- SET TABLES --------------------------------
	 |																																			 |
	 |  To initialize dios, scan & ev Tables.      													 |
	 |	Called by 'System Init'. At the very beginning.											 |
	 |		This will allow detection of unassigned channels.   							 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

	setTables()
		{
		short i;

		for (i = 0; i < 16; i++)
			dios[i].iotype = -1;		// indicates unused channel
		for (i = 0; i < 24; i++)
			adScan[i].mode = -1;		// indicates unused channel
		for (i = 0; i < 8; i++)
			events[i].mode = -1;		// indicates unused channel
   for (i=0; i<18; i++)      // reset Event physical port mapping registers
     {
     phys_table[i].ini_count = 0 ; // ini count, 0 for our application
     phys_table[i].term_count = 0 ; // terminal count, updated by evstop
     }
	}
			
	/*------------------------------ DTYPE ----------------------------------
	 |																																			 |
	 |  Dtype set up for Digital I/O																				 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

 int	dtype(chan, addr, brd, port, iotype, mode)
		int chan, addr, brd, port, iotype, mode;
		{

		if (chan > 16)
			return 150;		// illegal channel number
		if (addr)
			return 155;		// undefined IEEE-488 address
		if (brd)
			return 151;		// illegal board number
		if ( ( port < 0 ) || ( port > 5 ) )
			return 152;		// illegal port number
		if ( ( iotype < 0 ) || ( iotype > 1 ) )
			return 153;		// illegal type
		if (mode)
			return 154;		// illegal mode

		dios[chan].iotype = iotype;
		dios[chan].brd = brd;
		dios[chan].port = port;
		if (iotype)               // is it a output channel ???
     {                       //  YES.
			dios[chan].data = 0;		// clear outputs
     dio_config_val |= 1 << port;
     outp(DIO_CONFIG,dio_config_val);
   }
		return 0;
	}

	/*----------------------------- ATYPE ----------------------------------
	 |																																			|
	 |  Atype set up for analog input.																			|
	 |																																			|
	 -----------------------------------------------------------------------*/

	atype(chan, addr, brd, pos, modtype, iotype, mode)

		 int chan, addr, brd, pos, modtype, iotype, mode;
		 {

		 if (chan > 24)
			 return 80;		// illegal channel number 
		 if (addr)
		 	 return 81;		// illegal address
		 if (brd < 0 || brd > 4)
		 	 return 82;		// illegal board number
		 if (pos < 0 || pos > 23)
		 	 return 83;		// illegal physical channel number - main board only...
		 if (modtype < 0 || ! ( modtype == 2 || modtype == 6 || modtype == 35)	)
		 	 return 84;		// illegal modtype
		 if (iotype < 1 || iotype > 4)
		 	 return 85;		// illegal iotype
		 if (mode)
		 	 return 86;		// illegal mode

		 adScan[chan].mode = mode;
		 adScan[chan].brd = brd;
		 adScan[chan].pos = pos;
		 adScan[chan].modtype = modtype;
		 adScan[chan].iotype = iotype;
		 return 0;
	}

	/*--------------------------- SYSCONFIG --------------------------------
	 |																																			|
	 |  To configure the IEEE-488 port as a controller.											|
	 |																																			|
	 -----------------------------------------------------------------------*/

	sysconfig(addr, setup, devlist)

		byte addr, setup;
		char *devlist;
		{
		int initSetup = 0xC00;

		if (addr)
			return 410;		// illegal addres
		if (setup)
			return 412;		// illegal setup
		if (*devlist != '0' || *devlist != '1')
			return 411;		// illegal devlist
		  
			 							// it is ok, set it up...

		listen(&devlist);
		busxmt (initSetup,2);		// assert IFC & REN
		return 0;
	}

	/*------------------------------- LISTEN -------------------------------
	 |															  																			|
	 |  Configures the IEEE-488 to be a talker and address the device to  	|
	 |  listen.																															|
	 |																																			|
	 -----------------------------------------------------------------------*/

	listen(devlist)

		short devlist[];
	{

		if (devlist[0] < 0 || devlist[0] > 1)
			return 440;		// illegal address list
		if (devlist[1] != 1)
			return 441;		// illegal address
   gpib_mode(0,0,0x70,0x84,0xa5,0x22,0x0c,0x70,0x60,0xe0,0x3b,0x00);
		return 0;
	}

	/*------------------------------ BUSXMT ---------------------------------
	 |																																			 |
	 |  Sends command or data bytes to the IEEE-488 bus.										 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

	busxmt(intarr, count)

		int intarr[], count;
		{
		short i;

		if (count <= 0)
			return 500;		// illegal count
		for (i = 0; i < count; i++)
	 		{

			}
		return 0;
	}

/****************************************************/
/* wait for data out ready to broadcast to the buss */
/* major flaws, No timeout on data not ready        */
/****************************************************/

void gpib_wait_drdy_out()
	{
 		while( !(inp(GPIB_INTS1) & GPIB_BDO) ); // wait for ready d0 == 0 
	}

/****************************************************/
/* wait for data in ready from the buss             */
/* major flaws, No timeout on data not ready        */
/****************************************************/

void gpib_wait_drdy_in()
	{
 		while( !(inp(GPIB_INTS1) & GPIB_BDI) ); // wait for ready d0 == 0 
	}


/****************************************************/
/* send mode command to the gpib bus controller     */
/****************************************************/

gpib_mode(imsk1,imsk2,mode,auxa,auxb,cnt,auxe,pprg,adr0,adr1,eos,iepo)
int imsk1,imsk2,mode,auxa,auxb,cnt,auxe,pprg,adr0,adr1,eos,iepo;
{
     outp(GPIB_INTM1,imsk1); // interrupt masks
     outp(GPIB_INTM2,imsk2);
     outp(GPIB_ADRM,mode); // mode 
     outp(GPIB_AUXM,auxa); // aux A
     outp(GPIB_AUXM,auxb); // aux B
     outp(GPIB_AUXM,cnt);  // counter 
     outp(GPIB_AUXM,auxe); // aux E 
     outp(GPIB_AUXM,pprg); // Parallel poll register 
     outp(GPIB_ADR01,adr0); // address register 0
     outp(GPIB_ADR01,adr1); // address register 1
     outp(GPIB_EOS,eos);    // end of string
     outp(GPIB_AUXM,iepo);  // immediate execute power on
}

/********************************/
/* clear the GPIB bus interface */
/********************************/

gpib_clear()
{
   int wait;
   outp(GPIB_AUXM,GPIB_XSIFC);
   for( wait = 0; wait < 25; wait++); // for 100  uSec. You betcha. with C
   outp(GPIB_AUXM,GPIB_XRIFC);
}
     

	#define INPUT   0
	#define OUTPUT  1

	/*-------------------------- DOT ----------------------------------------
	 |																																			 |
	 |  Sends a digital value to a specific digital output channel on a      |
	 |	digital port.																					               |
	 |																																			 |
	 ------------------------------------------------------------------------*/

	dot(chan, startchan, endchan, value)

		int chan, startchan, endchan, value;
		{
		int i, thisdata, thismask = 0;

		if (chan > 16)
			return 170;		// illegal channel number
		if (dios[chan].iotype < 0)
			return 173;		// unassigned channel number
		if (dios[chan].iotype != OUTPUT)
			return 174;		// illegal output port
/*		if ( (startchan < 0 ) || ( startchan > 7 ) ||
			   ( endchan < 0 ) || ( endchan > 7 ) ||
				 (startchan > endchan) )
			return 171;		illegal bit number */

		for(i = startchan; i <= endchan; i++)
			thismask = ( thismask << 1 ) + 1;						// set request output mask
   thismask = thismask << startchan; // shift mask into proper position
   value = value << startchan;       // shift output bits into proper position
		thisdata = thismask & value | ( ( 0xff ^ thismask ) & dios[chan].data );     
   dios[chan].data = thisdata;	// update output data this channel
				// output the current bit image
		dio_out[(dios[chan].port)] = thisdata;
   outp(dios[chan].port,thisdata);   
		return 0;
	}

	/*-------------------------- DIN ----------------------------------------
	 |																																			 |
	 |  Returns the value of a specific digital input channel from a given   |
	 |	digital port.          																							 |
	 ------------------------------------------------------------------------*/

	 short din(chan, startchan, endchan)

	 	int chan, startchan, endchan;
		{
		byte i, indata, thismask = 0;
		
		if (chan > 16)
			{
			gerrors = 160;		// illegal channel number
			return -1;
		}
		if (dios[chan].iotype < 0)
			{
			gerrors = 162;		// unassigned channel number
			return -1;
		}
		if (dios[chan].iotype != INPUT)
			{
			gerrors = 163;		// illegal input port
			return -1;
		}
		if ((startchan < 0 || startchan > 7) ||
			  (endchan <0 || endchan > 7) ||
				(startchan > endchan))
			{
			gerrors = 161;		// illegal bit number
			return -1;
		}
		
		for(i = startchan; i <= endchan; i++)
			thismask = ( thismask << 1 ) + 1 ;						// set request output bits
     thismask = thismask << startchan; // shift to proper position
					// input the current bit image
   indata = ( inp(dios[chan].port) & thismask ) >> startchan;   
		dio_in[(dios[chan].port)] = inp(dios[chan].port) ;
			return indata ;
	}
/* Define structs used in conversion routines. */

	/*-------------------------- AIN ----------------------------------------
	 |																																			 |
	 |   Returns a IEEE real number correponding to the analog input being   |
	 |	 measured.																													 |
	 ------------------------------------------------------------------------*/

 float therm_modk[] = 
 {
   0.226584602, 
   24152.109, 
   67233.4248, 
   2210340.682, 
   -860963914.9,
   4.83506e+10, 
   -1.18452e+12, 
   1.38690e+13, 
   -6.33708e+13
 };


float ain(chan)
short chan;
{
float unscaled_analog;
int perr;
float scaled_analog;
float tc_normalize();

     sc_spend(analog_in_busy,&perr);    // wait for analog in to complete
   	select_5B(chan);                  	// get the channel ready
   	unscaled_analog = do_adc(ADC_DIN); 	// get analog input ( counts )
     sc_spost(analog_in_busy,&perr); // tell above, we are done. ( semaphore )
     if( chan > 2 )
       scaled_analog = tc_normalize(( unscaled_analog - 2048)* 2.816308e-5 -.003553, therm_modk);
     else
			scaled_analog = ( unscaled_analog / 204.8 ) - 10.0  ;
	return(scaled_analog);

}


float tc_normalize(ua, cf)
float ua,cf[];
{
 return( cf[0] + ua*(cf[1] + ua*(cf[2] + ua*(cf[3] + ua*(cf[4] + 
       ua*(cf[5] + ua*(cf[6] + ua*(cf[7] + cf[8]*ua))))))));
}


/* analog input support routines */

int select_5B(chan) /* sets analog mux to chan N, false = fail */
	int chan;
	{
   outp(PPI_5B_A,0xff);  // reset all the channels
   outp(PPI_5B_B,0xff);
   outp(PPI_5B_C,0xff);	
   outp(PPI_5B_A + ( chan >> 3 ), ( 1 << ( chan & 7 ) ) ^ 0xFF ); // select channel
	}

int do_adc(mux)
 int mux;
  {   /* need to OR in the lamps bits here */
   int iret;
   outp(PPI_ANLG_C,mux & 0x7 );  // select mux 0 - 7 ( mask all others )
   outp(PIT1_DATA_2,1);   // start conversion
   while( !( inp(PIC_M_STATUS) &	PIC_INT_ADC ) );	    
   iret = inpw(ADC_DATA) & 0xfff ;
   return( iret ); // test case
  }


/*-- Setting up the following function and parameter addressess to the 
     appropiate module types required */

struct volts_conversion_routines { 
float max_range;
float offset;
} conv_func[] = {
20.0, -10.0,
100.0, -50.0,
200.0, -100.0,
2.0, -1.0,
10.0, -5.0,
20.0, -10.0,
};


	/*-------------------------- IAIN ---------------------------------------
	 |																																			 |
	 |   Returns a int correponding to the analog input being measured.			 |																										 |
	 |	 a test routine     																								 |
	 ------------------------------------------------------------------------*/

	int iain(chan)

   int chan;
   {
   select_5B(chan);              // get the channel ready
   return(do_adc(ADC_DIN));     // direct input for our test
   }



	/*------------------------- EVSET ---------------------------------------
	 |																																			 |
	 |  Assigns a logical channel to a physical event counter channel.			 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

	evset(chan, addr, pos, mode)

		short chan, addr, pos, mode;
		{

		if (chan < 0 || chan > 8)
			return 240;		// illegal channel number
		if (addr)
			return 241;		// illegal address
		if (pos < 0 || pos > 17)
			return 242;		// illegal physical channel number
		if (mode)
			return 243;		// illegal mode
		events[chan].mode = mode;
		events[chan].pos = pos;
   phys_table[pos].ini_count = 0 ; // ini count, 0 for our application
   phys_table[pos].term_count = 0 ; // terminal count, updated by evstop
		if (pos <= 7)
			events[chan].port = 0;
		else if (pos < 15)
			events[chan].port = 2;
		else
			events[chan].port = 1;
		return 0;
	}

	/*------------------------- EVLOAD --------------------------------------
	 |																																			 |
	 |  Stores an initial value into one of the event counter registers.     |
	 |																																			 |
	 ------------------------------------------------------------------------*/

	evload(chan, count)

		short chan;
		long	count;
		{

		if (chan < 0 || chan > 8)
			return 250;		// illegal channel number
		if (events[chan].mode < 0)
			return 251;		// unassigned channel number
		if (events[chan].pos < 15	&& count > 65535)
			return 252;		// illegal count value

   phys_table[events[chan].pos].ini_count = count ;
   phys_table[events[chan].pos].term_count = 0 ; 

		return 0;
	}

	/*------------------------- EVSTART -------------------------------------
	 |																																			 |
	 |  Starts a specified event counter.                   								 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

 evstart(chan)

		short chan;
		{
   int port;

		if (chan < 0 || chan > 8)
			return 260;		// illegal channel number
		if (events[chan].mode < 0)
			return 261;		// unassigned channel number

   if( events[chan].pos > 15 ) // high speed events
     {
     port = PIT1_DATA_0 + events[chan].pos - 16;
     outp(port,phys_table[events[chan].pos].ini_count & 0xff); 
     outp(port,(phys_table[events[chan].pos].ini_count >> 8 ) & 0xff);
     }
   else    // low speed events
   {
   // nothing for our test
   }
		return 0;
	}

	/*------------------------- EVSTOP  -------------------------------------
	 |																																			 |
	 |  Stops a specified event counter.                										 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

 evstop(chan)

		short chan;
		{

		if (chan < 0 || chan > 8)
			return 280;		// illegal channel number
		if (events[chan].mode < 0)
			return 281;		// unassigned channel number

   if( events[chan].pos > 15 ) // high speed events
     {
     // what to do here ( we don't use this function so fix when needed )
     }
   else    // low speed events
     {
     // nothing for our test
     }
		return 0;
	}

	/*------------------------- EVREAD --------------------------------------
	 |																																			 |
	 |  Reports the number of events that occurred on a channel since the    |
	 |	last EVSTART was executed.																					 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

	unsigned long evread(chan)

		short chan;
		{
		unsigned long eventCount;
   int port;
		if (chan < 0 || chan > 8)
			{
			gerrors = 270;		// illegal channel number
			return;
		}
		else if (events[chan].mode < 0)
			{
			gerrors = 271;		// unassigned channel number
			return;
		}
		else
			{
     if( events[chan].pos > 15 ) // high speed events
       {
       port = PIT1_DATA_0 + events[chan].pos - 16;
       eventCount = ( ( inp(port) | (inp(port) << 8) ) 
       | (phys_table[events[chan].pos].term_count & 0xFFFF0000L ) )
				^ 0xFFFFFFFFL;
     }
     else    // low speed events
       {
       eventCount = phys_table[events[chan].pos].term_count ;
     }
			return eventCount;
		}
	}



/*****************/
/* time and date */
/*****************/

/**************************/
/* clock helper functions */
/**************************/

/**********************/
/* turn the clock off */
/**********************/

stop_clock()   /* stops the clock for programming */
{
 do    /* as per the OKI manual for this bugger */
   {
   outp(tod_ctrl_d,inp(tod_ctrl_d) & ( 0xf ^ tod_d_hold)); /* clear hold bit */
   outp(tod_ctrl_d,inp(tod_ctrl_d) & tod_d_hold); /* set the 1 sec hold bit */
   }
 while( !(inp(tod_ctrl_d) & tod_d_busy ));  /* wait until clock stops */
}

/***************************************/
/* turn the clock on, assuming its off */
/***************************************/

start_clock()
{
 outp(tod_ctrl_d,inp(tod_ctrl_d) & ( 0xf ^ tod_d_hold)); /* Bang */
}

/************************************/
/* reset the clock to initial state */
/************************************/

reset_clock()
{
 stop_clock();
 outp(tod_ctrl_f,tod_f_24_12 | tod_f_reset);   /* set clock for 24 Hr mode */
 outp(tod_ctrl_f,0x00);                        /* start the clock */
 start_clock();
}


/**************************************************************************

FUNCTION:	stime(ps)

INPUTS: 	Pointer to structure of type :rctime - see struct.h

OUTPUTS:	none

SIDE_EFFECTS: Sets the system clocks time of day.

DESCRIPTION: Sets system Time of day clock

************************************************************************/


void stime(ps)
struct rctime *ps;
{
 stop_clock();
 /* set the clock */
 outp(tod_1_sec,ps->sec % 10);  /* set seconds, ones place */    
 outp(tod_10_sec,ps->sec / 10); /* set seconds, tens place */      
 outp(tod_1_min,ps->min % 10);  /* set minutes, ones place */  
 outp(tod_10_min,ps->min / 10); /* set minutes, tens place */    
 outp(tod_1_hr,ps->hrs % 10);   /* set hours, ones place */    
 outp(tod_10_hr,ps->hrs / 10);  /* set hours, tens place */ 
 /* at this point, the clock registers are loaded, turn clock back on */
 start_clock();
}



/**************************************************************************

FUNCTION:	gtime(ps)

INPUTS: 	Pointer to structure of type :rctime - see struct.h

OUTPUTS:	sets time of day structure

SIDE_EFFECTS: We can't fiddle around in here more than 1 second or the
								clock will slip.

DESCRIPTION: Read the hardware clock

************************************************************************/


void gtime(ps)
struct rctime *ps;
{
 stop_clock();   /* remember, not more then a second is OK */
 /* read the clock */
 ps->sec = inp(tod_1_sec) & 0xf;             /* get seconds, ones place */    
 ps->sec += ( inp(tod_10_sec) & 0xf ) * 10;  /* get seconds, tens place */      
 ps->min = inp(tod_1_min) & 0xf;             /* get minutes, ones place */  
 ps->min += ( inp(tod_10_min) & 0xf ) * 10;  /* get minutes, tens place */    
 ps->hrs = inp(tod_1_hr) & 0xf;              /* get hours, ones place */    
 ps->hrs += ( inp(tod_10_hr) & 0x3 ) * 10;   /* get hours, tens place */ 
 start_clock();
}



/**************************************************************************

FUNCTION:	sdate()

INPUTS: 	none

OUTPUTS:	none

SIDE_EFFECTS:

DESCRIPTION:

************************************************************************/


void sdate(ps)
struct date *ps;
{
 stop_clock();
 /* set the clocks calendar */
 outp(tod_1_day, ps->day % 10);    /* set day, ones place */    
 outp(tod_10_day, ps->day / 10);   /* set day, tens place */      
 outp(tod_1_mtn, ps->month % 10);   /* set month, ones place */  
 outp(tod_10_mtn, ps->month / 10); /* set month, tens place */    
 outp(tod_1_yr, ps->year % 10);    /* set year, ones place */    
 outp(tod_10_yr, ps->year / 10);   /* set year, tens place */ 
 /* at this point, the clock registers are loaded, turn clock back on */
 start_clock();
}



/**************************************************************************

FUNCTION:	gdate(ps)

INPUTS: 	none

OUTPUTS:	pointer to structure type "date"

SIDE_EFFECTS: Stops the clock for < 1 Sec max, Does not affect timekeeping

DESCRIPTION: Get the Date - mm/dd/yy from the hardware realtime clock

************************************************************************/


void gdate(ps)
struct date *ps;
{
 stop_clock();   /* remember, not more then a second is OK */
 /* read the clocks calendar */
 ps->day = inp(tod_1_day) & 0xf;               /* get day, ones place */    
 ps->day += ( inp(tod_10_day) & 0xf ) * 10;    /* get day, tens place */      
 ps->month = inp(tod_1_mtn) & 0xf;             /* get month, ones place */  
 ps->month += ( inp(tod_10_mtn) & 0xf ) * 10;  /* get month, tens place */    
 ps->year = inp(tod_1_yr) & 0xf;               /* get year, ones place */    
 ps->year += ( inp(tod_10_yr) & 0xf ) * 10;    /* get year, tens place */ 
 start_clock();
}


/********************************/
/* serial output for both ports */
/********************************/

/**************************************************************************

FUNCTION:	putc_a()

INPUTS: 	char

OUTPUTS:	none

SIDE_EFFECTS: 

DESCRIPTION:  Writes byte to port A ( channel 1 ) of 88681


************************************************************************/

putc_a(c) // output for port "A" == PORT "1"
int c;
{
   while( !(inp(duart_sr_a) & duart_tx_rdy) ); /* wait for done signal */  
   outp(duart_tx_a,c);
}

/**************************************************************************

FUNCTION:	putc_b()

INPUTS: 	char

OUTPUTS:	none

SIDE_EFFECTS: 

DESCRIPTION:  writes byte to port b ( channel 0 ) of 88681

************************************************************************/
extern int port_b_stopped;

putc_b(c)  // output for port "B" == PORT "0"
int c;
{
 while( !(inp(duart_sr_b) & duart_tx_rdy & port_b_stopped)); /* wait till done */  
 outp(duart_tx_b,c);
}

loc() // read # of elements in the queue */
{
return 0;
}

/**************************************************************************

FUNCTION:	putc()

INPUTS: 	char

OUTPUTS:	none

SIDE_EFFECTS: 

DESCRIPTION:  Writes byte to port 1 ( channel 1 ) of 8255 SIO chip


************************************************************************/

putc(c) // output for port "A" == PORT "1"
int c;
{

   while( !(inp( SIO_CTL ) & SIO_TX_RDY ) ); /* wait for done signal */  
   outp( SIO_DATA ,c);
}


