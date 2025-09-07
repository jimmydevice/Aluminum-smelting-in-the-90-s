/* ----------------------------------------------------------------------- /*
/*   80188.inc  --  80188 Processor control registers                      /*
/*  Copyright 1989, Industrial Control Resources                           /*
/*                                                                         /*
/*  file name:	 88188.inc                                                  /*
/*                                                                         /*
/*  80188 - High integration CPU with DMA, Interrupt ctrller and timers    /*
/*                                                                         /*
/*  Board: 		UMAC 6000                                               /*
/*                                                                         /*
/*  Date:		Jan 26, 1990             Jim Davis                          /*
/*                                                                         /*
/*                                                                         /*
/*  Addresses for internal registers start at FF00  in the I/O space       /*
/*  and run to FFFF for this version of vrtx for the uMAC 6000             /*
/*                                                                         /*
/*  System configuration registers                                         /*
/*                                                                         /*
/*  Memory management registers for chip select and wait state generation  /*
/*                                                                         /*
/* ----------------------------------------------------------------------- /*

/* memory management registers. Really, is chip select programming for */
/* the integrated chip selects */

#define RELOC_REG 	    0xFFFE 	/* Relocation register      */
#define LMCS	  	    0xFFA2 	/* Lower memory chip select */
#define MPCS	  	    0xFFA8 	/* Size of mid block CS     */
#define UMCS	  	    0xFFA0 	/* Upper memory chip select */
#define MMCS	  	    0xFFA6 	/* Mid memory chip select   */
#define PACS		    0xFFA4 	/* Peripheral chip select   */

#define RELOC_REG_NUM	0x20FF	/* Internal I/O = FF00H, No ET, I/O, /RMX   */
#define LMCS_NUM	    0x3FFC	/* LMCS 256K Ram at 0000h,0 WAIT            */
#define MPCS_NUM	    0xA0BD	/* MPCS 256K,I/O,7PCS,1 WAIT NoRDY          */
#define UMCS_NUM	    0xF03D	/* UMCS SYS ROM BASE F0000, 1 Wait NoRDY    */
#define MMCS_NUM	    0x81FD	/* MMCS USR ROM BASE 80000, 1 Wait NoRDY    */
#define PACS_NUM	    0x003F	/* PACS I/O BASE 00000, 3 Wait NoRDY        */


;
; Timer control registers
;

#define TCTRL_0		0xFF56	/* Timer 0 control registers */
#define TMAX_CNT_B_0	0xFF54	/* Timer  Maximum count B */
#define TMAX_CNT_A_0	0xFF52	/* Timer  Maximum count A */
#define TCOUNT_0	    0xFF50	/* Timer count */

#define TCTRL_1		0xFF5E	/* Timer 1 control registers */
#define TMAX_CNT_B_1	0xFF5C	/* Timer  Maximum count B */
#define TMAX_CNT_A_1	0xFF5A	/* Timer  Maximum count A */
#define TCOUNT_1	    0xFF58	/* Timer count */

#define TCTRL_2		0xFF66	/* Timer 2 control registers */
#define TMAX_CNT_A_2	0xFF62	/* Timer  Maximum count A */
#define TCOUNT_2	    0xFF60	/* Timer count */


;
; DMA Register address equates
;

#define DMA_SRC_0	    0xFFC0	/* DMA Source pointer  */
#define DMA_SRC_MSB_0	0xFFC2	/* DMA Source pointer ( 3 MSBs) */
#define DMA_DEST_0	    0xFFC4	/* DMA Destination pointer */
#define DMA_DEST_MSB_0	0xFFC6	/* DMA Destination pointer ( 3 MSBs ) */
#define DMA_TCOUNT_0	0xFFC8	/* DMA Transfer count */
#define DMA_CTRL_0	    0xFFCA	/* DMA control register */

#define DMA_SRC_1	    0xFFD0	/* DMA Source pointer  */
#define DMA_SRC_MSB_1	0xFFD2	/* DMA Source pointer ( 3 MSBs) */
#define DMA_DEST_1	    0xFFD4	/* DMA Destination pointer */
#define DMA_DEST_MSB_1	0xFFD6	/* DMA Destination pointer ( 3 MSBs ) */
#define DMA_TCOUNT_1	0xFFD8	/* DMA Transfer count */
#define DMA_CTRL_1	    0xFFDA	/* DMA control register */


;                        
; Programmable interrupt controller registers ( Cascade mode )
;

#define INT0_INT_CTRL	0xFF38	/* INT0 control register */
#define INT1_INT_CTRL	0xFF3A	/* INT1 control register */
#define INT2_INT_CTRL	0xFF3C	/* INT2 control register */
#define INT3_INT_CTRL	0xFF3E	/* INT3 control register */

#define INT0_CTRL_NUM	0x0020	/* INT0 Cascade, priority 0 */
#define INT1_CTRL_NUM	0x0008	/* INT1 priority 0 */
#define INT3_CTRL_NUM	0x0008	/* INT3 priority 0 */
		    	      
#define DMA0_INT_CTRL 	0xFF34	/* DMA 0 control register */
#define DMA1_INT_CTRL	0xFF36	/* DMA 1 control register */

#define DMA0_INT_NUM	0x000F	/* DMA 0 control register */
#define DMA1_INT_NUM	0x000F	/* DMA 1 control register */

#define TIMER_INT_CTRL	0xFF32	/* Timer control register */
#define TIMER_INT_NUM	0x000F	/* Timer control register value */

#define INT_VECT_REG	0xFF20	/* Interrupt vector register */
#define INT_EOI_REG	0xFF22	/* EOI ( end of interrupt ) register */
#define INT_POLL_REG	0xFF24	/* Interrupt poll register */
#define INT_POLL_SR	0xFF26	/* Interrupt poll status register */
#define INT_MASK_REG	0xFF28	/* Interrupt mask register */
#define INT_PMSK_REG	0xFF2A	/* interrupt priority mask register */
#define INT_SERV_REG	0xFF2C	/* Interrupt in service register */
#define INT_REQ_REG	0xFF2E	/* Interrupt request register */
#define INT_STAT_REG	0xFF30	/* Interrupt status register */

#define INT_VECT_NUM	0x0000	/* Interrupt vector register @ 0H */
#define INT_MASK_NUM	0x0000	/* Interrupt mask register, duart off ( test ) */
#define INT_PMSK_NUM	0x0007	/* interrupt priority mask register */
#define INT_SERV_NUM	0x0000	/* Interrupt in service register */

#define INT_EOI_TMR	0x08	/* EOI, specific, timer  */
#define INT_EOI_DMA0	0x0A	/* EOI, specific, dma 0 */
#define INT_EOI_DMA1	0x0B	/* EOI, specific, dma 1 */
#define INT_EOI_INT0	0x0C	/* EOI, specific, int 0 */
#define INT_EOI_INT1	0x0D	/* EOI, specific, int 1 */
#define INT_EOI_INT3	0x0F	/* EOI, specific, int 3 */

