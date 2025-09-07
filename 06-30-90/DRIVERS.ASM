;
; drivers.asm
;
; Copyright 1990 By Industrial Control Resources, Goldendale Wa.
;
;  	This file contains the hardware interface drivers for
;  	running VRTX and RTSCOPE on the uMAC 6000,  
;
;--------------------------------------------------------------------------
;
; Name: txrdy.inc -- Intel 8251 TxRdy output routine
; For use with rtscope on port 3
;
;--------------------------------------------------------------------------

public  txrdy

txrdy  PROC  FAR

   	PUSH  AX             ; save register used
   	MOV   AL,CH          ; move from where rtscope put it
   	OUT   SIO_DATA,AL    ; output character to sio
   	POP   AX             ; restore register
   	RET                  ; return far to caller
txrdy  ENDP

;-------------------------------------------------------------------------
;
; Name: txrdy_a.inc -- Duart port 'A' txrdy routine
;
;-------------------------------------------------------------------------
public  txrdy_a

txrdy_a  PROC  FAR

   	PUSH    AX        ; save register used
   	PUSH    DX        ; save register used
   	MOV	DX,DUART_TX_A
   	MOV     AL,CH     ; move from where VRTX32 put it
   	OUT     DX,AL     ; output character to duart
   	POP     DX        ; restore register
   	POP     AX        ; restore register
   	RET               ; return far to caller
txrdy_a  ENDP
;
;-------------------------------------------------------------------------
;
; Name: txrdy_b.inc -- Duart port 'B' txrdy routime
;
;-------------------------------------------------------------------------

public  txrdy_b

txrdy_b  PROC  FAR

   	PUSH    AX        ; save register used
   	PUSH    DX        ; save register used
   	MOV	DX,DUART_TX_B
   	MOV     AL,CH     ; move from where VRTX32 put it
   	OUT     DX,AL     ; output character to duart
   	POP     DX        ; restore register
   	POP     AX        ; restore register
   	RET               ; return far to caller
txrdy_b  ENDP

;--------------------------------------------------------------------------
;
; Name:  sioisr.inc  --  Intel 8251 Character I/O  ISR
; flat panel display driver if dip switch 7 is OFF 
;--------------------------------------------------------------------------

public   sio_rx_isr

sio_rx_isr  PROC FAR

   	PUSH  ax                ; save reg throughout
   	MOV   ax,UIFENTER       ; opcode for ISR entry
   	INT   VRTX_vector       ; tell VRTX about interrupt

   	PUSH  dx
   	MOV   dx,PIC_M_STATUS   ; get reset int address
   	MOV   al,PIC_EOI_RX2	; UART ( com 2 ) Receive end-of-interrupt   	
	OUT   dx,al
	MOV   ax,INT_EOI_INT0	; EOI, specific, will reset this active int
	MOV   dx,INT_EOI_REG	; EOI ( end of interrupt ) register
	OUT   dx,ax

   	PUSH    cx                ; save reg to pass char to VRTX32
        PUSH    DI
   	IN      al,SIO_DATA       ; get received character
        MOV     DX,0            ; zero out DX
        MOV     CH,0            ; and C high
   	MOV     cl,al           ; copy received char
   	MOV     AX,SCFQPOST
   	MOV     DI,sio_qid      ; queue id
   	INT     VRTX_vector
        POP     DI
   	POP     cx                ; restore reg
   	POP     dx

   	MOV     ax,UIFEXIT        ; VRTX will restore our pushed ax
 	INT     VRTX_vector       ; no return from this point
sio_rx_isr    	ENDP

;--------------------------------------------------------------------------
;
; Name:  sio_tx_isr  --  Port C txmit ready ISR
;
;--------------------------------------------------------------------------

