;********************************************************************
;                        ---- START.ASM ----
;        Copyright (C) 1990 by Industrial control resources
;  Module:   START.ASM
;  Summary:  This module is an alternate startup routine for Microsofts
;            CRT0 routine. Specific for the uMAC 6000 process control
;            computer using VRTX, RTSCOPE ( Reg Trademark Ready Systems. )
;            and the math library PACLIB ( Copyright, US software ),
;            all the rest is Copyright, Industrial Control Resources.
;
        NAME MSC_START_UP_CODE		; startup.asm, version 5.2b.

; startup.asm  --  main module of board support package
; This file contains the start-up code for building a Microsoft C 
; application for the embedded environment. Most of the devices on the 
; board are initialized and have interrupt handlers or drivers supplied.
; If you wish ( or need ) to make changes to the init routines or 
; to add a device driver or interrupt handler, this is the place.
; Also, Please use .INC files to keep the size of this thing to a minimum.
; Drivers and interrupt handlers should be kept in drivers.asm 
; ( interrupt handlers and other I/O related assembly routines )
; and handlers.c ( for "C" high level drivers )
;
;
;***********************************************************************
;
;
;	Called from Processor reset instruction located at FFFF0H
;
; This initialization code performs these steps:
; 1)   	Initialize the memory management registers internal to the 80188
; 2)   	Initializes IVT vectors for VRTX32 and RTscope code and 
;       their configuration table pointers.
;       The UMAC 6000 library interface ( located on the kernal rom ) 
;       INT vector is also setup here. ( not at present )
; 3)   	Initializes the board peripherals (by calling boardinit -- 
;       from the file boardini.asm). ( now in-line with this code )
; 4)   	Calls VRTX_INIT and DB_INIT, DB_GO ( if present in rom socket 3)
;       And dip switch 8 is in the on position
; 5)   	Creates the first VRTX32 task and queues for serial I/O.
; 6)   	Hands control to VRTX32 via a call to VRTX_GO 
; 	The last two steps will be executed after the user issues
; 	the go command to RTscope if present.
;
; Note that interrupts are disabled until after
; the call to VRTX_GO (ie the first task runs).
; *****************************************************************************

; VRTX related equates

include	vrtxvisi.inc 		; VRTX32 system call equates
include	rtscvisi.inc 		; RTscope system call equates
include	vectors.inc  		; IVT vector usage
include	ram.loc      		; Memory map

; Include files containing chip-related equates

include	80188.inc 	; PROC  - Processor internal registers 
include 8259.inc  	; PIC   - programmable interrupt controller	
include 8254.inc  	; PIT   - Programmable interval timer
include 8251.inc  	; SIO   - Serial I/O chip, COM2
include 88681.inc 	; DUART - Dual UART Serial I/O Com 0-1
include 7210.inc  	; GPIB  - IEEE 488 Bus controller chip
include 8255.inc  	; PIO   - Parallel I/O chip, 5B module select
include	6242.inc  	; TOD   - Time of day / date clock
include	ad574.inc 	; ATOD  - Analog to digital converter 


; *****************************************************************************
; Choose the memory model by setting the appropriate label to 1.
; You are in for a world of pain if you choose any other then LARGE
; *****************************************************************************
; You may use this start-up code for any memory model ( residual lies ).
SMALL	EQU	0	; 1 => small model
COMPACT	EQU	0	; 1 => compact model
MEDIUM	EQU	0	; 1 => medium model
LARGE	EQU	1	; 1 => large model, default setting
HUGE	EQU	0	; 1 => huge model

; *****************************************************************************
; Choose the target CPU ( for this system, forever a 80188 )
; CPU86 EQU 1 IF target CPU is 8086 or 8088.
; CPU86 EQU 0 IF target CPU is 80186 or 80188.
; *****************************************************************************
CPU86 	EQU	0	; Default setting is 1.

; *****************************************************************************
; Indicate if program is to be loaded into debugger for testing.
; DEBUG EQU 1 if program is to be loaded into target RAM for debugging.
; DEBUG EQU 0 if program is to be burned into eprom. ( always and forever )
; *****************************************************************************
DEBUG  	EQU	0	; Default setting is 0.

; *****************************************************************************
; Specify startup stack size.
; *****************************************************************************
STACK_SIZE	EQU	1000H ; Reserve 4K word of stack. ( VRTX re-allocates ) 

; *****************************************************************************
; Place EXTRN statements for interrupt handling routines outside
; of all SEGMENT/ENDS pairs.
; *****************************************************************************
; For example, suppose you have an interrupt handling routine written in C 
; with the function name int_hdlr().
; In order for you to reference the routine in this file, you should declare
; _int_hdlr as an external reference (note that the C compiler prefixes an
; underscore character to the function name).  The declaration should be 
; placed outside of all SEGMENT/ENDS pairs as follows:
;	EXTRN _int_hdlr:FAR
; Refer to the sample code below that initializes the interrupt vector table.
;
; *****************************************************************************
; For embedded system applications, your application is burned into one
; or more eprom.  In order to boot your system at power-up or reboot at
; hardware reset, you must place an opcode equivalent to a far jump 
; instruction at absolute address FFFF0H.  The CPU will execute
; this instruction upon a hardware reset or power-up.  The instruction 
; jumps to the system initialization routine.  This piece of code is called
; bootstrap code.
; 
; There are two ways to include the bootstrap code in your application:
;
; (1) Specify the BOOTSTRAP control in the XLOC86 locator command line,
; such as:
; xloc86 proj.lnk to proj.abs bootstrap noinitcode
;
; If you look at the locator's map file (main.mp2 ), an UNNAME segment
; is generated by the locator at address 0FFFF0H which contains the 
; bootstrap code.  The bootstrap code is equivalent to a far jump 
; instruction to the label START.
;
; or 
;
; (2) Specify an absolute segment in this source file, such as:
; BOOTSTRAP SEGMENT AT 0FFFFH 
;	JMP FAR PTR START
; BOOTSTRAP ENDS
;
; NOTE: 
;	The bootstrap code is not needed when you are debugging with a 
; 	debugger, such as SoftProbe II/TX target debugger or an in-circuit
;	emulator.  You add this code when you are ready to burn eproms.
;
; *****************************************************************************
;
;
; The primary function of the start-up code is to set up the run-time 
; environment before passing control to C function main().
; The start-up code performs the following functions:
; 1) Initialize hardware and check RAM.
; 2) Skip step 3 if a warm start condition ( power fail )
; 3) Copy initializers from ROM to RAM to setup initialized program variables 
;    to proper initial values.
; 4) Zero all uninitialized program variables.
; 5) Initialize interrupt vector table, if necessary.
; 6) Setup data segment.
; 7) Setup stack segment.
; 8) Pass control to C function main().
;
; This assembly file is called startup.asm.  You should use the Microsoft MASM
; assembler, version 4 and up.  For example,
;   	masm /Mx startup,startup,startup,nul
; The /Mx option is needed to preserve lower-case in public and external names.
;
	PUBLIC  __acrtused	
       __acrtused	EQU	1	
