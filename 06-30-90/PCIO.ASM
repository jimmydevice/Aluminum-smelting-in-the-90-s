;:ts=8
;
;	IBM PC Support routines
;
	include lmacros.h
dataseg	segment	word public 'data'
BASE		equ	3f8H

DATA		dw		BASE+0		;data register
INTENAB	dw		BASE+1		;interrupt enable
DIVLAT		dw		BASE+0		;divisor latch (least sig. byte)
INTID		dw		BASE+2		;interrupt identification
LINECTL	dw		BASE+3		;line control
MODCTL		dw		BASE+4		;modem control
LINSTAT	dw		BASE+5		;line status
MODSTAT	dw		BASE+6		;modem status

INTNUM  	db		12			;COM1 interrupt vector #
INTMASK 	db		10H			;bit mask for 8259.
INTCTL		equ		20h			;8259 control register
INTCHIP 	equ		21h			;8259 mask register

extrn		inqh_:word
extrn		frompc_:word
extrn		stopped_:word
extrn		com_stat_:word
extrn		dlecount_:word

vec_save dd	?
intr_reg db	?
intr_chp db	?
dataseg ends


	assume	ds:dataseg

data_add dw    	?	;codesegment variable for location of dataseg in 'C'

	procdef	putcom,<<outvalue,word>>
	mov	dx,LINSTAT
notready:
	in	al,dx
	and	ax,20H			;is the transmitter ready?
	jz	notready		;not yet
	mov	al,byte ptr outvalue
	mov	dx,DATA
	out	dx,al			;output the data
	pret
	pend	putcom

	procdef	cominit,<<speed,word>,<channel,word>>
	cmp	channel,1
	je	skipfix
;
;	we are using SERIAL2, adjust I/O ports, and Int vectors
;
	mov	bx,offset DATA
	mov	al,2
fixloop:
	mov	byte ptr 1[bx],al
	add	bx,2
	cmp	bx,offset MODSTAT
	jbe	fixloop
	dec	INTNUM			;serial2 uses IRQ3
	shr	INTMASK,1

skipfix:
	mov	data_add,ds		;mov 'C' dataseg address to var.
	push	es
	mov	ah,35h		;ask DOS for current int vector
	mov	al,INTNUM
	int	21h
	mov 	word ptr vec_save,bx
	mov	word ptr vec_save+2,es
	mov	ah,25h		;ask DOS to set new int vector
	mov	al,INTNUM
	push	ds
	mov	dx,cs
	mov	ds,dx
	mov	dx,offset intsr		;addr of interupt service in DS:DX
	int	21h
	pop	ds
	pop	es

	mov	dx,INTENAB		;get contents of interupt enable reg.
	in	al,dx
	mov	intr_reg,al 		;sav contents of interupt enable reg.
	mov	al,0			;disable interupts for now
	out	dx,al
	mov	dx,INTCHIP		;get contents of interupt chip
	in	al,dx
	mov	intr_chp,al		;sav contents of interupt chip
	mov	cl,INTMASK
	not	cl
	and	al,cl
	out	dx,al			;turn on interupt chip

	cmp	speed,0
	je	nosetup

	mov	al,80H
	mov	dx,LINECTL
	out	dx,al
	mov	ax,0c200H
	mov	dx,1		;dividend = 0x1c200
	div	speed		;compute baud rate divisor
	mov	dx,DIVLAT
	out	dx,al		;setup com port to given baud rate
	mov	al,ah
	inc	dx		;second byte of divisor latch
	out	dx,al
nosetup:
	mov	al,03H		;set 8 data, 1 stop, no parity
	mov	dx,LINECTL
	out	dx,al
	inc	dx
	mov	al,0bh		;turn on DTR, RTS and enable ints 
	out	dx,al
	mov	al,020h		;send EOI to 8259
	out	INTCTL,al
	mov	dx,DATA
	in	al,dx		;just in case one was waiting for us
	mov	dx,INTENAB	;now turn on 8250 interupts
	mov	al,01H		;enable data ready intr.
	out	dx,al
	pret
	pend	cominit

	procdef	comrest
	mov	al,intr_reg
	mov	dx,INTENAB
	out	dx,al
	mov	al,intr_chp
	mov	dx,INTCHIP
	out	dx,al
;
	push	ds
	mov	ah,25h		;ask DOS to restore old int vector
	mov	al,INTNUM
	lds	dx,vec_save
	int	21H
	pop	ds
	pret
	pend	comrest

	public	intsr
intsr	proc	far
	push 	ds
	push	ax
	push	dx
	push	bx
	mov	ds,data_add
	mov	dx,DATA
	in	al,dx			; yes, get the byte
	cmp	al,013h			; check for stopped from umac
	je	stopin
	cmp	al,011h			; check for restart input
	je	startin			;
	mov bx,dlecount_	; get dle count 
	cmp	al,10h			; a DLE ?, inc the dle count,if etx/dle, all done
	jne	nodle			; 
	inc bx				; inc the dle count
	jmp founddle		
nodle:
	cmp	al,03h			; a ETX ?, check the dle count
	jne	noetx			; not a etx, stuff the buffer
	cmp	bx,0h			; and a dle too?
	je founddle			; no such luck,
	mov	bx,-1			; set the done flag
	mov	com_stat_,bx	; indicate that message received
noetx:					; not a ETX?
	xor bx,bx			; reset the dle count
founddle:				; entry for dle found
	mov dlecount_,bx	; save dle count 
	mov	bx,inqh_		; get ready to stuff it
	mov	byte ptr frompc_[bx],al	;mov char. into cue
	inc	bx				;increment cue head 
	cmp	bx,1000h		; check if end of buffer
	jne	nooverfl		; no overflow
	mov	bx,10			; else reset the pointer ( for com )
nooverfl:
	mov	inqh_,bx		; will never wrap, no need to check

;
donein:
	mov	al,020h		;send EOI to 8259
	out	INTCTL,al
	pop	bx
	pop	dx
	pop	ax
	pop	ds
	iret
stopin:	
	mov	ax,-1			; set the stopped flag
	mov	stopped_,ax		
	jmp	donein
startin:
	mov	ax,0			; set the stopped flag
	mov	stopped_,ax		
	jmp	donein

intsr	endp

	finish
	end