public   sio_tx_isr
sio_tx_isr PROC FAR

   	PUSH  ax                  ; save reg throughout
   	MOV   ax,UIFENTER         ; opcode for ISR entry
   	INT   VRTX_vector         ; tell VRTXope about interrupt

   	PUSH  dx                  ; save register
   	MOV   al,PIC_EOI_TX2      ; send end-of-interrupt to slave PIC
   	OUT   PIC_S_STATUS,AL     ; send it out

	MOV   dx,PIC_M_STATUS     ;  send end-of-interrupt to master PIC
   	MOV   al,PIC_EOI_SLAVE	  ; interrupt from slave PIC
	OUT   dx,al

	MOV   ax,INT_EOI_INT0	  ; EOI for master input on 80188
	MOV   dx,INT_EOI_REG	  ; EOI ( end of interrupt ) register
	OUT   dx,ax
   	POP   dx

   	PUSH  cx                  ; save reg so VRTXOPE can put char in 'ch'
   	MOV   ax,UIFTXRDY         ; ask for the next character to send
   	INT   VRTX_vector
   	OR    ax,ax               ; is a character available to send?
   	JNZ   char_sent           ; if no, act like we already sent one
   	MOV   al,ch               ; get the char returned from VRTXope
   	OUT   SIO_DATA,AL         ; send character out
char_sent:
   	POP   cx                  ; restore reg

   	MOV   ax,UIFEXIT        ; VRTXope will restore our pushed ax
 	INT   VRTX_vector       ; no return from this point
sio_tx_isr  ENDP

;--------------------------------------------------------------------------
;
; Name:  rt_sioisr.inc  --  Intel 8251 Character I/O  ISR
; For use with rtscope on port 3 if dip switch 7 is on for RTSCOPE 
; display ( debug mode ).
;--------------------------------------------------------------------------

public   rt_sio_rx_isr

rt_sio_rx_isr  PROC FAR

   	PUSH  ax                ; save reg throughout
   	MOV   ax,DBFENTER       ; opcode for ISR entry
   	INT   RTSC_vector       ; tell rtscope about interrupt

   	PUSH  dx
   	MOV   dx,PIC_M_STATUS   ; get reset int address
   	MOV   al,PIC_EOI_RX2	; UART ( com 2 ) Receive end-of-interrupt   	
	OUT   dx,al
	MOV   ax,INT_EOI_INT0	; EOI, specific, will reset this active int
	MOV   dx,INT_EOI_REG	; EOI ( end of interrupt ) register
	OUT   dx,ax
   	POP   dx

   	PUSH  cx                ; save reg to pass char to RTSC32
   	IN    al,SIO_DATA       ; get received character
   	MOV   ch,al             ; copy received char
   	MOV   ax,DBFRXCHR       ; tell rtscope about received char
  	INT   RTSC_vector
   	POP   cx                ; restore reg

   	MOV   ax,DBFEXIT        ; rtscope will restore our pushed ax
 	INT   RTSC_vector       ; no return from this point
rt_sio_rx_isr		ENDP

;--------------------------------------------------------------------------
;
; Name:  rt_sio_tx_isr  --  Port C txmit ready ISR
;
;--------------------------------------------------------------------------

public   rt_sio_tx_isr
rt_sio_tx_isr PROC FAR

   	PUSH  ax                  ; save reg throughout
   	MOV   ax,DBFENTER         ; opcode for ISR entry
   	INT   RTSC_vector         ; tell rtscope about interrupt

   	PUSH  dx                  ; save register
   	MOV   al,PIC_EOI_TX2      ; send end-of-interrupt to slave PIC
   	OUT   PIC_S_STATUS,AL     ; send it out

	MOV   dx,PIC_M_STATUS     ;  send end-of-interrupt to master PIC
   	MOV   al,PIC_EOI_SLAVE	  ; interrupt from slave PIC
	OUT   dx,al

	MOV   ax,INT_EOI_INT0	  ; EOI for master input on 80188
	MOV   dx,INT_EOI_REG	  ; EOI ( end of interrupt ) register
	OUT   dx,ax
   	POP   dx

   	PUSH  cx                  ; save reg so RTSCOPE can put char in 'ch'
   	MOV   ax,DBFTXRDY         ; ask for the next character to send
   	INT   RTSC_vector
   	OR    ax,ax               ; is a character available to send?
   	JNZ   rt_char_sent        ; if no, act like we already sent one
   	MOV   al,ch               ; get the char returned from rtscope
   	OUT   SIO_DATA,AL         ; send character out