; The symbol __acrtused has to be in lower-case.  Starting from version 4,
; when the Microsoft C optimizing compiler compiles a C file, it places an
; external reference to this symbol in the object file.  The public definition
; of __acrtused is contained in an object module called crt0.  This module is
; placed in the Microsoft C run-time library file.  This module contains the
; start-up code for the DOS environment.  So when you link your C object files
; with the run-time library file, the linker will extract the start-up object
; module from the run-time library file to satisfy the external references.
; As a result, the start-up code for DOS environment will be included in the 
; linker output.
; If you do not make use of any function supplied in the run-time library
; file, you do not link with the library file at all.  Then you have to
; include a public definition of __acrtused in this file to resolve all the
; external references in the C object files.
; Even though you are building an application for an embedded environment,
; sometimes you may want to link with the run-time library file.  The reason
; is that the run-time library file contains both DOS-dependent functions, 
; such as printf(), and DOS-independent functions, such as strcpy().  If you
; want to make use of certain DOS-independent functions that are contained in
; the run-time library file, you would link with the library file.  If the
; link map shows that the linked module contains the crt0 module, you know 
; that you have linked in some DOS-dependent functions from the run-time 
; library file.
; Make sure you specify this start-up file as the first object file
; in the linker command line, then the other object files and place the
; modified combined run-time library file as the last file.  
; The combined run-time library is processed by the utility cv2omf to 
; produce a modified combined library file in OMF format.  
; Supposed the combined library file llibce.lib is processed by cv2omf
; to generate a library file called llibce.ssi.  The following
; shows a typical linker command line:
;	xlink86 startup.obj,main.obj,util.obj,llibce.ssi to proj.lnk
;
; The following memory map shows a typical run-time environment of an embedded
; application developed using the Microsoft C optimizing compiler.  
; It will help you understand the start-up code presented in this file.
; The naming convention of class names presented here conforms with the 
; Microsoft C optimizing compiler, version 4 and up.  The names enclosed in
; single quotes are class names of segments.
;
;  High address
;  -	    ----------------
;  |	    |              |
;  | FFFF:0 ---------------- <-- Bootstrap code 
;  |	    :              :
;  |	    ---------------- <-- 
;  |	    | [FAR_DATA]   |  ^  This area of ROM contains initializers that 
;  |	    ----------------  |  are used by start-up routine to initialize 
;  |	    | [CONST]      |  |  segments with these class names in RAM at 
;  |	    ----------------  |  power-up.
;  |	    | [DATA]       |  |  (The INITDATA control causes the PROM86 v5.2
;  R 	    ----------------  |  utility to place initializers between address
;  O	    | [DATA_BEG]   |  v  labels _bdata and _edata and between _bfdata
;  M	    ---------------- <-- and _efdata in this area of ROM)
;  |	    | 'CODE_END'   | <---- This class contains only one segment of zero
;  | _etext ----------------      length. Initializers are located at _etext.
;  |	    | 'CODE'       | <-- Text segments with class name CODE.
;  | _start ----------------    
;  - START  :              :
;     	    :              :
;  - 	    :              :
;  |	    ---------------- <---- End of DGROUP (size of DGROUP <= 64K bytes)
;  |	    | 'STACK'      | <-- This class contains the stack.
;  |	    ----------------
;  |	    | 'BSS_END'    | 
;  | _end   ----------------
;  |	    | 'BSS'        | <-- This class contains uninitialized data.
;  |	    ---------------- 
;  |	    | 'DATA_END'   | 
;  | _edata ---------------- <----
;  |	    | 'CONST'      |  ^ These three classes of segments are to be 
;  R	    ----------------  |  initialized with initializers in ROM 
;  A	    | 'DATA'       |  |  by start-up routine at power-up.
;  M	    ----------------  |  
;  |	    | 'DATA_BEG'   |  v
;  | _bdata ---------------- <---- Start of DGROUP
;  |	    |'HUGE_BSS_END'| 
;  | _ehbss ----------------
;  |	    | 'HUGE_BSS'   | <-- This class contains uninitialized data.
;  | 	    ----------------
;  |	    |'HUGE_BSS_BEG'| 
;  | _bhbss ----------------
;  |	    | 'FAR_BSS_END'| 
;  | _efbss ----------------
;  |	    | 'FAR_BSS'    | <-- This class contains uninitialized data.
;  |	    ----------------
;  |	    | 'FAR_BSS_BEG'| 
;  | _bfbss ----------------
;  |	    |'FAR_DATA_END'| 
;  | _efdata----------------
;  |	    | 'FAR_DATA'   | <-- This class contains initialized data.
;  |	    ----------------
;  |	    |'FAR_DATA_BEG'| 
;  | _bfdata----------------
;  | 	    :              :
;  |	    ----------------
;  |	    |              | <-- The interrupt vector table should be 
;  -	0:0 ----------------     initialized by start-up routine at power-up.
;  Low address
;
; NOTE: 
; 	It is important to maintain the order of SEGMENTS/ENDS pairs as shown
;	below.
;
;	You can find out what segments are generated in the object file by the 
;       C compiler by linking the object file by itself with linker XLINK86.
;	The map file generated by the linker will show you all the segments
;	in the object file. For example, if the object file is myprog.obj, 
;	enter the following command: 
;		xlink86 myprog.obj to myprog.lnk 
;	The linker will generate a relocatable object file called myprog.lnk 
;	and a map file called myprog.mp1.  The map file shows a segment map.
;
;	Text segments all have class name CODE.  They contain program code
;	which is machine instructions generated by the compiler.
;
;	Data segments with class names DATA_BEG, DATA, CONST, BSS and STACK
;	belong to a group named DGROUP.  Since these segments belong to
;	a group, it follows that the total memory space occupied by them
;	cannot exceed 64K bytes.
;
;	The object files may contain data segments with class names
;	FAR_DATA, FAR_BSS and HUGE_BSS.  
;	These classes of segments are generated by the Microsoft C 
;	optimizing compiler to support 'far' and 'huge' data objects.
;	Check your C manual for details.
;
;	Data segments with class names FAR_BSS and HUGE_BSS contain 
;	'far' and 'huge' uninitialized data, respectively. These segments 
;	do not belong to any group.  They should be located before
;	the group DGROUP in the RAM space of your target system.  The
;	advantage of locating these segments before DGROUP is that you may
;	use the memory space from the end of STACK segment to the end of 
;	RAM as heap to implement your own memory allocation scheme.
;
;	For 'huge' data objects, multiple segments may be generated by the 
;	C compiler to hold a single data object that is greater than 64K 
;	bytes in size.  These segments must be located together in proper 
;	order.  
;
;	Data segments with class name FAR_DATA contain 'far' and 'huge'
;	initialized data.  They should also be located before the group 
;	DGROUP in the RAM space of your target system.  
;
;	When you prepare data file for programming eprom, the initializers 
;	for segments with class names DATA_BEG, DATA, CONST and FAR_DATA 
; 	have to be placed in ROM addresses behind the CODE_END class.
;	The INITDATA control of the PROM86 v5.2 utility performs this 
;	operation for you.  At power-up, the start-up routine will copy these 
;	initializers from ROM to initialize the appropriate variables in RAM.
;
;	In order to make use of the INITDATA control of PROM86 v5.2, you 
;	must preserve the following public labels in this start-up file:
;	_bfdata - beginning of initializers in FAR_DATA class
;	_efdata - end of initializers in FAR_DATA class
;	_bdata	- beginning of initializers in DGROUP group
;	_edata  - end of initializers in DGROUP group
;	_etext  - end of code
;
;	In addition to the above labels, the routine in this start-up file
;	uses the following public labels:
;	_end	- end of uninitialized data in BSS class
;	_bfbss	- beginning of uninitialized data in FAR_BSS class
;	_efbss	- end of uninitialized data in FAR_BSS class
;	_bhbss	- beginning of uninitialized data in HUGE_BSS class
;	_ehbss	- end of uninitialized data in HUGE_BSS class

