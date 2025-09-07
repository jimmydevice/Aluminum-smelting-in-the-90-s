	/*--------------------- BITSHBMC.H-----------------------------
  |	EMC pc  flags and other assorted bits.  01/16/90					|
	 -------------------------------------------------------------*/

	#define ONMAN	     		 0     // pcflags1 bits 
	#define OFFAUTO     	 1
	#define OFFCONTROL  	 2
	#define ONAVC	     		 3

	#define ONACDC	    	 4
	#define AEMAN	    		 5
	#define PSDOAE	    	 6
	#define AETFAIL    		 7

	#define ONTAP	    		 8
	#define FLASHTAP   		 9
	#define ONSET	    		10
	#define FLASHSET   		11

	#define NODIAG	    	12
	#define RING		    	13
	#define MHIV		    	14
	#define MLOV	   		 	15

	#define LOVOLT	    	16     
	#define IFAULT        17
	#define LINEOUT    		18
	#define NONVALID   		19

	#define RSBEAM	    	20
	#define ONNOISE    		21
	#define LONOISE    		22
	#define HINOISE    		23

	#define LONGNOISE  		24
	#define XSNOISE    		25
	#define ONSTABIL   		26
	#define MOTORTO    		27

	#define RESLO	    		28
	#define RESHI	    		29
	#define XSRAISE    		30
	#define XSLOWER    		31

	#define ONFEED	    	32     // pcflags2 bits 
	#define NOMINALFD  		33
	#define FASTFD	    	34
	#define AEFD		    	35

	#define LOSRCHFD   		36
	#define HISRCHFD   		37
	#define NILFD	    		38
	#define ACDHI	    		39

	#define ACDLO	    		40
	#define LOAIR	    		41
	#define BEAMSTUCK  		42
	#define LATCHFAIL  		43

	#define ONSEARCH   		44
	#define SEARCHREQ  		45
	#define SEARCHSTOP 		46
	#define AEPFD	    		47

	#define COLDSTART     48

	//  bits 49 to 63 are spares

	#define ENAVC	    		64     // scflags bits 
	#define ENACDC	    	65
	#define ENFEED	    	66
	#define ENAEP	    		67

	#define ENSTABIL   		68
	#define ENSEARCH   		69
	#define FDS		    		70
	#define SFS	  	  		71

	#define ENTAP	    		72
	#define ENANSET    		73
	#define ENBEAMRS   		74
	#define POTOUT	    	75

	#define BAKING	    	76
	#define FIXNOMFD   		77
	#define ENHBC	     		78	// heatbal, 9/11/89 enable flag 
	#define FSR	    			79  
	#define BADPCNO       80

	//  bits 80 to 95 are spares

	#define TOMAN	    		96     // events1 for SC 
	#define TOAUTO	    	97
	#define VOLTOFF    		98
	#define VOLTOK	    	99

	#define AMPFAULT   		100
	#define AMPOK	    		101
	#define LINEDOWN   		102
	#define LINEOK	    	103

	#define MILD	    		104
	#define MILDOK	    	105
	#define STOPMILD   		106
	#define SEVERE	    	107

	#define SEVEREOK   		108
	#define STOPSEVERE 		109
	#define LONG	    		110
	#define LONGOK	    	111

	#define STOPLONG   		112
	#define COLDBOOT   		113
	#define FEEDREQMAN 		114
	#define TOAE	    		115

	#define PSDAE	    		116
	#define ENDAE	    		117
	#define TOTAP	    		118
	#define ENDTAP	    	119

	#define STOPTAP    		120
	#define TOSET	    		121
	#define ENDSET	    	122
	#define STOPSET    		123

	#define KBSRCHREQ   	124
	#define HOLDSRCH    	125
	#define CANNOTSRCH  	126
	#define TOSEARCH    	127

	#define ENDSEARCH   	128    // events2 for SC 
	#define SSTIME	     	129
	#define SSSEVERE    	130
	#define SSTOMAN     	131

	#define SSTOTAP     	132
	#define SSTOSET     	133
	#define SSNONVAL    	134
	#define SSOFC	     		135

	#define STDIAG	    	136
	#define STABIL	    	137
	#define ENDSTABIL  		138
	#define STOPSTABIL 		139

	#define LOAIRNOW    	140
	#define LOAIROK     	141
	#define DIAGREQ     	142
	#define MRESET	     	143

	#define BSTE	    		144
	#define BSDE	    		145
	#define OKBS	  	  	146
	#define HBRESTARG 	  147     // heat bal has updated base res target 

	#define CONSECRS    	148
	#define CONSECLW    	149
	#define HIRES	     		150
	#define LORES	     		151

	#define MANRAISE    	152
	#define MANLOWER    	153
	#define MANDUMP     	154
	#define MANBATH     	155

	#define vacant1     	156
	#define vacant2     	157
	#define XSRAISES    	158
	#define XSLOWERS    	159

	#define MANHIV	    	160	// events3 for SC 
	#define MANLOV	    	169
	#define LOACD	    		170
	#define HIACD	    		171

	#define MANLOACD    	172
	#define MANHIACD    	173
	#define vacant5     	174
	#define vacant6     	175

	#define AESNOT	     	176
	#define AEP	    			177
	#define SSBATHADDN  	178
	#define SSOREUP     	179

	#define OFCAETF     	180
	#define OFCOK	     		181
	#define TOBEAMRS    	182
	#define ENDBEAMRS   	183

	#define STOPBEAMRS  	184
	#define OFCMOTOR    	185
	#define MOTOROK     	186
	#define MOTORTOUT   	187

	#define FAILATCH    	188
	// spare            	189
	#define OREUP	     		190	 
	#define LOWORE	     	191	 

	#define HIORE	     		192	//  events4 for SC 
	#define SSDELTA     	193	 
	#define SSSTEPR     	194	 
	#define CRYADD	     	195	 

	#define ALF3ADD     	196	 
	//  bits 197 to 223 spares

	#define MANUALSW    	0x0001	// port 0 inputs 
	#define BEAMSW	     	0x0002	// 0,7 
	#define TAPSW	     		0x0004
	#define ANODESETSW  	0x0008

	#define TEDUMPSW    	0x0010
	#define DEDUMPSW    	0x0020
	#define RAISESW     	0x0040
	#define LOWERSW     	0x0080

	#define SHAFT	     		0x0001	// port 1 inputs 
	#define MOTORTOSW   	0x0004	// 0,1 
	#define LOAIRSW     	0x0008

	#define PCSW0	    		0x0001	// 4,7 
	#define PCSW1	    		0x0002
	#define PCSW2	    		0x0004
	#define PCSW3	    		0x0008

	#define PERMISSIVE 		0x0001	// port 2 outputs 
	#define RAISE	    		0x0002	// 0,2 
	#define LOWER	    		0x0004
	#define TEDUMP	    	0x0001	// 3,6 

	#define DEDUMP	    	0x0002
	#define TEBRK	    		0x0004
	#define DEBRK	    		0x0008
	#define AIR	       		0x0001	// 7,7 

	#define OFFCTRLED   	0x0001	// port 3 outputs 
	#define MANUALED    	0x0002	// 0,7 
	#define ONAELED     	0x0004
	#define SEARCHLED   	0x0008

	#define BELLED	    	0x0010
	#define TAPLED	    	0x0020
	#define ANODESETLED 	0x0040
	#define NOISELED    	0x0080

	#define BELLALARM   	0x0001		// Bell port 4 outputs
	#define WATCHDOG    	0x0002

	#define SWSA	    		10		// logical channels
	#define SWSB	    		11
	#define OUTS	    		12		// digital I/O 
	#define LAMPS	    		13
	#define WDLED	    		14

	#define LV	    			20		// logical channels
	#define HV	    			21		// analog inputs 
	#define LI	    			22
	#define TCSI	    		23		// +tcs index (0-55) 
	#define PMVI	    		79		// +probemv index (0-25)
	#define FMVI	   			105		// +fluxmv index (0-3) 

	#define JACKS	  			0,2
	#define TEDE	  			3,6
	#define AIRCHAN   		7,7
	#define MYWD	  			0,1
	#define ALLCHANS  		0,7
	#define PCSWS	  			4,7

	#define HIPCNUM     	7

	#define C488	    		0x900

	#define TRUE	    		1
	#define FALSE	    		0
	#define LTRUE	    		1L
	#define LFALSE	    	0L
	#define LAST         -1	// marks the end of variable argument list

	#define FOREVER while(TRUE)
	#define SETBIT(f,b) ((f) |=(b)) 					// f or b 
	#define RESETBIT(f,b) ((f) &=~(b))   		// f and complement b 
	#define BITON(f,b) (((long) *f) |=((long) b))		// f OR b
	#define BITOFF(f,b) (((long) *f) &=~((long) b))  // f AND complement b
	#define BITTEST(f,b)	(((long) *f) & ((long) b))	// is TRUE or FALSE
	#define TESTBIT(f,b) ((f) & (b))					// is TRUE or FALSE 
	#define ABS(a) ((a) > 0 ? (a) : -(a))
	#define MAX(a,b) ((a) > (b) ? (a) : (b))
	#define MIN(a,b) ((a) < (b) ? (a) : (b))
	#define ODDEVEN(a) ((a) % 2)

