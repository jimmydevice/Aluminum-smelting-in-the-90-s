;
; 7210.inc  --  Nec 7210 IEEE 488 GPIB I/O Chip equates
; Copyright 1990, Industrial Control Resources
;
;
;---------------------------------------------------------------------------
; file name:	 7217.inc
;
; NEC 7210 - IEEE 488 interface controller (GPIB)
;
; Board: 		UMAC 6000
;
; Date:		Apr 22, 1990             Jim Davis
;
;---------------------------------------------------------------------------
;
;       Register definitions
;
;       READ
GPIB_DIN        EQU	0300H           ; DATA IN
GPIB_INTS1      EQU	0301H           ; INTERRUPT STATUS 1
GPIB_INTS2      EQU	0302H           ; INTERRUPT STATUS 2
GPIB_SPS        EQU	0303H           ; SERIAL POLL STATUS
GPIB_ADRS       EQU	0304H           ; ADDRESS STATUS
GPIB_CPT        EQU	0305H           ; COMMAND PASS THROUGH
GPIB_ADR0       EQU	0306H           ; ADDRESS 0
GPIB_ADR1       EQU	0307H           ; ADDRESS 1

;       WRITE
GPIB_DOUT       EQU	0300H           ; BYTE OUT
GPIB_INTM1      EQU	0301H           ; INTERRUPT MASK 1
GPIB_INTM2      EQU	0302H           ; INTERRUPT MASK 2
GPIB_SPM        EQU	0303H           ; SERIAL POLL MODE
GPIB_ADRM       EQU	0304H           ; ADDRESS MODE
GPIB_AUXM       EQU	0305H           ; AUXILLARY MODE
GPIB_ADR01      EQU	0306H           ; ADDRRESS 1/0
GPIB_EOS        EQU	0307H           ; END OF STRING
;
;       Auxilary commands
;
GPIB_XIEP       EQU     00H            ; IMMEDIATE EXECUTE
GPIB_XCRS       EQU     02H            ; CHIP RESET
GPIB_XFHS       EQU     03H            ; FINISH HANDSHAKE
GPIB_XTRIG      EQU     04H            ; TRIGGER
GPIB_XSTRL      EQU     0DH            ; SET RETURN TO LOCAL
GPIB_XRRTL      EQU     05H            ; RESET RETURN TO LOCAL
GPIB_XSEOI      EQU     06H            ; SEND EOI
GPIB_XVLD       EQU     0FH            ; VALID
GPIB_XNLVD      EQU     07H            ; NON-VALID
GPIB_XSPPF      EQU     09H            ; SET PARALLEL POLL FLAG
GPIB_XRPPF      EQU     01H            ; RESET PARALLEL POLL FLAG
GPIB_XGTS       EQU     10H            ; GO TO STANDBY
GPIB_XTCA       EQU     11H            ; TAKE CONTROL ASYNC
GPIB_XTCS       EQU     12H            ; TAKE CONTROL SYNC
GPIB_XTCSE      EQU     1AH            ; TAKE CONTROL SYNC ON END
GPIB_NLTN       EQU     13H            ; LISTEN
GPIB_XLTNC      EQU     1BH            ; LISTEN WITH CONTINOUS MODE
GPIB_XLUN       EQU     1CH            ; LOCAL UNLISTEN
GPIB_XEPP       EQU     1DH            ; EXECUTE PARALLEL POLL
GPIB_XFISC      EQU     1EH            ; SET IFC
GPIB_XRIFC      EQU     16H            ; RESET IFC
GPIB_XSREN      EQU     1FH            ; SET REN
GPIB_XXREN      EQU     17H            ; RESET REN
GPIB_XDSC       EQU     14H            ; DISABLE SYSTEM CONTROL


;
;       INTERRUPT STATUS AND MASK BITS
;

GPIB_BDI        EQU     01H            ; DATA INPUT
GPIB_BDO        EQU     02H            ; DATA OUTPUT
GPIB_BERR       EQU     04H            ; ERROR
GPIB_BDEC       EQU     08H            ; DEVICE CLEAR 
GPIB_BEND       EQU     10H            ; END 
GPIB_BDET       EQU     20H            ; DEVICE TRIGGER 
GPIB_BAPT       EQU     40H            ; ADDRESS PASS THROUGH 
GPIB_BCPT       EQU     80H            ; COMMAND PASS THROUGH 
GPIB_BADSC      EQU     01H            ; ADDRESS CHANGE STATUS 
GPIB_BREMC      EQU     02H            ; REMODE CHANGE 
GPIB_BLOKC      EQU     04H            ; LOCKOUT CHANGE 
GPIB_BCO        EQU     08H            ; COMMAND OUTPUT 
GPIB_BDMAI      EQU     10H            ; DMA INPUT 
GPIB_BDMAO      EQU     20H            ; DMA OUTPUT 
GPIB_BSRQI      EQU     40H            ; SERVICE REQUEST INPUT 
GPIB_BINT       EQU     80H            ; INTERRUPT 
GPIB_BMJMN      EQU     01H            ; MAJOR T OR L ADRS/MINOR T OR L ADRS 
GPIB_BTA        EQU     02H            ; TALK ADDRESS 
GPIB_BLA        EQU     04H            ; LISTEN ADDRESS 
GPIB_BTPAS      EQU     08H            ; TALK PRIMARY ADDRESS STATE 
GPIB_BLPAS      EQU     10H            ; LISTEN PRIMARY ADDRESS STATE                
GPIB_BSPMS      EQU     20H            ; SERIAL POLL MODE STATE 
GPIB_BATN       EQU     40H            ; ATTENTION 
GPIB_BCIC       EQU     80H            ; CONTROLLER IN CHARGE 
GPIB_BRQS       EQU     40H            ; REQUEST SERVICE 

;
;       FLAG REGISTER BITS
;
GPIB_BTA_ERR    EQU     01H            ; TALK ADDRESS ERROR
GPIB_BLA_ERR    EQU     02H            ; LISTEN ADDRESS ERROR
GPIB_BSND_MN    EQU     04H            ; MINOR SEND ROUTINE
GPIB_BSND_MJ    EQU     08H            ; MAJOR SEND ROUTINE
GPIB_BRCV_MN    EQU     10H            ; MINOR RECEIVE ROUTINE
GPIB_BRCV_MJ    EQU     20H            ; MAJOR RECEIVE ROUTINE

;
;       GPIB REMOTE MESSAGES
;

GPIB_DCL        EQU     14H             ; DEVICE CLEAR
GPIB_LLO        EQU     11H             ; LOCAL LOCK OUT
GPIB_PPU        EQU     15H             ; LOCAL LOCKOUT
GPIB_SPD        EQU     19H             ; SERIAL POLL DISABLE
GPIB_SPE        EQU     18H             ; SERIAL POLL ENABLE
GPIB_GET        EQU     08H             ; GROUP EXECUTE TRIGGER
GPIB_GTL        EQU     01H             ; GO TO LOCAL
GPIB_PPC        EQU     05H             ; PARALLEL POLL CONFIGURE
GPIB_SDC        EQU     04H             ; SELECTED DEVICE CLEAR
GPIB_TCT        EQU     09H             ; TAKE CONTROL
GPIB_UNL        EQU     3FH             ; UNLISTEN
GPIB_UNT        EQU     5FH             ; UNTALK
GPIB_PPD        EQU     70H             ; PARALLEL POLL DISABLE
;
;
;

