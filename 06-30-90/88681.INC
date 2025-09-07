;
; 88681.inc  --  88681 Serial I/O Chip equates
; Copyright 1989, Industrial Control Resources
;
;----------------------------------------------------------------------
; file name:	 88681.inc
;
; 88681A - Dual UART with parallel I/O and 16 Bit timer 
;
; Board: 		UMAC 6000
;
; date:		Jan 26, 1990             Jim Davis
;
;
; Description:
;	The 88681 is a dual UART with internal baud rate generators
;	16 bit Timer / Counter and a 8 bit parallel input output port.
;	The chip is better known in the 68K world as a 68681.
;
;	The system uses the parallel output for unknown functions
;	and will have to be fingered by examination of the schematics.
;	The system has buffered all the necessary handshake lines
;	and the initialization routines will handle this.
;
;	Access this part using the equates ONLY. The part has
;	registers that will cause the component to hang or go
;	go into undefined states, See the data sheet from EXAR
;	for more information. 
;
;	All register symbolic references follow the Mfg
;	naming convention preceeded with DUART_ .
;
; 			WRITE 

DUART_BASE      EQU  280H       ; Base of duart
DUART_MR1_A  	EQU  280H	; Mode register for channel A of DUART
DUART_CSR_A  	EQU  281H	; Clock select register for A
DUART_CR_A   	EQU  282H	; Command register for A
DUART_TX_A  	EQU  283H	; Transmit register for A
DUART_ACR    	EQU  284H	; Aux control register for A
DUART_IMR    	EQU  285H	; Interrupt Mask register
DUART_CTUR   	EQU  286H	; Counter/Timer register Upper byte
DUART_CTLR   	EQU  287H	; Counter/Timer register Lower byte
DUART_MR1_B  	EQU  288H	; Mode register for channel B of DUART
DUART_CSR_B  	EQU  289H	; Clock select register for B
DUART_CR_B   	EQU  28AH	; Command register for B
DUART_TX_B  	EQU  28BH	; Transmit register for B
DUART_IVR    	EQU  28CH	; Interrupt vector register
DUART_OPCR   	EQU  28DH	; Output Configuration register
DUART_OPBS   	EQU  28EH	; Bit set command for output register
DUART_OPBR   	EQU  28FH	; Bit Reset command for output register

;			READ

DUART_SR_A     	EQU  281H	 ; Status Register for A
DUART_ISR      	EQU  282H	 ; Interrupt Status register ( masked )
DUART_RX_A    	EQU  283H	 ; Receive register for A
DUART_IPCR     	EQU  284H	 ; Input port change register
DUART_MR_B     	EQU  288H	 ; Mode register for channel B of DUART
DUART_SR_B     	EQU  289H	 ; Status Register for B
DUART_RX_B    	EQU  28BH	 ; Receive register for B
DUART_INPUT    	EQU  28DH	 ; Input port ( Unlatched )
DUART_STARTCTC 	EQU  28EH	 ; Start counter command
DUART_STOPCTC  	EQU  28FH	 ; Stop counter command

; DUART_RESET_INT EQU    038H  	 ; control code to reset SIO interrupt
; DUART_RESET_TX_INT EQU 028H  	 ; control code to reset SIO xmit int
DUART_RX_RDY 	EQU   001H  	 ; status sent by SIO on Receive int
DUART_TX_RDY 	EQU   004H  	 ; status send by SIO on Transmit int

DUART_INT_NUM   EQU   0Fh	 ; int number for DUART ( decimal )


duart_qlen      EQU   0400h      ; 1024 characters for duart queues
duartA_qid      EQU   8          ; queue ID number for duart A
duartB_qid      EQU   9          ; queue ID number for duart B

XON		EQU	17	  
XOFF		EQU	19