BEGFDATA SEGMENT PARA PUBLIC 'FAR_DATA_BEG'
	PUBLIC _bfdata
_bfdata LABEL BYTE	; This label marks the beginning of initialized data
			; in FAR_DATA class.
BEGFDATA ENDS
;
FAR_DATA_START SEGMENT PARA PUBLIC 'FAR_DATA'
FAR_DATA_START ENDS
; By default, the XLOC86 locator places segments with the
; same class name together.
; The purpose of the FAR_DATA_START segment is to cause the locator
; to locate all segments with class name FAR_DATA that contain
; initialized variables between the BEGFDATA and ENDFDATA segments.
ENDFDATA SEGMENT PARA PUBLIC 'FAR_DATA_END'
	PUBLIC _efdata
_efdata LABEL BYTE	; This label marks the end of initialized data
			; in FAR_DATA class.
ENDFDATA ENDS

BEGFBSS SEGMENT PARA PUBLIC 'FAR_BSS_BEG'
	PUBLIC _bfbss
_bfbss LABEL BYTE	; This label marks the beginning of uninitialized 
			; data in FAR_BSS class.
BEGFBSS ENDS
;
FAR_BSS_START SEGMENT PARA PUBLIC 'FAR_BSS'
FAR_BSS_START ENDS
; By default, the XLOC86 locator places segments with the same class name 
; together.
; The purpose of the FAR_BSS_START segment is to cause the locator to locate
; all segments with class name FAR_BSS between the BEGFBSS and ENDFBSS 
; segments.
; Segments with class name FAR_BSS contain uninitialized variables.
ENDFBSS SEGMENT PARA PUBLIC 'FAR_BSS_END'
	PUBLIC _efbss
_efbss LABEL BYTE	; This label marks the end of uninitialized data
			; in FAR_BSS class.
ENDFBSS ENDS

BEGHBSS SEGMENT PARA PUBLIC 'HUGE_BSS_BEG'
	PUBLIC _bhbss
_bhbss LABEL BYTE	; This label marks the beginning of uninitialized 
			; data in HUGE_BSS class.
BEGHBSS ENDS
HUGE_BSS_START SEGMENT PARA PUBLIC 'HUGE_BSS'
HUGE_BSS_START ENDS
; By default, the XLOC86 locator places segments with the same class name 
; together.
; The purpose of the HUGE_BSS_START segment is to cause the locator to locate 
; all segments with class name HUGE_BSS between the BEGHBSS and ENDHBSS 
; segments.
; Segments with class name HUGE_BSS contain uninitialized variables.
ENDHBSS SEGMENT PARA PUBLIC 'HUGE_BSS_END'
	PUBLIC _ehbss
_ehbss LABEL BYTE	; This label marks the end of uninitialized data
			; in HUGE_BSS class.
ENDHBSS ENDS

DGROUP GROUP NULL,_DATA,CONST,ENDDATA,_BSS,ENDBSS,STACK

NULL SEGMENT PARA PUBLIC 'DATA_BEG'
; This segment contains 8 bytes of zeros.  If a (DS:0) null pointer assignment
; occurs, these byte locations will be overwritten.  You may implement your 
; own routine to check for null pointer assignment.
	PUBLIC _bdata  	; This label marks the beginning of initialized data.
_bdata	LABEL BYTE
	DB 8 DUP (0)
NULL ENDS

_DATA SEGMENT WORD PUBLIC 'DATA'
; Segment with class name DATA contains initialized variables.
_DATA ENDS

CONST SEGMENT WORD PUBLIC 'CONST'
; Segment with class name CONST contains constants.
CONST ENDS

ENDDATA SEGMENT PARA PUBLIC 'DATA_END'
	PUBLIC _edata
_edata	LABEL BYTE	; This label marks the end of initialized data.
ENDDATA ENDS

_BSS	SEGMENT WORD PUBLIC 'BSS'
; Segment with class name BSS contains uninitialized variables.
_BSS	ENDS

ENDBSS	SEGMENT WORD PUBLIC 'BSS_END'
	PUBLIC _end
_end	LABEL BYTE	; This label marks the end of uninitialized data.
ENDBSS	ENDS

STACK	SEGMENT PARA STACK 'STACK'
	DW STACK_SIZE DUP (?)
stack_top LABEL WORD
STACK	ENDS

	EXTRN	_main:FAR	;C main()
STARTUP_TEXT SEGMENT WORD PUBLIC 'CODE'
ASSUME  CS:STARTUP_TEXT

FAR_DATA_START SEGMENT PARA PUBLIC 'FAR_DATA'
        EXTRN _pwr_fail:WORD
FAR_DATA_START ENDS

	ASSUME DS:DGROUP, SS:DGROUP
	PUBLIC _start
_start:

; *****************************************************************************
; Hardware initialization and RAM check 
; *****************************************************************************


;***************************************************************
;
; Process control initialization - turn off all 5B outputs
;
;***************************************************************
;
        MOV     AX,0            ; SET ALL 5B PORTS ( OFF )
        OUT     DIO_CONFIG,AL   ; SET ALL PORTS FOR INPUT
        OUT     DIO_PORT0,AX    ; CLEAR PORT 0 / 1 ( PREVENT GLITCHES )
        OUT     DIO_PORT2,AX    ; CLEAR PORT 2 / 3
        OUT     DIO_PORT4,AX    ; CLEAR PORT 4 / 5

; Setup data and stack segment here

	MOV AX,DGROUP	     
	MOV DS,AX	     ; Setup data segment
	ASSUME DS:DGROUP
	MOV SS,AX	     ; Setup stack pointer
	MOV SP,OFFSET DGROUP:stack_top
	ASSUME SS:DGROUP


