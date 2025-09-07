;
; 6242.inc  -- OKI 62c42 Time of Day/Date Clock
; Copyright 1990, Industrial Control Resources
;
 
TOD_1_SEC       EQU     00180H	        ; 1 Second BCD register
TOD_10_SEC      EQU     00181H	        ; 10 Second register
TOD_1_MIN       EQU     00182H	        ; 1 Minute register
TOD_10_MIN      EQU     00183H	        ; 10 Minute register
TOD_1_HR        EQU     00184H	        ; 1 Hour register
TOD_10_HR       EQU     00185H	        ; 10 Hour register
TOD_1_DAY       EQU     00186H	        ; 1 Day register
TOD_10_DAY      EQU     00187H	        ; 10 Days register
TOD_1_MTN       EQU     00188H	        ; 1 Month register
TOD_10_MTN      EQU     00189H	        ; 10 Month register
TOD_1_YR        EQU     0019AH	        ; 1 Year register
TOD_10_YR       EQU     0019BH	        ; 10 Year register
TOD_WEEK        EQU     0019CH	        ; Week Register
TOD_CTRL_D      EQU     0019DH	        ; Control register "D"
TOD_CTRL_E      EQU     0019EH	        ; Control register "E"
TOD_CTRL_F      EQU     0019FH	        ; Control register "F"

TOD_D_30_ADJ    EQU     08H		; 30 second adjust bit in D
TOD_D_IRQ       EQU     04H		; IRQ flag
TOD_D_BUSY      EQU     02H		; Busy Bit
TOD_D_HOLD      EQU     01H		; Hold flag

TOD_E_t1        EQU     08H		; Timing STD.P select ( see man )
TOD_E_t0        EQU     04H		; Timing STD.P select
TOD_E_IS        EQU     02H		; Interrupt / std timing STD.P
TOD_E_MASK      EQU     01H		; STD.P Disable if true

TOD_F_TEST      EQU     08H		; Make seconds count at 5.41 Khz
TOD_F_24_12     EQU     04H		; 12 / 24 Hour mode, See Manual
TOD_F_STOP      EQU     02H		; Stop, Inhibit the 8192/ stage
TOD_F_RESET     EQU     01H		; reset, Actually a SYNC input

