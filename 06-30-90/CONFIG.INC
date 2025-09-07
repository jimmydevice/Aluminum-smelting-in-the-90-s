;**************************************************************
; config .inc
;
; This file contains the VRTX32 workspace size calculation and 
; the VRTX32 Configuration Table.


;  configuration values to use 

US      EQU     80H     ; user stack size per task (paragraphs)
T       EQU     20      ; maximum number of tasks
P       EQU     0       ; maximum number of memory partitions
B       EQU     0       ; maximum number of memory blocks
E       EQU     0       ; maximum number of partition extensions
Q       EQU     10      ; maximum number of queues
QE      EQU     0800H   ; maximum number of queue elements
CB      EQU     16      ; max no of CBs for event flags & semaphs
IDLE    EQU     80h     ; idle task stack size (paragraphs)
ISTK    EQU     80h     ; interrupt stack size (paragraphs)


;  calculate VRTX32 workspace size

VRTX_WS_SIZE1 EQU 1810+110*T+64*P+4*B+32*E+32*Q+4*QE+36*CB
VRTX_WS_SIZE2 EQU (VRTX_WS_SIZE1+15)/16  ; convert to paragraphs
VRTX_WS_SIZE  EQU VRTX_WS_SIZE2+T*US+IDLE+ISTK

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;
; VRTX32 Configuration Table

PUBLIC	vrtx_config_table

vrtx_config SEGMENT PUBLIC 'CODE'

assume cs:vrtx_config

vrtx_config_table:

   DW  VRTX32_ws_seg  ; VRTX32 workspace address (segment)   
   DW  VRTX_WS_SIZE   ; VRTX32 workspace size (paragraphs)   
   DW  0              ; reserved                             
   DW  ISTK           ; ISR stack size (paragraphs)          
   DW  CB             ; for semaphores and event flags       
   DW  IDLE           ; idle task stack size (paragraphs)    
   DW  0              ; reserved                             
   DW  US             ; task stack size (paragraphs)         
   DD  0              ; reserved                             
   DW  T              ; max active tasks                     
   DW  0              ; reserved                             
   DD  0              ; TXRDY driver routine                 
   DD  0              ; TCREATE routine pointer              
   DD  0              ; TDELETE routine pointer              
   DD  0              ; TSWITCH routine pointer              
   DD  0              ; component vector table address       
vrtx_config ENDS 
