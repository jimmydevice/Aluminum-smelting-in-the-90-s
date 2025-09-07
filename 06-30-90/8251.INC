;
; 8251.inc  --  8251 Serial I/O Chip equates
; Copyright 1990, Industrial Control Resources
;----------------------------------------------------------------------
; file name:	 8251.inc
;
; 8251A - Serial communications controller 
;
; Board: 		UMAC 6000
;
; date:		Jan 26, 1990             Jim Davis
;
;
;	Baud rate generation is derived from the counter/timer 
;

SIO_DATA        	EQU 070H ; Data Port	( C port, a/b are 88681 )
SIO_CTL         	EQU 071H ; Control Port for SIO

SIO_RX_INT_NUM		EQU 041h ; int number for usart
SIO_TX_INT_NUM		EQU 04Eh ; int number for usart

;
;	Register bit field and default equates
;

;	mode register definitions
;
SIO_BRF_SYNC		EQU 00H 	; syncronous
SIO_BRF_1X		EQU 01H 	; 1x baud rate division
SIO_BRF_16X		EQU 02H 	; 16x baud rate division
SIO_BRF_64X 		EQU 03H 	; 64x baud rate division

SIO_BPC_5		EQU 00H 	; 5 bits/char
SIO_BPC_6		EQU 04H 	; 6 bits/char
SIO_BPC_7		EQU 08H 	; 7 bits/char
SIO_BPC_8		EQU 0CH 	; 8 bits/char

SIO_PARITY_ENA		EQU 10H 	; parity enable
SIO_PARITY_DIS		EQU 00H 	; parity disable

SIO_PARITY_EVEN	        EQU 20H 	; parity even if enabled
SIO_PARITY_ODD		EQU 00H 	; parity odd if enabled

SIO_SBITS_1		EQU 40H 	; 1 stop bit
SIO_SBITS_15		EQU 80H 	; 1 1/2 stop bits
SIO_SBITS_2		EQU 0C0H 	; 2 stop bits

;
; Command bit definitions
;
SIO_TX_ENA		EQU 01H		; SIO Tx Enable
SIO_DTR_ENA		EQU 02H		; SIO DTR OUTPUT enable
SIO_RX_ENA		EQU 04H		; SIO	Rx Enable
SIO_SEND_BREAK		EQU 08H		; Send break command
SIO_ERR_RESET		EQU 10H		; Reset error
SIO_RTS			EQU 20H		; Set RTS to HIGH
SIO_RESET		EQU 40H		; Internal reset of SIO chip
SIO_HUNT_MODE		EQU 80H		; Enter hunt mode, for SYNC 

;
; Status bit information
;
SIO_TX_RDY		EQU 01H		; SIO Tx ready
SIO_RX_RDY		EQU 02H		; SIO Rx ready
SIO_TX_EMPTY		EQU 04H		; SIO Tx buffer empty
SIO_PARITY_ERR		EQU 08H		; Parity error detected
SIO_OVERRUN_ERR	        EQU 10H		; Input buffer overrun err 
SIO_FRAME_ERR		EQU 20H		; Framing error, bit jitter
SIO_BREAK_DETECT	EQU 40H		; Break detected on receive
SIO_DSR			EQU 80H		; Data set ready input


;
; Status bit definitions
;

;
; mode default
;
SIO_MODE_DEFLT	EQU  SIO_BRF_16X+SIO_BPC_8+SIO_PARITY_DIS+SIO_SBITS_1		

;
;  command default
;
SIO_CMD_DEFLT  	EQU SIO_TX_ENA + SIO_RX_ENA + SIO_ERR_RESET 

; queue equates

sio_qlen        EQU   0200h      ; 512 characters for sio queue
sio_qid         EQU   10         ; queue ID number for sio
