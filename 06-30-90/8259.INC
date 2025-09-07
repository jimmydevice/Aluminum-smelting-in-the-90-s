;
;  8259.inc  --  8259 Interrupt Controller chip equates
;	Copyright 1990, Industrial Control Resources
;
;----------------------------------------------------------------------
; file name:	 8259.inc
;
; 8259A - Priority Interrupt Controller
;
; Board: 		UMAC 6000
;
; Date:		Jan 26, 1990 
;
;
; Description:   
;		The board contains two PICs in a master-slave
;		configuration. The PICs can be used only in a 
;	 	direct-vectored mode (master PIC generates the
;		interrupt request, when the CPU acknowledges
;		either the master or the slave the PIC puts the isr
;		vector on the bus - depending on the int source.
;
;		Note: It is necessary to send 2 or 3 CLI commands
;		to clear the interrupt. ( 2 for Master and 3 for slave )
;		The controllers are operated in cascaded mode and the 
;		cascade input comes in on INT0 with ACK on INT2/CAS mode.
;
; 
;---------------------------------------------------------------------- 
;
; Full register definition
;
; -- addresses --

PIC_M_STATUS		EQU  0200h	; master PIC status address
PIC_M_MASK	 	EQU  0201h	; master PIC mask address
PIC_S_STATUS		EQU  0030h	; slave PIC status address
PIC_S_MASK	 	EQU  0031h	; slave PIC mask address

; -- ICW command mode, A0 = 0, D4 = 1 --

ICW_CMD			EQU  010H

; -- ICW1 --

PIC_ICW4_NEED		EQU  1		; ICW4 needed
PIC_ADI_NEED		EQU  4		; call address interval 4

; -- ICW2 --

;	In the intel manuals LEVEL is refered to as TYPE 	

PIC_M_BASE_VECT  	EQU  40h  	; Base vector @ 40h
PIC_S_BASE_VECT  	EQU  48h 	; Base vector for slave interrupt

; -- ICW3 -- master

PIC_SLAVE4	 	EQU  10h 	; slave connected on level 4

; -- ICW3 -- slave

PIC_SLAVE_ID	 	EQU  4   	; slave connected at master 4 level

; -- ICW4 -- only if needed with ICW1

; Auto EOI won't work on this system. ( So I ain't gonna try )

PIC_MOD_8086	 	EQU  1		; 8086 mode, Always
PIC_AUTO_EOI	 	EQU  2		; Auto EOI operation
PIC_BUFF_MASTER  	EQU  4         ; Slave / master ( used with PIC_BUFF_MODE )
PIC_BUFF_MODE    	EQU  8         ; Buffered mode 

; -- OCW1 --	operation control words

PIC_MASK_0	 	EQU  01h	; mask level 0
PIC_MASK_1	 	EQU  02h	; mask level 1
PIC_MASK_2	 	EQU  04h	; mask level 2
PIC_MASK_3	 	EQU  08h	; mask level 3
PIC_MASK_4	 	EQU  10h	; mask level 4
PIC_MASK_5	 	EQU  20h	; mask level 5
PIC_MASK_6	 	EQU  40h	; mask level 6
PIC_MASK_7	 	EQU  80h	; mask level 7

; -- OCW2 --

PIC_LEV_ACT	 	EQU  07h	; active level bits 
PIC_NSEOI	 	EQU  20h	; EOI to the specified level
PIC_SEOI	 	EQU  60h	; specific EOI command 
PIC_SL		 	EQU  40h	; SL bit in OCW2
PIC_ROT		 	EQU  80h	; rotate bit in OCW2

; -- OCW3 --

PIC_OCW3_BASE	 	EQU  08h	; base for OCW3
PIC_OCW3_RIS	 	EQU  01h	; Read Ir Status bit
PIC_OCW3_RR	 	EQU  02h	; Read Reg bit
PIC_OCW3_P	 	EQU  04h	; P bit, polling command

; -- Interrupt Lines Connection -- master

