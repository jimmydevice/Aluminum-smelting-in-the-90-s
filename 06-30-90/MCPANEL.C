	/*------------------------------------------------------------------ MCBB.C
	 |																																				|
	 |  Communication routines for flat panel display.                        |
	 |																																		  	|
	 -------------------------------------------------------------------------*/

#include "umac.h"
#include "bitsmc.h"
#include "mcvars.h"
#include "mcvext.h"
#include <ctype.h>			
#include <pacmth.h>		/* PACLIB math header */

#define STX	'\x02'
#define ETX	'\x03'
#define ENQ	'\x05'
#define ACK	'\x06'
#define ACM	'\x86'	/* -ACK */
#define DLE	'\x10'
#define DC1	'\x11'
#define DC2	'\x12'
#define DC4	'\x14'
#define NAK	'\x15'
#define NIL	'\0'

puti(i)  // send word to flat panel display
int i;
{
 putc( ( i>>8 )  & 0xff);
 putc(i & 0xFF );
}

putl(i)  // send word to flat panel display
long i;
{
 putc( (i>>24) & 0xFF );
 putc( (i>>16) & 0xFF );
 putc( (i>>8) & 0xFF );
 putc( i & 0xFF );
}

	/*----------------------------------- PCTOPANEL -----------------------
	 |	reads input from queue 10, formats message and replys immediately |
	 ----------------------------------------------------------------------*/

void pctopanel()
{
int perr;
unsigned char code;
long sc_gtime();

   fpini();	// initialize FP stack pointer

	  while(1) // forever loop
		  {
     code = sc_qpend(10,0L,&perr);   // get cmd from flat panel display
		  switch(code)
			  {

       /* codes 200 to 255 are for requests/commands , 0 to 199 are data */

 			case 200:	   /* break tap end */
				 e.teorde = DEDUMP + DEBRK;	
				 setfeed(1);
				 break;

 			case 201:	   /* break duct end */
					e.teorde = TEDUMP + TEBRK;	
					setfeed(1);
					break;

 			case 202:	   /* Dump tap end */
					e.teorde = DEDUMP + DEBRK;	
					setfeed(2);
					break;
					
 			case 203:	   /*  Dump duct end */
					e.teorde = TEDUMP + TEBRK;	
					setfeed(2);
					break;

 			case 204:  /* anode movement up */
					d.jackouts = RAISE + PERMISSIVE;
					d.jacktimer = sc_qpend(10,0L,&perr); 
					e.movement = 1;
					avctimer();
					nominal(2);
					break;

 			case 205:  /* anode movement up */
					d.jackouts = LOWER + PERMISSIVE;
					d.jacktimer = sc_qpend(10,0L,&perr); 
					e.movement = -1;
					avctimer();
					nominal(2);
					break;

			case 206:
				time.hrs = d.hours = sc_qpend(10,0L,&perr); 
				time.min = d.minutes = sc_qpend(10,0L,&perr); 
				time.sec = d.seconds = sc_qpend(10,0L,&perr); 
				stime(&time);
				break;

  		case 207:	   /* FP wants some searching !!   */
				if(TESTBIT(p.scflags,ENSEARCH))
         putc(NAK);
				else
					{
					SETBIT(e.feedflags,SEARCHREQ);
					d.timesearch = 1;
         putc(ACK);
				  }
				break;

			case 0:	       /* periodic status report, extra for display   */
			putl(d.paneleds);
     break;
     case 1:
			putl(e.pcflags);
     break;
     case 2:
			putl(p.scflags);
     break;
     case 3:
			putl(e.voltflags);
     break;
     case 4:
			putl(e.feedflags);
     break;
     case 5:
     putc(0);
			putc( (char) time.hrs);   // time of day
			putc( (char) time.min);
			putc( (char) time.sec);
     break;
     case 6:
     putl(0L);               // dummy for now
     break;
     case 7:
     putl(sc_gtime());       // vrtx tick counts
     break;
     case 8:
			putl( (long) (p.nomce * 1000.0) );
     break;
     case 9:
			putl( (long) ( (e.aetimer + 3) / 6));
     break;
     case 10:
			putl( (long) d.timesincelastsearch);
     break;
     case 12:
			putl( (long) ( e.searchtimer ));
     break;
     case  13:
			putl( (long) (e.feedtime - e.feedtimer));
     break;
     case  14:
			putl( (long) e.fpct24h);
     break;
     case  15:
			putl( (long) e.fpct1h);
     break;
     case  16:
			putl( (long) e.fpct);
     break;
     case  17:
	    putl( (long) e.acdcdelay);
     break;
     case  18:
			putl( (long)( (p.baseacdtarget+d.acdoffset) * 1000));
     break;
     case  19:
			putl( (long) (d.acd1min*1000.0));
     break;
     case  20:
			putl( (long) (e.acd * 1000));
     break;
     case  21:
			putl( (long) (e.baselevelres * 1000));
     break;
     case  22:
			putl( (long) (e.restarget * 1000.0));
     break;
     case  23:
			putl( (long) e.timelastraise);
     break;
     case  24:
			putl( (long) e.whenlastraise);
     break;
     case  25:
			putl( (long) e.timelastlower);
     break;
     case  26:
			putl( (long) e.whenlastlower);
     break;
     case  27:
			putl( (long) (e.hifrnoise * 100000.0));
     break;
     case  28:
			putl( (long) (e.lofrnoise * 100000.0));
     break;
     case  29:
			putl( (long) (e.smoothslope * 100000.0));
     break;
     case  30:
			putl( (long) ( d.slope1min * 100000.0));
     break;
     case  31:
			putl( (long) (e.smoothres * 1000.0));
     break;
     case  32:
	    putl( (long) (e.resistance * 1000.0));
     break;
     case  33:
	    putl( (long) (d.cfeed  * 10000.0));
     break;
     case  34:
			putl( (long) (d.kwh24h * 10000.0));
     break;
     case  35:
			putl( (long) (d.amps1min*1000.0));
     break;
     case  36:
	    putl( (long) (e.megamp * 1000.0));
     break;
     case  37:
			putl( (long) (d.volts1min*1000.0));
     break;
     case  38:
			putl( (long) (e.volts*1000.0));
			break;

			default:
			break;
 		}
		}
	}


