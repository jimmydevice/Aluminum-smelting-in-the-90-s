/********************************************************************** 
   8259.inc  --  8259 Interrupt Controller chip equates
 	Copyright 1990, Industrial Control Resources
 
  file name:	 8259.inc
 
  8259A - Priority Interrupt Controller
 
  Board: 		UMAC 6000
 
  Date:		Jan 26, 1990 
 
  Description:   
 		The board contains two PICs in a master-slave
 		configuration. The PICs can be used only in a 
 	 	direct-vectored mode (master PIC generates the
 		interrupt request, when the CPU acknowledges
 		either the master or the slave the PIC puts the isr
 		vector on the bus - depending on the int source.
 
 		Note: It is necessary to send 2 or 3 CLI commands
 		to clear the interrupt. ( 2 for Master and 3 for slave )
 		The controllers are operated in cascaded mode and the 
 		cascade input comes in on INT0 with ACK on INT2/CAS mode.
 
************************************************************************/  


/******************** 
*     addresses     *
********************/ 


#define    PIC_M_STATUS	0x200	// master PIC status address
#define    PIC_M_MASK	    0x201	// master PIC mask address
#define    PIC_S_STATUS	0x030	// slave PIC status address
#define    PIC_S_MASK	    0x031	// slave PIC mask address

/********************************************
*     Interrupt status bits         Master  * 
********************************************/

#define    PIC_INT_ADC	    0x01	// interrupt from analog/digital converter
#define    PIC_INT_RX2	    0x02	// interrupt from UART ( com 2 ) Receive
#define    PIC_INT_RTC	    0x04	// interrupt from PIT 2, counter 2 10 Ms
#define    PIC_INT_488	    0x08    // interrupt from 7210 GPIB controller
#define    PIC_INT_SLAVE	0x10 	// interrupt from slave PIC
#define    PIC_INT_SPARE5  0x20    // Not used, But available
#define    PIC_INT_SPARE6  0x40    // Not used, But available
#define    PIC_INT_SPARE7  0x80    // Not used, But available

/********************************************
*     Interrupt status bits         slave   * 
********************************************/

#define    PIC_INT_DIO0C0	0x01	// interrupt from digital I/O chan 0
#define    PIC_INT_EVENT0	0x02	// interrupt from event counter 0
#define    PIC_INT_DIO0C1	0x04	// interrupt from digital I/O chan 1
#define    PIC_INT_EVENT1	0x08	// interrupt from event counter 1
#define    PIC_INT_FREQCTR	0x10	// interrupt from frequency counter
#define    PIC_INT_FREQCOV	0x20	// interrupt from freq counter overflow
#define    PIC_INT_TX2	    0x40	// interrupt from UART TX empty
#define    PIC_INT_UARTBK	0x80	// interrupt from UART break detect