;***************************************************************
;
; initialize interrupt controllers (slave and master) - 8259A
;	(see 8259.inc for equate definitions)
;
;***************************************************************
;
	MOV	al, PIC_S_ICW1	  ; slave first
	OUT	PIC_S_STATUS, al	
	MOV	al, PIC_S_ICW2
	OUT	PIC_S_MASK, al
	MOV	al, PIC_S_ICW3
	OUT	PIC_S_MASK, al
	MOV	al, PIC_S_ICW4
	OUT	PIC_S_MASK, al

	MOV	al, PIC_S_OCW1
	OUT	PIC_S_MASK, al	  ; enable interrupts on slave

	MOV	ax, PIC_M_ICW1	  ; master initialization/programming
	MOV	dx,PIC_M_STATUS
	OUT	dx,al
	MOV	dx,PIC_M_MASK
	MOV	ax, PIC_M_ICW2
	OUT	dx,al
	MOV	al, PIC_M_ICW3
	OUT	dx,al
	MOV	al, PIC_M_ICW4
	OUT	dx,al

	MOV	al,PIC_M_OCW1	  ; enable rtc, uart and slave PIC ints
	OUT	dx,al


; *****************************************************************************
; Initialize the interrupt vector table here                 
; *****************************************************************************
; Interrupt types 0 to 4 are dedicated internal interrupts.
; Type 0 - Divide-error
; Type 1 - Single-step
; Type 2 - Non-maskable interrupt ( POWER FAIL )
; Type 3 - 1-byte INT instruction or Breakpoint ( used by rtscope )
; Type 4 - Overflow ( what to do with this ?? )
; Interrupt types 5 to 31 are reserved 80188 internal interrupts.
; Interrupt types 32 to 255 are available for use.
; Interrupt types 128 thru 131 are used for VRTX and RTSCOPE
;
; initialize IVT vectors to point to the VRTX32 and RTSCOPE code

; Point to Interrupt Vector Table with ES

   	XOR bx,bx
   	MOV es,bx   ; clear ES pointer
   	MOV ds,bx   ; clear DS pointer

; code space vectors

   	MOV   bx,VRTX_vector*4
   	MOV   WORD PTR ds:[bx],OFFSET link_vrtxcode    
   	MOV   WORD PTR ds:[bx+2],SEG link_vrtxcode  	; VRTX_seg     

   	MOV   bx,RTSC_vector*4
   	MOV   WORD PTR ds:[bx],10h
   	MOV   WORD PTR ds:[bx+2],0F000h	; fixed RTSCOPE_seg

;   	MOV   bx,cmd_decode_vector*4
;   	MOV   WORD PTR ds:[bx],OFFSET command_decoder
;   	MOV   WORD PTR ds:[bx+2],SEG command_decoder

; configuration table pointers

	MOV   bx,RCFG_vector*4 
	MOV   WORD PTR ds:[bx],OFFSET rtscope_config_table ; ofs of conf tbl
	MOV   WORD PTR ds:[bx+2],SEG rtscope_config_table

	MOV   bx,VCFG_vector*4 
	MOV   WORD PTR ds:[bx],OFFSET vrtx_config_table
	MOV   WORD PTR ds:[bx+2],SEG vrtx_config_table

;
;***************************************************************
;
; initialize IVT vectors with addresses of ISR's
;
;***************************************************************

; point to the IVT with ES
   	XOR   BX,BX
   	MOV   ES,BX


; NMI	- Power fail interrupt vector - NMI

   	MOV   BX, PWR_FAIL_INT_NUM * 4  ; int number for power fail 
	MOV   WORD PTR ES:[BX],OFFSET PWR_FAIL
   	MOV   WORD PTR ES:[BX+2],SEG PWR_FAIL

; IRQ3	- Duart interrupt vector - Dual uart, parallel I/O

   	MOV   BX,DUART_INT_NUM*4	 ; int number for DUART 
	MOV   WORD PTR ES:[BX],OFFSET duart_int
   	MOV   WORD PTR ES:[BX+2],SEG duart_int

; for uMAC 6000F style scanning, We need to have a routine that processes
; the scan table and updates the structures. ( turn me on! )
; fix the interrupt handler routine in drivers.asm
;
; IR0 - int 40, load ADC ISR vector - analog to digital converter status
;   	MOV   BX,ADC_INT_NUM*4 
;   	MOV   WORD PTR ES:[BX],OFFSET adc_isr
;   	MOV   WORD PTR ES:[BX+2],SEG adc_isr
				 
        IN      AL,PPI_DIPSW      ; GET THE DIP SWITCH
        TEST    al,40h            ; check if rtscope requested
        JZ      no_rtscope_io

; IR1 - COM 2 Receive ISR vector - master for RTSCOPE 

   	MOV     BX,SIO_RX_INT_NUM*4 
   	MOV     WORD PTR ES:[BX],OFFSET rt_sio_rx_isr
   	MOV     WORD PTR ES:[BX+2],SEG rt_sio_rx_isr

; IR6 - COM 2 Transmit isr vector for RTSCOPE 

   	MOV   BX,SIO_TX_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET rt_sio_tx_isr
   	MOV   WORD PTR ES:[BX+2],SEG rt_sio_tx_isr
        jmp     ir1check  

; IR1 - COM 2 Receive ISR vector - master for display ( vrtx vector ) 
no_rtscope_io:

   	MOV     BX,SIO_RX_INT_NUM*4 
   	MOV     WORD PTR ES:[BX],OFFSET sio_rx_isr
   	MOV     WORD PTR ES:[BX+2],SEG sio_rx_isr

; IR6 - COM 2 Transmit isr vector for display

   	MOV   BX,SIO_TX_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET sio_tx_isr
   	MOV   WORD PTR ES:[BX+2],SEG sio_tx_isr

ir1check:

; IR2 - 10 Ms pacer clock ISR ( Tick timer )

   	MOV   BX,PIT2_CLK_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET rtc_isr
   	MOV   WORD PTR ES:[BX+2],SEG rtc_isr

; IR3 - IEEE 488 GPIB interface ISR

;   	MOV   BX,GPIB_INT_NUM*4 
;   	MOV   WORD PTR ES:[BX],OFFSET gpib_isr
;   	MOV   WORD PTR ES:[BX+2],SEG gpib_isr

; IR5 - SPURIOUS isr vector

;	MOV   BX,SPURIOUS_INT_NUM*4 
;   	MOV   WORD PTR ES:[BX],OFFSET spurious_isr
;   	MOV   WORD PTR ES:[BX+2],SEG spurious_isr

; IR6 - SPURIOUS isr vector

;   	MOV   BX,SPURIOUS_INT_NUM*4 
;   	MOV   WORD PTR ES:[BX],OFFSET spurious_isr
;   	MOV   WORD PTR ES:[BX+2],SEG spurious_isr

; IR7 - SPURIOUS isr vector

;   	MOV   BX,SPURIOUS_INT_NUM*4 
;   	MOV   WORD PTR ES:[BX],OFFSET spurious_isr
;   	MOV   WORD PTR ES:[BX+2],SEG spurious_isr