rt_char_sent:
   	POP   cx                  ; restore reg

   	MOV   ax,DBFEXIT        ; rtscope will restore our pushed ax
 	INT   RTSC_vector       ; no return from this point
rt_sio_tx_isr  ENDP

;--------------------------------------------------------------------------
;
; Name:rtcisr.inc  --  clock interrupt service routine
;
;--------------------------------------------------------------------------
;
public rtc_isr
;
rtc_isr PROC FAR

   	PUSH  ax              	; save reg from ui_enter opcode load

        MOV   ax,UIFENTER     	; tell VRTX32 we're in an ISR
   	INT   VRTX_vector

   	PUSH  dx              	; save reg from ui_enter opcode load

   	MOV   dx,PIC_M_STATUS   ; get reset int address
   	MOV   al,PIC_EOI_RTC	; Real time clock ( 100 Ms. ) EOI reset
	OUT   dx,al

	MOV   ax,INT_EOI_INT0	; EOI, specific, will reset input 0
	MOV   dx,INT_EOI_REG	; EOI ( end of interrupt ) register
	OUT   dx,ax

  	POP   dx              	; restore reg from int controller reset int

   	MOV   ax,UIFTIMER     	; tell VRTX32 one clock tick elapsed
   	INT   VRTX_vector

   	MOV   ax,UIFEXIT      	; and now exit gracefully
   	INT   VRTX_vector     	; there's no return from this call
rtc_isr ENDP
	
;--------------------------------------------------------------------------
;
; Name:adcisr.inc  --  Analog to digital conversion interrupt handler
;
;--------------------------------------------------------------------------
;
public adc_isr
;
;
adc_isr PROC FAR

   	PUSH  ax              	; save reg from ui_enter opcode load

	MOV   ax,UIFENTER     	; tell VRTX32 we're in an ISR
   	INT   VRTX_vector

   	PUSH  dx              	; save reg from ui_enter opcode load

   	MOV   dx,PIC_M_STATUS   ; get reset int address
   	MOV   al,PIC_EOI_ADC	; analog/digital converter EOI reset
	OUT   dx,al

	MOV   ax,INT_EOI_INT0	; EOI, specific, will reset input 0
	MOV   dx,INT_EOI_REG	; EOI ( end of interrupt ) register
	OUT   dx,ax

  	POP   dx              	; restore reg from int controller reset int
   	MOV   ax,UIFEXIT      	; and now exit gracefully
   	INT   VRTX_vector     	; there's no return from this call
adc_isr ENDP


;--------------------------------------------------------------------------
;
; pputc.inc  --  output polling routine 
;
;--------------------------------------------------------------------------

public  pputc

pputc   PROC   FAR

   	PUSH    bp
   	MOV     bp,sp
   	IN      al,SIO_CTL		; channel C transmit ready bit set?
   	AND     al,SIO_TX_EMPTY		; SIO Tx buffer empty
   	JZ      pputc_not_ready 	; no - exit with error code

   	MOV     ax,WORD PTR [BP+6]
   	OUT	SIO_DATA,AL 		; send it to the USART
   	SUB 	ax,ax                 	; output ok
   	JMP     pgetc_exit

pputc_not_ready:
  	 MOV     ax,0FFh               	; return error code
pputc_exit:
   	POP     BP
   	RET
pputc   ENDP

;--------------------------------------------------------------------------
;
; pgetc.inc  --  input polling routine 
;
;--------------------------------------------------------------------------

public    pgetc
pgetc     PROC FAR

	PUSH  	BP
   	MOV   	BP,SP
pgetc_check_status:
   	IN    	AL,SIO_CTL          	; is channel C RxRDY bit set?
   	AND   	AX,SIO_RX_RDY
   	JZ    	pgetc_nochar         	; no, then nothing to get
	
   	IN    	AL,SIO_DATA         	; get character
   	AND   	AX,7FH               	; strip off the high (parity) bit
   	JMP   	pgetc_exit           	; we're done
	
pgetc_nochar:
   	CMP   	BYTE PTR [BP+6],1    	; poll ?
   	JE    	pgetc_check_status   	; yes - try again
   	MOV   	AX,0FFH              	; tell vrtx no char found
