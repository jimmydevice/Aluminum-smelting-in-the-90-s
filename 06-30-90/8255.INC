;
; 8255.inc  --  8255 PPI -  Parallel I/O chip equates - 5B / Analog enables.
; 				Copyright 1990, Industrial Control Resources
;----------------------------------------------------------------------
; file name:	 8255.inc
;
; 8255 - Programmable parallel interface ( PPI )
;
; Board: 		UMAC 6000
;
; date:		Jan 26, 1990             Jim Davis
;
;
;
										 
PPI_ANLG_A		EQU  0020H	; WR RD A5 A4 A3 A2 A1 A0 
PPI_ANLG_B		EQU  0021H    	; Dip switch input
PPI_DIPSW		EQU  0021H    	; Dip switch input alias
PPI_ANLG_C		EQU  0022H    	; ld1 ld2 ld3 ld4 dtr mux=(a2-a0)
PPI_ANLG_CTRL		EQU  0023H    	; Analog select control port

PPI_5B_A		EQU  0010H    	; output for CH 0 - 7
PPI_5B_B		EQU  0011H    	; output for CH 8 - 15
PPI_5B_C		EQU  0012H    	; output for CH 16 - 23
PPI_5B_CTRL  		EQU  0013H    	; 5B select control port

PPI_ANLG_CTRL_NUM	EQU  0082H    	; Set A-C for output, B input 
PPI_5B_CTRL_NUM	        EQU  0080H    	; Set ports for OUTPUT, Mode 0

 
DIO_PORT0          EQU     00      ; Digital I/O ports 
DIO_PORT1          EQU     01
DIO_PORT2          EQU     02
DIO_PORT3          EQU     03
DIO_PORT4          EQU     04
DIO_PORT5          EQU     05
DIO_CONFIG         EQU     06
DIO_0_INT_NUM      EQU     048h 	; interrupt from digital I/O chan 0
DIO_1_INT_NUM      EQU     04Ah 	; interrupt from digital I/O chan 1

