;  80188.inc  --  80188 Processor control registers
; Copyright 1989, Industrial Control Resources
;
;----------------------------------------------------------------------
; file name:	 88188.inc
;
; 80188 - High integration CPU with DMA, Interrupt controller and timers
;
; Board: 		UMAC 6000
;
; Date:		Jan 26, 1990             Jim Davis
;
;
; Addresses for internal registers start at FF00  in the I/O space
; and run to FFFF for this version of vrtx for the uMAC 6000
;
; System configuration registers 
;
; Memory management registers for chip select and wait state generation
;

RELOC_REG 	EQU 0FFFEH 	; Relocation register
LMCS	  	EQU 0FFA2H 	; Lower memory chip select		
MPCS	  	EQU 0FFA8H 	; Size of mid block CS
UMCS	  	EQU 0FFA0H 	; Upper memory chip select
MMCS	  	EQU 0FFA6H 	; Mid memory chip select
PACS		EQU 0FFA4H 	; Peripheral chip select

RELOC_REG_NUM	EQU 020FFH	; Internal I/O = FF00H, No ET, I/O, /RMX
LMCS_NUM	EQU 03FFCH	; LMCS 256K Ram at 0000h,0 WAIT
MPCS_NUM	EQU 0A0BDH	; MPCS 256K,I/O,7PCS,1 WAIT NoRDY 
UMCS_NUM	EQU 0F03DH	; UMCS SYS ROM BASE F0000, 1 Wait NoRDY
MMCS_NUM	EQU 081FDH	; MMCS USR ROM BASE 80000, 1 Wait NoRDY
PACS_NUM	EQU 0003FH	; PACS I/O BASE 00000, 3 Wait NoRDY		


;
; Timer control registers
;

TCTRL_0		EQU 0FF56H	; Timer 0 control registers
TMAX_CNT_B_0	EQU 0FF54H	; Timer  Maximum count B
TMAX_CNT_A_0	EQU 0FF52H	; Timer  Maximum count A
TCOUNT_0	EQU 0FF50H	; Timer count

TCTRL_1		EQU 0FF5EH	; Timer 1 control registers
TMAX_CNT_B_1	EQU 0FF5CH	; Timer  Maximum count B
TMAX_CNT_A_1	EQU 0FF5AH	; Timer  Maximum count A
TCOUNT_1	EQU 0FF58H	; Timer count

TCTRL_2		EQU 0FF66H	; Timer 2 control registers
TMAX_CNT_A_2	EQU 0FF62H	; Timer  Maximum count A
TCOUNT_2	EQU 0FF60H	; Timer count


;
; DMA Register address equates
;

DMA_SRC_0	EQU 0FFC0H	; DMA Source pointer 
DMA_SRC_MSB_0	EQU 0FFC2H	; DMA Source pointer ( 3 MSBs)
DMA_DEST_0	EQU 0FFC4H	; DMA Destination pointer
DMA_DEST_MSB_0	EQU 0FFC6H	; DMA Destination pointer ( 3 MSBs )
DMA_TCOUNT_0	EQU 0FFC8H	; DMA Transfer count
DMA_CTRL_0	EQU 0FFCAH	; DMA control register

DMA_SRC_1	EQU 0FFD0H	; DMA Source pointer 
DMA_SRC_MSB_1	EQU 0FFD2H	; DMA Source pointer ( 3 MSBs)
DMA_DEST_1	EQU 0FFD4H	; DMA Destination pointer
DMA_DEST_MSB_1	EQU 0FFD6H	; DMA Destination pointer ( 3 MSBs )
DMA_TCOUNT_1	EQU 0FFD8H	; DMA Transfer count
DMA_CTRL_1	EQU 0FFDAH	; DMA control register


;                        
; Programmable interrupt controller registers ( Cascade mode )
;

INT0_INT_CTRL	EQU 0FF38H	; INT0 control register
INT1_INT_CTRL	EQU 0FF3AH	; INT1 control register
INT2_INT_CTRL	EQU 0FF3CH	; INT2 control register
INT3_INT_CTRL	EQU 0FF3EH	; INT3 control register

INT0_CTRL_NUM	EQU 00020H	; INT0 Cascade, priority 0
INT1_CTRL_NUM	EQU 00000H	; INT1 priority 0
INT3_CTRL_NUM	EQU 00000H	; INT3 priority 0
		    		
DMA0_INT_CTRL 	EQU 0FF34H	; DMA 0 control register
DMA1_INT_CTRL	EQU 0FF36H	; DMA 1 control register

DMA0_INT_NUM	EQU 0000FH	; DMA 0 control register
DMA1_INT_NUM	EQU 0000FH	; DMA 1 control register

TIMER_INT_CTRL	EQU 0FF32H	; Timer control register
TIMER_INT_NUM	EQU 0000FH	; Timer control register value

INT_VECT_REG	EQU 0FF20H	; Interrupt vector register
INT_EOI_REG	EQU 0FF22H	; EOI ( end of interrupt ) register
INT_POLL_REG	EQU 0FF24H	; Interrupt poll register
INT_POLL_SR	EQU 0FF26H	; Interrupt poll status register
INT_MASK_REG	EQU 0FF28H	; Interrupt mask register
INT_PMSK_REG	EQU 0FF2AH	; interrupt priority mask register
INT_SERV_REG	EQU 0FF2CH	; Interrupt in service register
INT_REQ_REG	EQU 0FF2EH	; Interrupt request register
INT_STAT_REG	EQU 0FF30H	; Interrupt status register

INT_VECT_NUM	EQU 00000H	; Interrupt vector register @ 0H
INT_MASK_NUM	EQU 00000H	; Interrupt mask register
INT_PMSK_NUM	EQU 00007H	; interrupt priority mask register
INT_SERV_NUM	EQU 00000H	; Interrupt in service register

INT_EOI_TMR	EQU  08008h	; EOI, nonspecific, timer 
INT_EOI_DMA0	EQU  0800Ah	; EOI, nonspecific, dma 0
INT_EOI_DMA1	EQU  0800Bh	; EOI, nonspecific, dma 1
INT_EOI_INT0	EQU  0800Ch	; EOI, nonspecific, int 0
INT_EOI_INT1	EQU  0800Dh	; EOI, nonspecific, int 1
INT_EOI_INT3	EQU  0800Fh	; EOI, nonspecific, int 3

PWR_FAIL_INT_NUM   EQU   03h	; int number for power fail 

