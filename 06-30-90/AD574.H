/* AD574.inc  --  Analog devices 574 12 Bit analog to digital converter 
  Copyright 1989, Industrial Control Resources
 
 ----------------------------------------------------------------------
  file name:	 AD475.inc
 
  AD475 - 12 Bit analog to digital converter
 
  Board: 		UMAC 6000
 
  Date:		Mar 19, 1990             Jim Davis
 
 
  Addresses for internal registers start at 06H  in the I/O space
  The device is serviced by the interrupt handler ADC_ISR in drivers.asm */
 
 

#define    ADC_DATA 	    0x6     // address of ADC value ( WORD )
#define    ADC_LSB 	    0x6     // address of LSB of ADC value
#define    ADC_MSB 	    0x7     // Address of MSB of ADC value
#define    ADC_MUX 	    0x22    // Analog input mux address
#define    ADC_DIN 	    0x0     // Analog direct input ( mux address )
#define    ADC_FIN 	    0x1     // Analog input ( filtered )
#define    ADC_G64 	    0x2     // Analog input Gain = 64 X
#define    ADC_FG64    	0x3     // Analog input filtered gain = 64X
#define    ADC_5V  	    0x4     // Analog input ( 5 volt supply )
#define    ADC_TEMP    	0x5     // Analog input ( internal temperature )
#define    ADC_DAC 	    0x6     // Aanlog input ( loop back from DAC )
#define    ADC_GND 	    0x7     // Analog input ( Analog Ground )


