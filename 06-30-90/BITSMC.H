/*--------------------- BITSMC.H---------------------------
 EMC pc  flags and other assorted bits.  09/01/89
-----------------------------------------------------------*/

#define ONMAN	     	0x0001     /* pcflags bits */
#define OFFAUTO     	0x0002
#define OFFCONTROL  	0x0004
#define ONAVC	     	0x0008

#define ONACDC	    	0x0010
#define AEMAN	    	0x0020
#define PSDOAE	    	0x0040
#define AETFAIL    	0x0080

#define ONTAP	    	0x0100
#define FLASHTAP   	0x0200
#define ONSET	    	0x0400
#define FLASHSET   	0x0800

#define NODIAG	    	0x1000
#define RING	    		0x2000
#define MHIV	    		0x4000
#define MLOV	    		0x8000

#define LOVOLT	    	0x0001     /* voltflags bits */
#define IFAULT	    	0x0002
#define LINEOUT    	0x0004
#define NONVALID   	0x0008

#define RSBEAM	    	0x0010
#define ONNOISE    	0x0020
#define LONOISE    	0x0040
#define HINOISE    	0x0080

#define LONGNOISE  	0x0100
#define XSNOISE    	0x0200
#define ONSTABIL   	0x0400
#define MOTORTO    	0x0800

#define RESLO	    	0x1000
#define RESHI	    	0x2000
#define XSRAISE    	0x4000
#define XSLOWER    	0x8000

#define ONFEED	    	0x0001     /* feedflags bits */
#define NOMINALFD  	0x0002
#define FASTFD	    	0x0004
#define AEFD	    		0x0008

#define LOSRCHFD   	0x0010
#define HISRCHFD   	0x0020
#define NILFD	    	0x0040
#define ACDHI	    	0x0080

#define ACDLO	    	0x0100
#define LOAIR	    	0x0200
#define BEAMSTUCK  	0x0400
#define LATCHFAIL  	0x0800

#define ONSEARCH   	0x1000
#define SEARCHREQ  	0x2000
#define SEARCHSTOP 	0x4000
#define AEPFD	    	0x8000

#define ENAVC	    	0x0001     /* scflags bits */
#define ENACDC	    	0x0002
#define ENFEED	    	0x0004
#define ENAEP	    	0x0008

#define ENSTABIL   	0x0010
#define ENSEARCH   	0x0020
#define FDS	    	 	0x0040
#define SFS	    	 	0x0080

#define ENTAP	    	0x0100
#define ENANSET    	0x0200
#define ENBEAMRS   	0x0400
#define POTOUT	    	0x0800

#define BAKING	    	0x1000
#define FIXNOMFD   	0x2000
#define ENHBC	     	0x4000	/* heatbal, 9/11/89 enable flag */
#define FSR	    	 	0x8000	/* REV 3 */

#define TOMAN	    	0x0001  /* event1 for SC */
#define TOAUTO	    	0x0002
#define VOLTOFF    	0x0004
#define VOLTOK	    	0x0008

#define AMPFAULT   	0x0010
#define AMPOK	    	0x0020
#define LINEDOWN   	0x0040
#define LINEOK	    	0x0080

#define MILD	    		0x0100
#define MILDOK	    	0x0200
#define STOPMILD   	0x0400
#define SEVERE	    	0x0800

#define SEVEREOK   	0x1000
#define STOPSEVERE 	0x2000
#define LONG	    		0x4000
#define LONGOK	    	0x8000

#define STOPLONG   	0x0001     /* event2 for SC */
#define COLDBOOT   	0x0002
#define FEEDREQMAN 	0x0004
#define TOAE	    		0x0008

#define PSDAE	    	0x0010
#define ENDAE	    	0x0020
#define TOTAP	    	0x0040
#define ENDTAP	    	0x0080

#define STOPTAP    	0x0100
#define TOSET	    	0x0200
#define ENDSET	    	0x0400
#define STOPSET    	0x0800

#define KBSRCHREQ   	0x1000
#define HOLDSRCH    	0x2000
#define CANNOTSRCH  	0x4000
#define TOSEARCH    	0x8000

#define ENDSEARCH   	0x0001    /* event3 for SC */
#define SSTIME	     	0x0002
#define SSSEVERE    	0x0004
#define SSTOMAN     	0x0008

#define SSTOTAP     	0x0010
#define SSTOSET     	0x0020
#define SSNONVAL    	0x0040
#define SSOFC	     	0x0080

#define STDIAG	    	0x0100
#define STABIL	    	0x0200
#define ENDSTABIL  	0x0400
#define STOPSTABIL 	0x0800

#define LOAIRNOW    	0x1000
#define LOAIROK     	0x2000
#define DIAGREQ     	0x4000
#define MRESET	     	0x8000

