/* ---------------------------------------------------------------------- /*
/*                                                                        /*
/*  8251.h  --  8251 Serial I/O Chip equates                              /*
/*  Copyright 1990, Industrial Control Resources                          /*
/*  file name:	 8251.inc                                                  /*
/*                                                                        /*
/*  8251A - Serial communications controller                              /*
/*                                                                        /*
/*  Board: 		UMAC 6000                                              /*
/*                                                                        /*
/*  date:		Jan 26, 1990             Jim Davis                         /*
/*                                                                        /*
/*                                                                        /*
/* 	Baud rate generation is derived from the counter/timer             /*
/*                                                                        /*
/* ---------------------------------------------------------------------- */

#define SIO_DATA       0x070   /* Data Port	( C port, a/b are 88681 ) */
#define SIO_CTL        0x071   /* Control Port for SIO */

#define SIO_RX_INT_NUM	0x041   /* int number for receive usart */
#define SIO_TX_INT_NUM	0x04E   /* int number for txmit usart */

/*	Register bit field and default equates */

/*	mode register definitions */

#define SIO_BRF_SYNC	    0x00 	 /* syncronous */
#define SIO_BRF_1X	        0x01 	 /* 1x baud rate division */
#define SIO_BRF_16X	    0x02 	 /* 16x baud rate division */
#define SIO_BRF_64X 	    0x03 	 /* 64x baud rate division */

#define SIO_BPC_5	        0x00 	 /* 5 bits/char */
#define SIO_BPC_6	        0x04 	 /* 6 bits/char */
#define SIO_BPC_7	        0x08 	 /* 7 bits/char */
#define SIO_BPC_8	        0x0C 	 /* 8 bits/char */

#define SIO_PARITY_ENA	    0x10 	 /* parity enable */
#define SIO_PARITY_DIS	    0x00 	 /* parity disable */

#define SIO_PARITY_EVEN    0x20 	 /* parity even if enabled */
#define SIO_PARITY_ODD	    0x00 	 /* parity odd if enabled */

#define SIO_SBITS_1	    0x40 	 /* 1 stop bit */
#define SIO_SBITS_15	    0x80 	 /* 1 1/2 stop bits */
#define SIO_SBITS_2	    0xC0 	 /* 2 stop bits */

/* Command bit definitions */

#define SIO_TX_ENA	        0x01	 /* SIO Tx Enable */
#define SIO_DTR_ENA	    0x02	 /* SIO DTR OUTPUT enable */
#define SIO_RX_ENA	        0x04	 /* SIO	Rx Enable */
#define SIO_SEND_BREAK	    0x08	 /* Send break command */
#define SIO_ERR_RESET	    0x10	 /* Reset error */
#define SIO_RTS		    0x20	 /* Set RTS to HIGH */
#define SIO_RESET	        0x40	 /* Internal reset of SIO chip */
#define SIO_HUNT_MODE	    0x80	 /* Enter hunt mode, for SYNC  */

/* Status bit information */

#define SIO_TX_RDY	        0x01	  /* SIO Tx ready */
#define SIO_RX_RDY	        0x02	  /* SIO Rx ready */
#define SIO_TX_EMPTY	    0x04	  /* SIO Tx buffer empty */
#define SIO_PARITY_ERR	    0x08	  /* Parity error detected */
#define SIO_OVERRUN_ERR	0x10	  /* Input buffer overrun err  */
#define SIO_FRAME_ERR	    0x20	  /* Framing error, bit jitter */
#define SIO_BREAK_DETECT   0x40	  /* Break detected on receive */
#define SIO_DSR		    0x80	  /* Data set ready input */

