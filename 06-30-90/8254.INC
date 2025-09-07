;----------------------------------------------------------------------
;  8254.inc  --  8254 Programmable Interval Timer chips equates
;	Includes Watchdog, TEST and Frequency control registers
; 	Copyright 1990, Industrial Control Resources
; file name:	 8254.inc
;
; 8254 - Programmable interval counter / timer
;
; Board: 	UMAC 6000
;
; Date:		Jan 26, 1990
;
;----------------------------------------------------------------------

;	Chip U47, Used as freq counter

PIT0_DATA_0    	EQU  040H 	; PIT counter 0 
PIT0_DATA_1    	EQU  041H 	; counter 1
PIT0_DATA_2    	EQU  042H 	; counter 2
PIT0_CTRL      	EQU  043H 	; PIT command/control port number

FREQ_INT_NUM 	EQU  04CH	; int number frequency input
TBASE_OV_INT_NUM EQU 04DH	; int number time base counter overflow


FREQ_MUX_SEL	EQU  0008H	; Frequency Multiplexer address select
FREQ_CLEAR	EQU  000AH	; Frequency clear
TEST_SYNC	EQU  0009H	; Test SYNC ????????????
TEST_ERROR1	EQU  000BH	; Test ERROR
TEST_ERROR2	EQU  000AH	; Test ERROR
WATCHDOG_RESET	EQU  0009H	; Watchdog reset
FREQ_START     	EQU  0008h	; Frequency counter start


; Chip	U48, Used as Event counters and 1 Mhz pacer clock for ADC

PIT1_DATA_0    	EQU  050H 	; event #1
PIT1_DATA_1    	EQU  051H 	; event #2
PIT1_DATA_2    	EQU  052H 	; pacer clock
PIT1_CTRL      	EQU  053H 	; PIT command/control port number
EVENT_0_INT_NUM	EQU  049H	; int number for high speed event counter 0
EVENT_1_INT_NUM	EQU  04BH	; int number for high speed event counter 1


; Chip U49, Used as UART timeout, 10 Ms tick timer, baud gen 8251 UART

PIT2_DATA_0 	   EQU  060H 	; PIT counter 0 
PIT2_DATA_1 	   EQU  061H 	; counter 1
PIT2_DATA_2 	   EQU  062H 	; counter 2
PIT2_CTRL   	   EQU  063H 	; PIT command/control port number
PIT2_TBRK_INT_NUM  EQU  04FH	; Uart timeout or break detect type 3F
PIT2_CLK_INT_NUM   EQU	042H	; 10 Ms Clock, type 32, slave

;
; Configuration registers and control word formats
;
; OR the fields together when programming the parts
;


; Select counter fields are bits 6-7 of the CWF register

PIT_SC0_NUM	   EQU	00000000B	; Counter select 0
PIT_SC1_NUM	   EQU	01000000B	; Counter select 1
PIT_SC2_NUM	   EQU	10000000B	; Counter select 2
PIT_RDBK_NUM	   EQU	11000000B	; Readback command

; Read/ Write registers select	fields are bits 4-5 of CFW register

PIT_CLC_NUM	   EQU	00000000B	; Counter Latch command 
PIT_RWLSB_NUM	   EQU	00010000B	; Read/write least sig byte
PIT_RWMSB_NUM	   EQU	00100000B	; Read/write most sig byte
PIT_RWLMSB_NUM	   EQU	00110000B	; Read/write LSB then MSB

; Mode field select bits

PIT_MODE0_NUM	   EQU	00000000B	; Mode 0 
PIT_MODE1_NUM	   EQU	00000010B	; Mode 1 
PIT_MODE2_NUM	   EQU	00000100B	; Mode 2 
PIT_MODE3_NUM	   EQU	00000110B	; Mode 3 
PIT_MODE4_NUM	   EQU	00001000B	; Mode 4 
PIT_MODE5_NUM	   EQU	00001010B	; Mode 5 

; BCD select field

PIT_BINMODE_NUM   EQU	00000000B	; Count in binary mode
PIT_BCDMODE_NUM   EQU	00000001B	; Count in BCD 4 digits

;
; Misc tables for baud rate generation and tick timer defaults for the 6000
;
;
; Setup constants and baudrate table for CTC chip 
;
; Baud clock reference is 8 Mhz on port 2 of the 82C54 PIT U49
; Counter is 16 Bits Running in mode 3 ( square wave mode )
; The baud rate divider is set to /16 with the clock generator 
; set to 52/34H which gives us 9600 Baud.
;
;
PIT2_C2_9600_LSB   EQU	0034H	; Least significant bit for 9600 Baud
PIT2_C2_9600_MSB   EQU	0000H	; Most significant bit for 9600 Baud

;
; define control register setup for PIT2 Counter 2, Baud rate generator
;
PIT2_C2_CTRL_NUM   EQU	PIT_RWLMSB_NUM OR PIT_MODE3_NUM	OR PIT_SC2_NUM  
;

; define control register setup for PIT2 counter 1, Tick timer
;
; Tick timer clock reference is 1 Mhz on input of counter 1
;
; setup for mode 2
;
PIT2_C1_CTRL_NUM    EQU	 PIT_RWLMSB_NUM OR PIT_MODE2_NUM OR PIT_SC1_NUM
;
PIT2_C1_100Hz_LSB   EQU	 0010H	; Least sig byte of tick timer count
PIT2_C1_100Hz_MSB   EQU	 0027H	; Most sig byte of tick timer count
;
;
; define control register setup for PIT1 counter 2, ADC pacer clock
;
; ADC pacer clock reference is 1 Mhz on input of counter 2
; and is used as a pulse stretcher for the ADC.
;
; setup for mode 4
;
PIT1_C2_CTRL_NUM    EQU	 PIT_RWLSB_NUM OR PIT_MODE4_NUM OR PIT_SC2_NUM
;
;
;
;
; event counters for external events
;
; define control register setup for PIT1 counter 0, Event channel 0
;
; Events are defined as a rising edge followed by a falling edge ( pulse )
;
; setup for mode 0
;
PIT1_C0_CTRL_NUM    EQU	 PIT_RWLMSB_NUM OR PIT_MODE0_NUM OR PIT_SC0_NUM
PIT1_C1_CTRL_NUM    EQU	 PIT_RWLMSB_NUM OR PIT_MODE0_NUM OR PIT_SC1_NUM
;