#define BSTE	    		0x0001     /* event4 for SC */
#define BSDE	    		0x0002
#define OKBS	    		0x0004
#define HBRESTARG    0x0008     /* heat bal has updated base res target */

#define CONSECRS    	0x0010
#define CONSECLW    	0x0020
#define HIRES	     	0x0040
#define LORES	     	0x0080

#define MANRAISE    	0x0100
#define MANLOWER    	0x0200
#define MANDUMP     	0x0400
#define MANBATH     	0x0800

#define vacant1     	0x1000
#define vacant2     	0x2000
#define XSRAISES    	0x4000
#define XSLOWERS    	0x8000

#define MANHIV	    	0x0001	/* event5 for SC */
#define MANLOV	    	0x0002
#define LOACD	    	0X0004
#define HIACD	    	0x0008

#define MANLOACD    	0x0010
#define MANHIACD    	0x0020
#define vacant5     	0x0040
#define vacant6     	0x0080

#define AESNOT	     	0x0100
#define AEP	    	  0x0200
#define SSBATHADDN  	0x0400
#define SSOREUP     	0x0800

#define OFCAETF     	0x1000
#define OFCOK	     	0x2000
#define TOBEAMRS    	0x4000
#define ENDBEAMRS   	0x8000

#define STOPBEAMRS  	0x0001	 /* event6 for SC */
#define OFCMOTOR    	0x0002
#define MOTOROK     	0x0004
#define MOTORTOUT   	0x0008

#define FAILATCH    	0x0010
#define OREUP	     	0x0020	/* REV 3 */
#define LOWORE	     	0x0080	/* REV 3 */

#define HIORE	     	0x0100	/* REV 3 */
#define SSDELTA     	0x0200	/* REV 3 */
#define SSSTEPR     	0x0400	/* REV 3 */
#define CRYADD	     	0x0800	/* REV 3 */

#define ALF3ADD     	0x1000	/* REV 3 */

#define MANUALSW    	0x0001	/* port 0 inputs */
#define BEAMSW	     	0x0002	/* 0,7 */
#define TAPSW	     	0x0004
#define ANODESETSW  	0x0008

#define TEDUMPSW    	0x0010
#define DEDUMPSW    	0x0020
#define RAISESW     	0x0040
#define LOWERSW     	0x0080

#define SHAFT	     	0x0001	/* port 1 inputs */
#define MOTORTOSW   	0x0004	/* 0,1 */
#define LOAIRSW     	0x0008

#define PCSW0	    	0x0001	/* 4,7 */
#define PCSW1	    	0x0002
#define PCSW2	    	0x0004
#define PCSW3	    	0x0008

#define PERMISSIVE 	0x0001	/* port 2 outputs */
#define RAISE	    	0x0002	/* 0,2 */
#define LOWER	    	0x0004
#define TEDUMP	    	0x0001	/* 3,6 */

#define DEDUMP	    	0x0002
#define TEBRK	    	0x0004
#define DEBRK	    	0x0008
#define AIR	       	0x0001	/* 7,7 */

#define OFFCTRLED   	0x0001	/* port 3 outputs */
#define MANUALED    	0x0002	/* 0,7 */
#define ONAELED     	0x0004
#define SEARCHLED   	0x0008

#define BELLED	    	0x0010
#define TAPLED	    	0x0020
#define ANODESETLED 	0x0040
#define NOISELED    	0x0080

#define BELLALARM   	0x0001		/* Bell port 4 outputs */
#define WATCHDOG    	0x0002

#define SWSA	    	10		/* logical channels */
#define SWSB	    	11
#define OUTS	    	12		/* digital I/O */
#define LAMPS	        13
#define WDLED	        14

#define LV	    		0 		/* logical channels */
#define HV	    		1			/* analog inputs */
#define LI	    		2
#define TCSI	    	23			/* +tcs index (0-55) */
#define PMVI	    	79			/* +probemv index (0-25) */
#define FMVI	   	    105			/* +fluxmv index (0-3) */

#define JACKS	   	    0,2
#define TEDE	  		3,6
#define AIRCHAN   	    7,7
#define MYWD	  		0,1
#define ALLCHANS  	    0,7
#define PCSWS	   	    4,7

#define HIPCNUM     	7

#define C488	    	0x900

#define TRUE	    	1
#define FALSE	    	0

#define FOREVER while(TRUE)
#define SETBIT(f,b) ((f) |=(b)) 	/* f or b */
#define RESETBIT(f,b) ((f) &=~(b))  /* f and complement b */
#define TESTBIT(f,b) ((f) & (b))	/* is TRUE or FALSE */
#define ABS(a) ((a) > 0 ? (a) : -(a))
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define ODDEVEN(a) ((a) % 2)