; IR0 - DIO INTR channel 0 isr vector

   	MOV   BX,DIO_0_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET dio_0_isr
   	MOV   WORD PTR ES:[BX+2],SEG dio_0_isr


; IR1 - event 0 isr vector

   	MOV   BX,EVENT_0_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET event_0_isr
   	MOV   WORD PTR ES:[BX+2],SEG event_0_isr

; IR2 - DIO INTR channel 1 isr vector

   	MOV   BX,DIO_1_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET dio_1_isr
   	MOV   WORD PTR ES:[BX+2],SEG dio_1_isr

; IR3 - event 1 isr vector

   	MOV   BX,EVENT_1_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET event_1_isr
   	MOV   WORD PTR ES:[BX+2],SEG event_1_isr

; IR4 - Input freq counter vector

   	MOV   BX,FREQ_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET in_freq_ctr_isr
   	MOV   WORD PTR ES:[BX+2],SEG in_freq_ctr_isr

; IR5 - Timebase counter overflow vector

   	MOV   BX,TBASE_OV_INT_NUM*4 
   	MOV   WORD PTR ES:[BX],OFFSET timebase_ov_isr
   	MOV   WORD PTR ES:[BX+2],SEG timebase_ov_isr

; load USART Timeout or break detect ISR vector

;   	MOV   BX,PIT2_TBRK_INT_NUM*4 
;   	MOV   WORD PTR ES:[BX],OFFSET sio_tbrk_isr
;   	MOV   WORD PTR ES:[BX+2],SEG sio_tbrk_isr


; call VRTX_INIT to initialize VRTX32

	MOV   ax,VRTXFINIT
	INT   VRTX_vector
        CMP   AX,0              ; error code ?
        JE    vrtx_ok
        MOV   AX,10h            ; set error code
        JMP   ERR_DISPLAY

; call DB_INIT to initialize RTscope
vrtx_ok:
        IN    al,PPI_DIPSW	; Dip switch input alias
        TEST  al,40h            ; check if rtscope requested
        JZ    no_rtsc
	MOV   ax,DBFINIT
	INT   RTSC_vector
no_rtsc:


;***************************************************************
;
; initialize real time clock (10 msec RT Clock period) - 8254
;	(see 8254.inc module for equate definitions)
;
; Tick timer clock reference is 1 Mhz on input of counter 1
;
; Baud clock reference is 8 Mhz on port 2 of the 82C54 PIT U49
; Counter is 16 Bits Running in mode 3 ( square wave mode )
; The baud rate divider is set to  /1 with the clock generator 
; set to 833 / 341H which gives us 9600 Baud, If the /16 or /64 is
; set on the UART, you will get 600 OR 150 Baud. Not really usefull.
;
;***************************************************************
;
;
; define control register setup for PIT2 counter 1, Tick timer
;
; setup for mode 2
;
	MOV	al, PIT2_C1_CTRL_NUM
	OUT	PIT2_CTRL, al
	MOV	ax, PIT2_C1_100Hz_LSB
	OUT	PIT2_DATA_1, al
	MOV	ax, PIT2_C1_100Hz_MSB
	OUT	PIT2_DATA_1, al

;
; setup for PIT2 Counter 2, Baud rate generator
;
	MOV	al, PIT2_C2_CTRL_NUM		
	OUT	PIT2_CTRL, al
	MOV	ax, PIT2_C2_9600_LSB ; Least siginificant bit for 9600 Baud
	OUT	PIT2_DATA_2, al
	MOV	ax, PIT2_C2_9600_MSB ; Most siginificant bit for 9600 Baud
	OUT	PIT2_DATA_2, al

;
; setup for PIT2 Counter 2, ADC pacer clock running at 1 Khz
; The pacer clock is set for mode 4 ( software trigger mode ) and a count
; of 1 ( ONE ) is loaded into the register. The counter will issue a convert
; command to the analog to digital converter. Since it only takes 35 uS to
; complete a conversion, it is more efficent to poll the status line
; of the converter. A interrupt is available and will be used later with
; a intellegent interface routine much like the uMAC 6000f scanning routines.
;
;
	MOV	al, PIT1_C2_CTRL_NUM    
	OUT	PIT1_CTRL,al

; Setup the event counters, PIT2 counters 0 and 1 in mode 0 ( counter mode )
; The event counters are operated in mode 0  ( interrupt on terminal count )
; since the counters are 16 bits wide, the counters generate a interrupt
; which increments the global variables 

; Setup event counters, PIT 2 counter 0 for mode 0
;        
	MOV	al,PIT1_C0_CTRL_NUM
	OUT	PIT1_CTRL,al
        
; Setup event counters, PIT 2 counter 1  for mode 0
;
	MOV	al,PIT1_C1_CTRL_NUM
	OUT	PIT1_CTRL,al
        