pgetc_exit:
   	POP   	BP
   	RET

pgetc   ENDP

;--------------------------------------------------------------------------
;
; pputc_A  --  output polling routines for duart a port 
;
;--------------------------------------------------------------------------

public  pputc_a 

; CH = character

pputc_a PROC   NEAR
        PUSH    DX
   	MOV     DX,DUART_SR_A           ; channel A transmit ready bit set?
pputc_A_not_ready:
   	IN      al,dx                   ; channel A transmit ready bit set?
   	AND     al,DUART_TX_RDY
        JZ      pputc_A_not_ready 	; no - wait for ready

   	MOV     al,ch                   ; get character
   	MOV	dx,DUART_TX_A
   	OUT	dx,AL 		        ; send it to the DUART
        POP     dx
   	RET 
pputc_a ENDP

;--------------------------------------------------------------------------
;
; pputc_B  --  output polling routines for b port 
;
;--------------------------------------------------------------------------

public  pputc_b
; CH = character

pputc_b PROC   NEAR

        PUSH    DX
   	MOV     DX,DUART_SR_B           ; channel a transmit ready bit set?
pputc_B_not_ready:
   	IN      al,dx                   ; channel A transmit ready bit set?
   	AND     al,DUART_TX_RDY
   	JZ      pputc_B_not_ready 	; no - wait for ready

   	MOV     al,ch
   	MOV	dx,DUART_TX_B 		; send it to the DUART
   	OUT	dx,AL
        POP     DX
   	RET 
pputc_b ENDP


;--------------------------------------------------------------------------
;
; pgetc_a  --  input polling routine for port A ( duart ) 
;
;--------------------------------------------------------------------------

public    pgetc_a
pgetc_a   PROC FAR

        PUSH    DX
	PUSH  	BP
   	MOV   	BP,SP

        MOV     DX,DUART_SR_A           ; Status Register for A
pgetc_A_check_status:
   	IN    	AL,DX             	; is channel A RxRDY bit set?
   	AND   	AL,DUART_RX_RDY  	; status send by SIO on Transmit int
   	JZ    	pgetc_A_nochar         	; no, then nothing to get
	
   	MOV	dx,DUART_RX_A 		; get the char from the DUART
   	IN	AL,DX
   	AND   	AX,7FH               	; strip off the high (parity) bit
   	JMP   	pgetc_A_exit           	; we're done
	
pgetc_A_nochar:
   	CMP   	BYTE PTR [BP+6],1    	; poll ?
   	JE    	pgetc_A_check_status   	; yes - try again
   	MOV   	AX,0FFH              	; tell vrtx no char found
pgetc_A_exit:
   	POP   	BP
        POP     DX
   	RET

pgetc_a ENDP

;--------------------------------------------------------------------------
;
; pgetc_B  --  input polling routine for port B ( duart ) 
; port "B" is the DB25 connector
;--------------------------------------------------------------------------

public    pgetc_B
pgetc_B   PROC FAR

        PUSH    DX
	PUSH  	BP
   	MOV   	BP,SP

        MOV     DX,DUART_SR_B           ; Status Register for A
pgetc_B_check_status:
   	IN    	AL,DX             	; is channel A RxRDY bit set?
   	AND   	AL,DUART_RX_RDY  	; status send by SIO on Transmit int
   	JZ    	pgetc_B_nochar         	; no, then nothing to get
	
   	MOV	dx,DUART_RX_B 		; get the char from the DUART
   	IN	AL,DX
   	AND   	AX,7FH               	; strip off the high (parity) bit
   	JMP   	pgetc_B_exit           	; we're done
	
pgetc_B_nochar:
   	CMP   	BYTE PTR [BP+6],1    	; poll ?
   	JE    	pgetc_B_check_status   	; yes - try again
   	MOV   	AX,0FFH              	; tell vrtx no char found
pgetc_B_exit:
   	POP   	BP
        POP     DX
   	RET

pgetc_B ENDP



