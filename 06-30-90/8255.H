/* ---------------------------------------------------------------------- */
/*                                                                        */
/*  8255.inc  --  8255 PPI -  Parallel I/O chip - 5B / Analog enables.    */
/*  Copyright 1990, Industrial Control Resources                          */
/*  file name:	 8255.inc                                                  */
/*                                                                        */
/*  8255 - Programmable parallel interface ( PPI )                        */
/*                                                                        */
/*  Board: 		UMAC 6000                                              */
/*                                                                        */
/*  date:		Jan 26, 1990             Jim Davis                         */
/*                                                                        */
/* ---------------------------------------------------------------------- */
										 
#define PPI_ANLG_A	        0x020       /* WR RD A5 A4 A3 A2 A1 A0  */
#define PPI_ANLG_B	        0x021       /* Dip switch input */
#define PPI_DIPSW	        0x021       /* Dip switch input alias */
#define PPI_ANLG_C	        0x022       /* ld1 ld2 ld3 ld4 dtr mux=(a2-a0) */
#define PPI_ANLG_CTRL	    0x023       /* Analog select control port */

#define PPI_5B_A	        0x010       /* output for CH 0 - 7 */
#define PPI_5B_B	        0x011       /* output for CH 8 - 15 */
#define PPI_5B_C	        0x012       /* output for CH 16 - 23 */
#define PPI_5B_CTRL  	    0x013       /* 5B select control port */

#define PPI_ANLG_CTRL_NUM  0x080       /* Set ports for OUTPUT, Mode 0 */
#define PPI_5B_CTRL_NUM    0x080       /* Set ports for OUTPUT, Mode 0 */

#define DIO_PORT0          0           /* Digital I/O ports */
#define DIO_PORT1          1
#define DIO_PORT2          2
#define DIO_PORT3          3
#define DIO_PORT4          4
#define DIO_PORT5          5
#define DIO_CONFIG         6

 