;***************************************************************
;
; Initialize/program the 8255 PIAs ( parallel interface adaptor 
;       (see 8255.inc file for equate definitions)
;
; for analog ( 5b ) mux control, dip switch, leds and analog 
; control registers.
;
;***************************************************************

;       Dip switches, leds and analog control
;
        MOV     AL,PPI_ANLG_CTRL_NUM	; Set A-C for output, B input 
        OUT     PPI_ANLG_CTRL,AL   

;       5B mux select ( one of N only please )

        MOV     AL,PPI_5B_CTRL_NUM   	; Set 5B ports for OUTPUT, Mode 0
        OUT     PPI_5B_CTRL,AL
        MOV     AL,0FFh
        OUT     PPI_5B_A,AL             ; TURN OFF ALL 5b MODULES
        OUT     PPI_5B_B,AL        
        OUT     PPI_5B_C,AL        
;
;***************************************************************
;
; Initialize/program the 8251 USART
;       (see 8251.inc file for equate definitions)
;
;***************************************************************

;  this code fragment is needed if uart was already initialized

; 	MOV     al,SIO_RESET	  ; reset SIO, go to mode command 
; 	OUT     SIO_CTL,al        ; 
;       MOV     CX,3              ; delay ( >= 6.5us) between
; TAG1: LOOP    TAG1              ; back-to-back USART write

 	MOV     al,SIO_MODE_DEFLT ; set for 1x 8 bits, No parity, 1 stop bit
 	OUT     SIO_CTL,al        ; This output enables command mode
        MOV     CX,3              ; delay ( >= 6.5us) between
TAG2:   LOOP    TAG2              ; back-to-back USART write
 	MOV     al,SIO_CMD_DEFLT  ; set rx/tx and reset error
 	OUT     SIO_CTL,al        ; 

;
;***************************************************************
;
; Initialize/program the 80188 devices and interrupt controller
;       (see 80188.inc file for equate definitions)
;
;***************************************************************
;

	MOV 	ax,INT0_CTRL_NUM	; INT0 priority 7
	MOV 	dx,INT0_INT_CTRL	; INT0 control register
	OUT 	dx,ax
	MOV 	ax,INT1_CTRL_NUM	; INT1 priority 7
	MOV 	dx,INT1_INT_CTRL	; INT1 control register
	OUT 	dx,ax
	MOV 	ax,INT3_CTRL_NUM	; INT3 priority 7
	MOV 	dx,INT3_INT_CTRL	; INT3 control register
	OUT 	dx,ax

		
	MOV 	dx,DMA0_INT_CTRL 	; DMA 0 control register
	MOV 	ax,DMA0_INT_NUM		; DMA 0 control register
	OUT 	dx,ax
	MOV 	dx,DMA1_INT_CTRL	; DMA 1 control register
	MOV 	ax,DMA1_INT_NUM		; DMA 1 control register
	OUT 	dx,ax


	MOV 	ax,TIMER_INT_NUM	; Timer control register value
	MOV 	dx,TIMER_INT_CTRL	; Timer control register
	OUT 	dx,ax

	MOV 	ax,INT_VECT_NUM	; Interrupt vector register @ 00H
	MOV 	dx,INT_VECT_REG	; Interrupt vector register
	OUT 	dx,ax

	MOV 	ax,INT_MASK_NUM	; Interrupt mask register ( no mask )
	MOV 	dx,INT_MASK_REG	; Interrupt mask register
	OUT 	dx,ax

	MOV 	ax,INT_PMSK_NUM	; interrupt priority mask register ( level 0)
	MOV 	dx,INT_PMSK_REG	; interrupt priority mask register
	OUT 	dx,ax


;
;
;***************************************************************
;
; Initialize/program the 88681 DUART
;       see 88681.inc file for equate definitions
;	table driven for ease of programming 
;
;***************************************************************
;

init_duart:
        mov     di,offset duart_init_tbl	; duart initialization table
duart_init_loop:
        mov     dx,DUART_BASE       ; Get base address of duart registers
        mov     al,cs:[di]          ; get data
        test    al,al               ; check if data = 0
        jz      init_duart_exit     ; done.
        add     di,1                ; increment to address
        add     dl,cs:[di]          ; get address
        out     dx,al               ; write control value
        add     di,1                ; increment to next data item
        jmp     duart_init_loop
init_duart_exit:	
;
;       originally, this set the baud rate from the dip switches
;
;       in      al,21H              ; get dip switch  ( 0 - 2 )
;       mov     al,02h              ; set baud for 9600 this test
;       and     ax,07h              ; mask the baud rate for port 0 
;       add     ax,ax               ; *2
;       mov     di,offset duart0_baudrate  ; get baudrate table
;       add     di,ax               ; compute index
;       mov     al,cs:[di]          ; get ACR BIT 7   
;       mov     dx,DUART_ACR        ; set ACR
;       out     dx,al 
;	add     di,1                ; get CSRA value
;       mov     al,cs:[di]          ; 
;       mov     dx,DUART_CSR_A      ; Set CSRA ( clock select )
;       out     dx,al               ; Set CSRA ( clock select )
;
; set baud rate for port 1
;
;       in      al,21H              ; get dip switch
;       mov     al,00h              ; set baud for 9600 this test
;       mov     cl,3                ; get upper bits
;       shr     al,cl               ; 
;       and     ax,07h              ; mask the baud rate for port 1 ( 3 - 5 )
;       mov     di,offset duart1_baudrate  ; get baudrate table
;       add     di,ax               ; compute index
;       mov     al,cs:[di]          ; get CSRB
;       mov     dx,DUART_CSR_B      ; Set CSRB ( clock select )
;       out     dx,al 

; Perform variable initialization.  Initializers are copied from ROM to RAM.
;
; Your program will contain segments with class names DATA_BEG, DATA and CONST
; which contain initialized variables.  Since these variables may be modified
; at run-time, the segments containing them have to be located in RAM space.
; When the main function of your C program takes control, it expects
; all variables in these classes of segments to be initialized.
; For embedded systems, the initializers for these variables have to be placed
; in ROM space which are copied to the segments in RAM space by the start-up
; routine at power-up.
; When you use PROM86 v5.2 utility to prepare an output file for burning an 
; eprom, you need to specify the INITDATA control.  The INITDATA control 
; causes PROM86 v5.2 to place all initializers at address _etext in the 
; output file.  The start-up routine assumes these initializers are placed 
; behind program code in ROM and copy them to RAM at power-up.

PUBLIC _init_begin
_init_begin:
	CLD
;	Transfer Count
	MOV AX,OFFSET DGROUP:_edata     ; Transfer counter
	CMP AX,0
	JZ no_init_data
	MOV CX,AX
; 	Destination
	MOV AX,SEG _bdata
	MOV ES,AX	     ; Destination ES:[DI]
	MOV DI,0	     ; Start of initialized variable area in RAM
; 	Source
	MOV AX,SEG _etext    ; Source DS:[SI]
	MOV DS,AX	     ; Start of initializer storage in ROM
	MOV SI,0
;	Begin BYTE transfer
REP	MOVSB		     ; Begin byte transfer from ROM to RAM

no_init_data:

;   Clear uninitialized data area in DGROUP group 

	MOV CX,OFFSET DGROUP:_end ; End of 'BSS' class in RAM
	MOV DI,OFFSET DGROUP:_edata ; Start of 'BSS' class in RAM
	SUB CX,DI	     ; Size of 'BSS' class in bytes
	JCXZ no_uninit_data
	MOV AX,0	     ; Initialize to 0
REP	STOSB

no_uninit_data:

;   Initialize FAR_DATA data in RAM with initializers stored in ROM   

; 	Transfer Count
	MOV AX,SEG _bfdata
	MOV CX,SEG _efdata
	SUB CX,AX	     ; Compute size of FAR_DATA segments in paragraphs
	JCXZ loopend	     ; No FAR_DATA class
	MOV DX,CX	     ; Saves transfer count in paragraphs
; 	Destination
	MOV ES,AX	     ; Destination ES:[DI]
	MOV DI,0	     ; Start of FAR_DATA class in RAM
; 	Source
	MOV AX,SEG _etext    ; Source DS:[SI]
	MOV DS,AX	     ; Start of FAR_DATA initializer storage in ROM
	MOV SI,OFFSET DGROUP:_edata     ; _edata is paragraph aligned
;	Normalize Source Pointer
	MOV AX,SI	     ; Process base of source pointer
	MOV CL,4
	SHR AX,CL	     ; Divide by 16
	MOV BX,AX
	MOV AX,DS
	ADD AX,BX
	MOV DS,AX	     ; Adjust base of source pointer
	MOV SI,0	     ; Offset of source pointer is zero
	MOV AX,DX	     ; Restore transfer count in paragraphs
loopbegin:
	CMP AX,1000H	     ; More than 64K bytes to transfer?
	JBE lastxfer	     ; No
	MOV CX,8000H	     ; Prepare to transfer 8000H words
	SUB AX,1000H	     ; 
	JMP SHORT xferbegin
lastxfer:
	MOV CL,3
	SHL AX,CL	     ; Number of WORDs = paragraph * 8
	MOV CX,AX	     ; Set up transfer count in terms of WORDs
	MOV AX,0	     ; No more to transfer
xferbegin:
REP	MOVSW		     ; Transfer WORDs from ROM to RAM
	CMP AX,0  	     ; Any more data to transfer?
	JE loopend	     ; No
	; Adjust Source and Destination pointers
	MOV BX,AX	     ; Saves transfer count
	MOV AX,DS
	ADD AX,1000H
	MOV DS,AX
	MOV AX,ES
	ADD AX,1000H
	MOV ES,AX
	MOV SI,0
	MOV DI,0
	MOV AX,BX	     ; Restores transfer count
	JMP loopbegin
loopend:

        IN      AL,PPI_DIPSW      ; GET THE DIP SWITCH
        TEST    al,80h            ; check if warm boot requested
        JNZ     clearfarbss       ; don't clear uninit data area
        JMP     loophend          ; don't clear uninit data area

clearfarbss:
;   Clear uninitialized data area in FAR_BSS class  
; 	Transfer Count
	MOV AX,SEG _bfbss
	MOV CX,SEG _efbss
	SUB CX,AX	     ; Compute size of FAR_BSS segments in paragraphs
	JCXZ loopfend	     ; No FAR_BSS class
; 	Destination
	MOV ES,AX	     ; Destination ES:[DI]
	MOV DI,0	     ; Start of FAR_BSS class in RAM
;	Transfer Count
	MOV AX,CX
loopfbegin:
	CMP AX,1000H	     ; More than 64K bytes to initialize?
	JBE lastfxfer	     ; No
	MOV CX,8000H	     ; Prepare to transfer 8000H words
	SUB AX,1000H	     ; 
	MOV BX,AX	     ; Saves transfer count
	JMP SHORT xferfbegin
lastfxfer:
	MOV CL,3
	SHL AX,CL	     ; Number of WORDs = paragraph * 8
	MOV CX,AX	     ; Set up transfer count in terms of WORDs
	MOV AX,0	     ; No more to transfer
	MOV BX,AX	     ; Saves transfer count
xferfbegin:
	MOV AX,0
REP	STOSW		     ; Initialize WORDs to zero
	MOV AX,BX	     ; Restore transfer count
	CMP AX,0  	     ; Any more data to transfer?
	JE loopfend	     ; No
	; Adjust Destination pointers
	MOV AX,ES
	ADD AX,1000H
	MOV ES,AX
	MOV DI,0
	MOV AX,BX	     ; Restore transfer count
	JMP loopfbegin
loopfend:

;   Clear uninitialized data area in HUGE_BSS class  
; 	Transfer Count
	MOV AX,SEG _bhbss
	MOV CX,SEG _ehbss
	SUB CX,AX	     ; Compute size of HUGE_BSS segments in paragraphs
	JCXZ loophend	     ; No HUGE_BSS class
; 	Destination
	MOV ES,AX	     ; Destination ES:[DI]
	MOV DI,0	     ; Start of HUGE_BSS class in RAM
;	Transfer Count
	MOV AX,CX
loophbegin:
	CMP AX,1000H	     ; More than 64K bytes to initialize?
	JBE lasthxfer	     ; No
	MOV CX,8000H	     ; Prepare to transfer 8000H words
	SUB AX,1000H	     ; 
	MOV BX,AX	     ; Saves transfer count
	JMP SHORT xferhbegin
lasthxfer:
	MOV CL,3
	SHL AX,CL	     ; Number of WORDs = paragraph * 8
	MOV CX,AX	     ; Set up transfer count in terms of WORDs
	MOV AX,0	     ; No more to transfer
	MOV BX,AX	     ; Saves transfer count
xferhbegin:
	MOV AX,0
REP	STOSW		     ; Initialize WORDs to zero
	MOV AX,BX	     ; Restore transfer count
	CMP AX,0  	     ; Any more data to transfer?
	JE loophend	     ; No
	; Adjust Destination pointers
	MOV AX,ES
	ADD AX,1000H
	MOV ES,AX
	MOV DI,0
	MOV AX,BX	     ; Restore transfer count
	JMP loophbegin
loophend:
	PUBLIC _init_done
_init_done:
INIT_DONE LABEL BYTE	     ; Address label for Intel I2ICE

; create the queue for touchpanel input port #0 ( port B )

;        call  DREGS
   	MOV   DI,duartA_qid    	; queue id
   	MOV   DX,10h            ; queue length   ( a small one )
   	MOV   ax,SCFQCREATE
   	INT   VRTX_vector
;        call  DREGS

; create the queue for SCTOPC ( supervisor comms ) input port #1 ( port A )

   	MOV   DI,duartB_qid    	; queue id
   	MOV   DX,duart_qlen     ; queue length
   	MOV   ax,SCFQCREATE
   	INT   VRTX_vector
;        call  DREGS

; create the queue for flat panel display input port #2 

   	MOV   DI,sio_qid    	; queue id
   	MOV   DX,sio_qlen     ; queue length
   	MOV   ax,SCFQCREATE
   	INT   VRTX_vector
;        call  DREGS

; create the first task (main, in file task.c)

   	MOV   bx,seg _main
   	MOV   es,bx             ; new task's code selector
   	MOV   bx,offset _main   ; new task's offset
   	MOV   CL,60             ; new task's ID
   	MOV   CH,1              ; new task's priority ( big priority )
   	MOV   ax,SCFTCREATE
;        call  DREGS
   	INT   VRTX_vector       ; call VRTX
;        call  DREGS


; call DB_GO to start RTscope execution if dip switch 7 ( 80 bit ) is off
        IN    al,PPI_DIPSW	; Dip switch input alias
        TEST  al,40h            ; check if rtscope requested
        JZ    no_rtscope
	MOV   ax,DBFGO
	INT   RTSC_vector
;        call  DREGS

no_rtscope:

; Control will be returned here from RTscope only
; after tasking mode has been entered.
;        call  DREGS
        STI 			; enable interrupts


; call VRTX_GO to begin multitasking

   	MOV   ax,VRTXFGO
   	INT   VRTX_vector       ; call VRTX
        MOV   AL,080H           ; Error - vrtx call failed
ERR_DISPLAY:
        OUT     022h,AL         ; display error code
PWR_FAIL:

        MOV     CX,-1           ; power fail flag true
        MOV     AX,SEG _pwr_fail
        MOV     DS,AX           ; set segment to access
        MOV     DI,offset _pwr_fail
        MOV     DS:[DI],cx

        MOV     AX,0            ; SET ALL 5B PORTS ( OFF )
        OUT     DIO_CONFIG,AL   ; SET ALL PORTS FOR INPUT
        OUT     DIO_PORT0,AX    ; CLEAR PORT 0 / 1 ( PREVENT GLITCHES )
        OUT     DIO_PORT2,AX    ; CLEAR PORT 2 / 3
        OUT     DIO_PORT4,AX    ; CLEAR PORT 4 / 5
        HLT                     ; never returns, it better not!

;*********************************************
; 
;       Diagnostic routines, dump registers 
;       using the output drivers included
;       with the system
; 
;*********************************************
DREGS:
        PUSH    AX
        PUSH    BX
        PUSH    CX
        PUSH    DX
        PUSH    DI
        PUSH    SI
        PUSH    SS
        PUSH    DS
        push    ax
        mov     al,ah
        call    display_hex     
        pop     ax
        call    display_hex     
        call    putspace
        mov     al,bh
        call    display_hex
        mov     al,bl
        call    display_hex
        call    putspace
        mov     al,ch
        call    display_hex
        mov     al,cl
        call    display_hex
        call    putspace
        mov     al,dh
        call    display_hex
        mov     al,dl
        call    display_hex
        call    putspace
        mov     ax,ss
        push    ax
        mov     al,ah
        call    display_hex     
        pop     ax
        call    display_hex     
        call    putspace
        mov     ax,ds
        push    ax
        mov     al,ah
        call    display_hex     
        pop     ax
        call    display_hex     
        POP     DS
        POP     SS
        POP     SI
        POP     DI
        POP     DX
        POP     CX
        POP     BX
        mov     ax,0dh
        call    putchar
        mov     al,0ah
        call    putchar
        pop     AX
        ret

putspace:
        push    ax
        mov     al,020h
        call    putchar
        pop     ax
        ret

display_hex:            ; display hex  ( Al contains value to display )
	PUSH    ax
	PUSH    bx
	PUSH    cx
	PUSH    dx
	PUSH    si
	MOV     si,offset hex_tbl	; get the offset
	MOV     dx,ax		; save byte 
	MOV     bx,ax		; save byte 
	MOV     cl,4
	SHR     bl,cl		; get high nibble
	AND     bx,0Fh		; mask high
	MOV     al,cs:[bx][si]	; get ascii character
	CALL    putchar	
        MOV     bx,dx               ; get saved byte
	AND     bx,0Fh		; mask low
	MOV     al,cs:[bx][si] 	; get ascii character
	CALL    putchar	
	POP     si
	POP     dx
	POP     cx
	POP     bx
	POP     ax
	RET	

put_crlf:
	PUSH    ax
	MOV     al,0dh  	; and a cr and lf
	CALL    putchar
	MOV     al,0ah
	CALL    putchar
	POP     ax
	RET

hex_tbl:
        DB '0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'

        
putchar:
	PUSH    ax
        OUT     22h,al          ; show status
txrtry:
	IN      al,SIO_CTL	; check txrdy flag   
	AND     al,SIO_TX_RDY
	JZ      txrtry
	POP     ax
	OUT     SIO_DATA,al
	RET

pgetc_check:
   	IN    	al,SIO_CTL          	; is channel C RxRDY bit set?
   	AND   	ax,SIO_RX_RDY
   	JZ    	pgetc_check         	; no, then nothing to get
        call    display_hex             ; SHOW STATUS	
   	IN    	al,SIO_DATA         	; get character
   	AND   	ax,7FH               	; strip off the high (parity) bit
        call    putchar                 ; diagnostic for rx error
        CALL    put_crlf                ; CRLF FOR DISPLAY
   	JMP   	pgetc_check           	; get another character
	

;***************************************************************
;
;	DUART initial values
;
; X1/CLK input frequency is 8 Mhz
;
;***************************************************************
;
duart_init_tbl:		; duart initialization table
;	   data adr - adr is offset from DUART base address
;	   ---- ---
	DB 010h,02h  ; reset mr1 pointer, disable rx/tx 
        DB 013h,00h  ; mode 1, no rst, irqrx, char, No Par, 8 bits  
   	DB 007h,00h  ; no rts / cts, 1 stop bit ) 
	DB 0BBh,01h  ; 9600 baud port A
	DB 0F0h,04h  ; Setup ACR ( baud rate select )
	DB 015h,02h  ; tx / rx enabled port A
	DB 010h,0Ah  ; reset mr1 pointer 
        DB 013h,08h  ; mode 1, no rst, irqrx, char, No Par, 8 bits  
   	DB 007h,08h  ; no rts / cts, 1 stop bit ) 
	DB 0BBh,09h  ; 9600 baud port B
	DB 015h,0Ah  ; tx / rx enabled port B 
	DB 022h,05h  ; interrupt on rx A/B, TX B for vrtx sc_putc
   	DB 0F0h,0Dh  ; set output for 4-7 = A/B Tx/Rx ready
	DB 00H	     ; end of table marker