;
;--------------------------------------------------------------------------
;
; Name: Duart_int - 88681 DUART ( dual uart ) interrupt handler
;
; for touch panel and SCTOPC comms ( hard wired with queue comms )
;--------------------------------------------------------------------------
;
FAR_DATA_START SEGMENT PARA PUBLIC 'FAR_DATA'
EXTRN _port_b_stopped:WORD
FAR_DATA_START ENDS

public   duart_int
duart_int  PROC FAR

   	PUSH    ax              ; save reg throughout

   	MOV     ax,UIFENTER     ; opcode for ISR entry
   	INT     VRTX_vector     ; tell VRTX32 about interrupt

   	PUSH    dx   
        PUSH    di              ; save the registers used ( vrtx stuff )
   	PUSH    cx              ; vrtx inter communications
        PUSH    bx              ; current status of interrupt reg ( DUART )

   	MOV     dx,DUART_ISR    ; get interrupt status ( find device calling )
   	IN      al,dx
        MOV     bl,al           ; save status

; SCTOPC - supervisor computer to pot computer comms ( shove to queues )

duart_rxchr_b:
	TEST    bl,20h		; check for rx ready, B
	JE      duart_rxchr_a
        MOV     dx,DUART_RX_B	; get received character
   	IN      al,dx
        MOV     DX,0            ; zero out DX
        MOV     CH,0            ; and C high
        CMP     AL,13h          ;  ctrl S ?
        JNE     no_ctrl_s
   	MOV     cx,0h           ; stop the output
        JMP     set_stop_flag

no_ctrl_s:
        CMP     AL,11h          ;  ctrl Q ?
        JNE     no_ctrl_q
        MOV     cx,4h           ; re-enable
set_stop_flag:
        PUSH    DS
        MOV     AX,SEG _port_b_stopped
        MOV     DS,AX           ; set segment to access
        MOV     DI,offset _port_b_stopped
        MOV     DS:[DI],cx
        POP     DS
        JMP     duart_rxchr_a

no_ctrl_q:
   	MOV     cl,al           ; copy received char
   	MOV     AX,SCFQPOST
port_b_ctrl:
   	MOV     DI,duartB_qid   ; queue id
   	INT     VRTX_vector

; Touch panel driver ( put info to queue )

duart_rxchr_a:
	TEST    bl,02h		; check for rx ready, A
	JE      duart_exit
        MOV     dx,DUART_RX_A	; get received character
   	IN      al,dx
        MOV     DX,0            ; zero out DX
        MOV     CH,0            ; and C high
   	MOV     cl,al           ; copy received char
   	MOV     AX,SCFQPOST
   	MOV     DI,duartA_qid   ; queue id
   	INT     VRTX_vector

duart_exit:

	MOV     ax,INT_EOI_INT3	; EOI, specific ( reset the interrupt )
	MOV     dx,INT_EOI_REG	; EOI ( end of interrupt ) register
	OUT     dx,ax

        POP     bx
   	POP     cx
        POP     di
   	POP     dx
   	MOV     ax,UIFEXIT      ; VRTX32 will restore our pushed ax
 	INT     VRTX_vector     ; no return from this point
	
duart_int		ENDP


public  _outp
_outp PROC FAR 
        push    bp
        mov     bp,sp
        sub     sp,2
        push    dx
        mov     dx,[bp+6]       ; arg 1  port address
        mov     ax,[bp+8]       ; arg 2  value to send
        out     dx,al           ; send out port
        pop     dx
        mov     sp,bp
        pop     bp
        ret     
_outp   endp

public _inp
_inp PROC FAR
        push    bp
        mov     bp,sp
        sub     sp,2
        push    dx
        mov     dx,[bp+6]       ; arg 1  port address
        in      al,dx           ; get port #
        pop     dx
        mov     sp,bp
        pop     bp
        ret     
_inp   endp


public  _outpw
_outpw PROC FAR 
        push    bp
        mov     bp,sp
        sub     sp,2
        push    dx
        mov     dx,[bp+6]       ; arg 1  port address
        mov     ax,[bp+8]       ; arg 2  value to send
        out     dx,ax           ; send out port
        pop     dx
        mov     sp,bp
        pop     bp
        ret     
