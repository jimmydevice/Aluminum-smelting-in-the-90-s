/* ---------------------------------------------------------------------- /*
/*   8254.inc  --  8254 Programmable Interval Timer chips equates         /*
/* 	Includes Watchdog, TEST and Frequency control registers            /*
/*  			Copyright 1989, Industrial Control Resources               /*
/*  file name:	 8254.inc                                                  /*
/*                                                                        /*
/*  8254 - Programmable interval counter / timer                          /*
/*                                                                        /*
/*  Board: 		UMAC 6000                                              /*
/*                                                                        /*
/*  date:		Jan 26, 1990                                               /*
/*                                                                        /*
/* ---------------------------------------------------------------------- /*

/* 	Chip U47, Used as freq counter */

#define PIT0_DATA_0        0x040 	/* PIT counter 0  */
#define PIT0_DATA_1    	0x041 	/* counter 1 */
#define PIT0_DATA_2    	0x042 	/* counter 2 */
#define PIT0_CTRL      	0x043 	/* PIT command/control port number */

#define FREQ_INT_NUM 	    0x04C   /* int number for timer  */
#define TBASE_CT_OV_NUM    0x04D   /* int number for timer  */

#define FREQ_MUX_SEL	    0x008	/* Frequency Multiplexer address select */
#define FREQ_CLEAR	        0x00A	/* Frequency clear */
#define TEST_SYNC	        0x009	/* Test SYNC */
#define TEST_ERROR1	    0x00B	/* Test ERROR */
#define TEST_ERROR2	    0x00A	/* Test ERROR */
#define WATCHDOG_RESET	    0x009	/* Watchdog reset */
#define FREQ_START	        0x008	/* Frequency counter start */


/* Chip	U48, Used as Event counters */

#define PIT1_DATA_0    	0x050 	/* event #1  */
#define PIT1_DATA_1    	0x051 	/* event #2  */
#define PIT1_DATA_2    	0x052 	/* pacer clock  */
#define PIT1_CTRL      	0x053 	/* PIT command/control port number */
#define EVENT_0_INT_NUM	0x049	/* Event interrupt  */
#define EVENT_1_INT_NUM	0x04B	/* Event interrupt  */


/* Chip U49, Used as UART timeout, 10 Ms tick timer, baud gen 8251 UART */

#define PIT2_DATA_0 	   0x060 	/* PIT counter 0  */
#define PIT2_DATA_1 	   0x061 	/* counter 1 */
#define PIT2_DATA_2 	   0x062 	/* counter 2 */
#define PIT2_CTRL   	   0x063 	/* PIT command/control port number */
#define PIT2_TBRK_INT_NUM 0x04F	/* Uart timeout or break detect type 3F */
#define PIT2_CLK_INT_NUM  0x042	/* 10 Ms Clock, type 32, slave */

/* Configuration registers and control word formats */
/* OR the fields together when programming the parts */

/* Select counter fields are bits 6-7 of the CWF register */

#define PIT_SC0_NUM	   0x00     /* Counter select 0 */
#define PIT_SC1_NUM	   0x40 	/* Counter select 1 */
#define PIT_SC2_NUM	   0x80 	/* Counter select 2 */
#define PIT_RDBK_NUM	   0xC0 	/* Readback command */

/* Read/ Write registers select	fields are bits 4-5 of CFW register */

#define PIT_CLC_NUM	   0x0  	/* Counter Latch command  */
#define PIT_RWLSB_NUM	   0x10 	/* Read/write least sig byte */
#define PIT_RWMSB_NUM	   0x20	    /* Read/write most sig byte */
#define PIT_RWLMSB_NUM	   0x03	    /* Read/write LSB then MSB */

/* Mode field select bits */

#define PIT_MODE0_NUM	   0x00     /* Mode 0  */
#define PIT_MODE1_NUM	   0x02     /* Mode 1  */
#define PIT_MODE2_NUM	   0x04 	/* Mode 2  */
#define PIT_MODE3_NUM	   0x06 	/* Mode 3  */
#define PIT_MODE4_NUM	   0x08 	/* Mode 4  */
#define PIT_MODE5_NUM	   0x0A 	/* Mode 5  */

/* BCD select field */

#define PIT_BINMODE_NUM   0x00     /* Count in binary mode */
#define PIT_BCDMODE_NUM   0x01 	/* Count in BCD 4 digits */

