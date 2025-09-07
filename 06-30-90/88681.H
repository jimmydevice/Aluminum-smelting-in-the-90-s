
/* 88681.h  --  88681 Serial I/O Chip equates 
 Copyright 1989, Industrial Control Resources 

---------------------------------------------------------------------- 
 file name:	 88681.inc 

 88681A - Dual UART with parallel I/O and 16 Bit timer  

 Board: 		UMAC 6000 

 date:		Apr 18, 1990             Jim Davis 


 Description: 
	The 88681 is a dual UART with internal baud rate generators 
	16 bit Timer / Counter and a 8 bit parallel input output port. 
	The chip is better known in the 68K world as a 68681. 

	The system uses the parallel output for unknown functions 
	and will have to be fingered by examination of the schematics. 
	The system has buffered all the necessary handshake lines 
	and the initialization routines will handle this. 

	Access this part using the equates ONLY. The part has 
	Registers that will cause the component to hang or go 
	go into undefined states, See the data sheet from EXAR 
	for more information.  

	All register symbolic references follow the Mfg 
   naming convention preceeded with DUART_ .                       */

/* 			WRITE  */

#define duart_base     0x280       /* Base of duart */
#define duart_mr1_a  	0x280	/* Mode register for channel A of DUART */
#define duart_csr_a  	0x281	/* Clock select register for A */
#define duart_cr_a   	0x282	/* Command register for A */
#define duart_tx_a  	0x283	/* Transmit register for A */
#define duart_acr    	0x284	/* Aux control register for A */
#define duart_imr    	0x285	/* Interrupt Mask register */
#define duart_ctur   	0x286	/* Counter/Timer register Upper byte */
#define duart_ctlr   	0x287	/* Counter/Timer register Lower byte */
#define duart_mr1_b  	0x288	/* Mode register for channel B of DUART */
#define duart_csr_b  	0x289	/* Clock select register for B */
#define duart_cr_b   	0x28A	/* Command register for B */
#define duart_tx_b  	0x28B	/* Transmit register for B */
#define duart_ivr    	0x28C	/* Interrupt vector register */
#define duart_opcr   	0x28D	/* Output Configuration register */
#define duart_opbs   	0x28E	/* Bit set command for output register */
#define duart_opbr   	0x28F	/* Bit Reset command for output register */

/*			read */

#define duart_sr_a     0x281	 /* Status Register for A */
#define duart_rx_a    	0x283	 /* Receive register for A */
#define duart_ipcr     0x284	 /* Input port change register */
#define duart_isr      0x285	 /* Interrupt Status register */
#define duart_mr_b     0x288	 /* Mode register for channel B of DUART */
#define duart_csr_b    0x289	 /* Clock select register for B */
#define duart_sr_b     0x289	 /* Status Register for B */
#define duart_rx_b    	0x28B	 /* Receive register for B */
#define duart_input    0x28D	 /* Input port ( Unlatched ) */
#define duart_startctc 0x28E	 /* Start counter command */
#define duart_stopctc  0x28F	 /* Stop counter command */

#define duart_tx_rdy 	 0x04    /* status send by sio on transmit int */

#define duartA_qid         8    /* queue ID number for duart A */
#define duartB_qid         9    /* queue ID number for duart B */