_outpw   endp

public _inpw
_inpw PROC FAR
        push    bp
        mov     bp,sp
        sub     sp,2
        push    dx
        mov     dx,[bp+6]       ; arg 1  port address
        in      ax,dx           ; get port #
        pop     dx
        mov     sp,bp
        pop     bp
        ret     
_inpw   endp



;
;--------------------------------------------------------------------------
;
; Name: event_0_isr - 8254 event counter interrupt service routine
;
;--------------------------------------------------------------------------
;
public   event_0_isr
event_0_isr  PROC FAR
        PUSH    AX
        PUSH    DX
;       INC     _evcount_chan0    ; global overflow 
        MOV     AL,0              ; reset counter to 0
	OUT	PIT1_DATA_0,al
	OUT	PIT1_DATA_0,al

   	MOV     al,PIC_EOI_EVENT0 ; interrupt from event counter 0
        JMP     EOI_SLAVE_EXIT
event_0_isr  endp



;
;--------------------------------------------------------------------------
;
; Name: event_1_isr - 8254 event counter interrupt service routine
;
;--------------------------------------------------------------------------
;
public   event_1_isr
event_1_isr  PROC FAR
        PUSH    AX
        PUSH    DX
;       INC     _evcount_chan1    ; global overflow, use struct in handlers.c 
        MOV     AL,0              ; reset counter to 0
	OUT	PIT1_DATA_1,al
	OUT	PIT1_DATA_1,al

   	MOV     al,PIC_EOI_EVENT1  ; interrupt from event counter 1
        JMP     EOI_SLAVE_EXIT     ; reset the interrupt
event_1_isr  endp


;
;--------------------------------------------------------------------------
;
; Name: DIO_0_isr - 8255 digital input interrupt service routine  port 0
;
;--------------------------------------------------------------------------
;
public   dio_0_isr
dio_0_isr  PROC FAR

        PUSH    AX
        PUSH    DX

   	MOV     al,PIC_EOI_DIO0C0	 ; interrupt from digital I/O chan 0
        JMP     EOI_SLAVE_EXIT     ; reset the interrupt
dio_0_isr  endp



;
;--------------------------------------------------------------------------
;
; Name: dio_1_isr - 8255 digital input interrupt service routine, port 1
;
;--------------------------------------------------------------------------
;
;
public   dio_1_isr
dio_1_isr  PROC FAR

        PUSH    AX
        PUSH    DX
   	MOV     al,PIC_EOI_DIO0C1	 ; interrupt from digital I/O chan 1
        JMP     EOI_SLAVE_EXIT     ; reset the interrupt
dio_1_isr  endp


;
;--------------------------------------------------------------------------
;
; Name: Input freq counter interrupt service routine
;
;--------------------------------------------------------------------------
;
public   in_freq_ctr_isr
in_freq_ctr_isr  PROC FAR

        PUSH    AX
        PUSH    DX
   	MOV     al,PIC_EOI_FREQCTR	 ; interrupt from frequency counter
        JMP     EOI_SLAVE_EXIT     ; reset the interrupt
in_freq_ctr_isr  endp


;
;--------------------------------------------------------------------------
;
; IR5 - Timebase counter overflow vector
;
;--------------------------------------------------------------------------
;

public   timebase_ov_isr
timebase_ov_isr  PROC FAR
;

        PUSH    AX
        PUSH    DX

   	MOV     al,PIC_EOI_FREQCOV ; int from freq counter overflow

EOI_SLAVE_EXIT:
   	MOV     dx,PIC_S_STATUS    ; get reset int address
	OUT     dx,al

	MOV     dx,PIC_M_STATUS    ;  send end-of-interrupt to master PIC
   	MOV     al,PIC_EOI_SLAVE   ; interrupt from slave PIC
	OUT     dx,al

	MOV     ax,INT_EOI_INT0	   ; EOI, specific, will reset input 0
	MOV     dx,INT_EOI_REG	   ; EOI ( end of interrupt ) register
	OUT     dx,ax              ; on the 80188
        

        POP     DX
        POP     AX
        IRET                       ; return from interrupt
timebase_ov_isr  endp