PIC_INT_ADC	 	EQU  0		; interrupt from analog/digital converter
PIC_INT_RX2	 	EQU  1		; interrupt from UART ( com 2 ) Receive
PIC_INT_RTC	 	EQU  2		; interrupt from PIT 2, counter 2 10 Ms
PIC_INT_488	 	EQU  3		; interrupt from 7210 GPIB controller
PIC_INT_SLAVE	 	EQU  4		; interrupt from slave PIC
PIC_INT_SPARE5   	EQU  5   	; Not used, But available
PIC_INT_SPARE6   	EQU  6   	; Not used, But available
PIC_INT_SPARE7   	EQU  7   	; Not used, But available

; -- Interrupt Lines Connection -- slave

PIC_INT_DIO0C0	 	EQU  0		; interrupt from digital I/O chan 0
PIC_INT_EVENT0	 	EQU  1		; interrupt from event counter 0
PIC_INT_DIO0C1	 	EQU  2		; interrupt from digital I/O chan 1
PIC_INT_EVENT1	 	EQU  3		; interrupt from event counter 1
PIC_INT_FREQCTR	        EQU  4		; interrupt from frequency counter
PIC_INT_FREQCOV	        EQU  5		; interrupt from frequency counter overflow
PIC_INT_TX2	 	EQU  6		; interrupt from UART TX empty
PIC_INT_UARTBK	 	EQU  7		; interrupt from UART break detect

;
; -- EOI commands for specific devices, Master

PIC_EOI_ADC	 	EQU  60h	; interrupt from analog/digital converter
PIC_EOI_RX2	 	EQU  61h	; interrupt from UART ( com 2 ) Receive
PIC_EOI_RTC	 	EQU  62h	; interrupt from PIT 2, counter 2 10 Ms
PIC_EOI_488	 	EQU  63h	; interrupt from 7210 GPIB controller
PIC_EOI_SLAVE	 	EQU  64h	; interrupt from slave PIC
PIC_EOI_SPARE5   	EQU  65h  	; Not used, But available
PIC_EOI_SPARE6   	EQU  66h  	; Not used, But available
PIC_EOI_SPARE7   	EQU  67h  	; Not used, But available

; -- EOI commands for specific devices, Slave

PIC_EOI_DIO0C0	 	EQU  60h	; interrupt from digital I/O chan 0
PIC_EOI_EVENT0	 	EQU  61h	; interrupt from event counter 0
PIC_EOI_DIO0C1	 	EQU  62h	; interrupt from digital I/O chan 1
PIC_EOI_EVENT1	 	EQU  63h	; interrupt from event counter 1
PIC_EOI_FREQCTR	        EQU  64h	; interrupt from frequency counter
PIC_EOI_FREQCOV	        EQU  65h	; interrupt from frequency counter overflow
PIC_EOI_TX2	 	EQU  66h	; interrupt from UART TX empty
PIC_EOI_UARTBK	 	EQU  67h	; interrupt from UART break detect


; -- Initialize and control words --
;
; -- master PIC --

;
; ICW4 needed, cascade mode, edge triggered, does not need int. vector
;
PIC_M_ICW1	 	EQU  PIC_ICW4_NEED+ICW_CMD	

PIC_M_ICW2	 	EQU  PIC_M_BASE_VECT

PIC_M_ICW3	 	EQU  PIC_SLAVE4        ; slave connected to IR4

;
; 8086 mode, buffered master mode, Normal EOI
;
PIC_M_ICW4   	EQU  PIC_MOD_8086

;
; enable UART COM2 receive, real-time clock, analog, all but GPIB
;
PIC_M_OCW1  	EQU  NOT(PIC_MASK_1+PIC_MASK_2+PIC_MASK_4 ) AND 0FFh

; -- slave PIC --

PIC_S_ICW1	 	EQU  ICW_CMD+PIC_ICW4_NEED	

PIC_S_ICW2	 	EQU  PIC_S_BASE_VECT

; slave id number
;
PIC_S_ICW3	 	EQU  PIC_SLAVE_ID  

; 8086 mode, slave mode, Normal EOI
;
PIC_S_ICW4	 	EQU  PIC_MOD_8086 

; enable All interrupts for slave 
;
PIC_S_OCW1  	        EQU    NOT ( PIC_MASK_6 ) AND 0FFh

;

