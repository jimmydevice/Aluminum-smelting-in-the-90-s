;**************************************************************
; dbconfig .inc  --  RTscope configuration
;
; This file contains the RTscope workspace size calculation and 
; the RTscope Configuration Table.


; RTscope configuration values to use

QID       		equ 	80     ; RTscope input queue id
QSIZE     		equ 	80     ; RTscope input queue size
LINELEN   		equ 	80     ; max length of command line
HSTACK    		equ 	10     ; number of saved lines
ALIASIZE  		equ 	80     ; size of alias table
SYMSIZE   		equ 	80     ; size of symbol table
NUMPORTS  		equ 	2      ; channels number
TOGGLE    		equ 	1BH    ; toggle character for single channel
XON       		equ 	11H    ; XON character
XOFF      		equ 	13H    ; XOFF character
HOSTEXIT  		equ 	1H     ; exit transparent mode

; calculate RTscope workspace size 

DB_WSSIZE1 EQU 5500+((HSTACK+1)*(LINELEN+4)*2)+(ALIASIZE*100)
DB_WSSIZE2 EQU DB_WSSIZE1+(SYMSIZE*28)
DB_WSSIZE  EQU (DB_WSSIZE2+15)/16       ; paragraphs


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;
; RTscope Configuration Table

PUBLIC	rtscope_config_table

rtscope_config SEGMENT PUBLIC 'CODE'

assume cs:rtscope_config

rtscope_config_table:

   dd   link_vrtxcode  	        ; addr of VRTX entry point
   dw   DB_wspace      		; segment addr of RTscope workspace
   dw   DB_WSSIZE      		; size of RTscope workspace (paragraphs)
   db   1              		; RTscope task priority
   db   63            		; RTscope task id ( run it hi hi hi )
   dw   SEG DB_IO_CONFIG        ; pointer to I/O configuration table
   dw   0              		; reserved
   dw   0              		; reserved
   dw   0              		; reserved
   dw   0              		; reserved
   dw   VRTX32_ws_seg  		; segment addr of VRTX workspace
   dw   0              		; reserved
   dw   0              		; reserved
   dw   0              		; reserved
   dw   VRTX_vector    		; VRTX vector number

rtscope_config   ENDS


;  This table should be segment aligned
                                        
PUBLIC DB_IO_CONFIG 	

db_config_seg SEGMENT PUBLIC 'CODE'

assume cs:db_config_seg

DB_IO_CONFIG:  

   dw   QID
   dw   QSIZE
   dw   LINELEN
   dw   HSTACK
   dw   ALIASIZE
   dw   SYMSIZE
   dw   NUMPORTS
   db   TOGGLE
   db   XON
   db   XOFF
   db   HOSTEXIT
   dd   txrdy
   dd   0              ; input filter address
   dd   0              ; output filter address
   dd   pgetc          ; PORT1_POLL - input
   dd   pputc          ; PORT1_POLL - output
   dd   0              ; PORT2_POLL - input
   dd   0              ; PORT2_POLL - output
   dd   0              ; special keys table pointer

db_config_seg ENDS
