;  AD574.inc  --  Analog devices 574 12 Bit analog to digital converter 
; Copyright 1989, Industrial Control Resources
;
;----------------------------------------------------------------------
; file name:	 AD475.inc
;
; AD475 - 12 Bit analog to digital converter
;
; Board: 		UMAC 6000
;
; Date:		Mar 19, 1990             Jim Davis
;
;
; Addresses for internal registers start at 06H  in the I/O space
; The device is serviced by the interrupt handler ADC_ISR in drivers.asm
;
;

ADC_INT_NUM     EQU     040H    ; interrupt type number ( vector slot )
ADC_LSB         EQU     06H     ; address of LSB of ADC value
ADC_MSB         EQU     07H     ; Address of MSB of ADC value
ADC_MUX         EQU     022H    ; Analog input mux address
ADC_DIN         EQU     00H     ; Analog direct input ( mux address )
ADC_FIN         EQU     01H     ; Analog input ( filtered )
ADC_G64         EQU     02H     ; Analog input Gain = 64 X
ADC_FG64        EQU     03H     ; Analog input filtered gain = 64X
ADC_5V          EQU     04H     ; Analog input ( 5 volt supply )
ADC_TEMP        EQU     05H     ; Analog input ( internal temperature )
ADC_DAC         EQU     06H     ; Aanlog input ( loop back from DAC )
ADC_GND         EQU     07H     ; Analog input ( Analog Ground )