; defaults as shown in system internals manual ( analog devices )

;	DB 010h,02h  ; reset receiver 
;	DB 013h,00h  ;
;	DB 007h,00h  ;
;	DB 0BBh,01h  ;
;	DB 010h,0Ah  ;
;	DB 013h,08h  ;
;	DB 037h,08h  ;
;	DB 0BBh,09h  ;
;	DB 0F0h,04h  ;
;	DB 066h,05h  ;
;       DB 050h,0Dh  ;
;	DB 00H	     ; end of table marker

;
duart0_baudrate:
;          ACR BIT 7   CSRA 
;          --------- ---------
        DB 01110000B,11001100B       ; 0 = 38.4K BAUD 
        DB 11110000B,11001100B       ; 1 = 19.2K BAUD 
        DB 01110000B,10111011B       ; 2 =  9600 BAUD 
        DB 01110000B,10011001B       ; 3 =  4800 BAUD 
        DB 01110000B,10001000B       ; 4 =  2400 BAUD 
        DB 01110000B,01100110B       ; 5 =  1200 BAUD 
        DB 01110000B,01000100B       ; 6 =   300 BAUD 

duart1_baudrate:
;            CSRB
;          --------- 
        DB 10111011B	; 6 =  9600 BAUD 
        DB 10011001B	; 5 =  4800 BAUD 
        DB 10001000B	; 4 =  2400 BAUD 
        DB 01100110B	; 3 =  1200 BAUD 
        DB 01010101B	; 2 =   600 BAUD 
        DB 01000100B 	; 1 =   300 BAUD 

include  drivers.asm		; I/O drivers
;include  umacdrvr.asm           ; umac 6000 device support ( old idea )
include  vrtx.asm		; VRTX in DB format ( lets disassemble )
include  config.inc	        ; VRTX32 configuration
include  dbconfig.inc	      	; RTSCOPE configuration

IF SMALL OR COMPACT
_TEXT	ENDS
ENDIF
IF MEDIUM OR LARGE OR HUGE
STARTUP_TEXT	ENDS
ENDIF

C_ETEXT SEGMENT PARA PUBLIC 'CODE_END'

PUBLIC _etext
_etext 	LABEL BYTE	; This label marks the end of program code.

; If you specify the INITDATA control in the PROM86 v5.2 utility, it will
; cause PROM86 v5.2 to place all initializers in ROM starting at this 
; location.  The start-up routine assumes these initializers are placed 
; behind program code in ROM and copy them to RAM at power-up.
C_ETEXT ENDS

;
END
