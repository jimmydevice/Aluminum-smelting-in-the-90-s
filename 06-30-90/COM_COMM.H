/*
==============================================================================

	C   O   M   _   C   O   M   M   O   N   .   H

 Description  : This file describes the structures and codes common to
		both the pot computer and the supervisory computer for
		communications

 Edit history : 12-APR-1990 IDJ	    Initial creation

==============================================================================
*/

#ifndef COM_COMMON_INCLUDED
#define COM_COMMON_INCLUDED

/*	LOCAL INCLUDE FILES						*/
#include    "com_structs.h"

/*	MACRO DEFINITIONS						*/
#define ACTION(func,sub,data) (((func)<<28) | ((sub)<<16) | (data))
#define RQ_HELLO	        ACTION(0,1,0)
#define RQ_VERSION	        ACTION(0,2,0)

#define RQ_MIDNIGHT	    ACTION(1,0,1)
#define RQ_BASERES	        ACTION(1,0,2)
#define RQ_HBSHIFT	        ACTION(1,0,3)
#define RQ_HBDATA2	        ACTION(1,0,4)
#define RQ_HBDATA1	        ACTION(1,0,5)
#define RQ_GETCURRENT	    ACTION(1,0,7)
#define RQ_SETSCFLAGS	    ACTION(1,0,9)
#define RQ_STARTSCH	    ACTION(1,0,10)
#define RQ_GETAEMAP	    ACTION(1,0,11)
#define RQ_GETREPORT	    ACTION(1,0,12)
#define RQ_GETENGLOG	    ACTION(1,0,13)
#define RQ_MASTERESET	    ACTION(1,0,14)
#define RQ_PCCLOCK	        ACTION(1,0,15)
#define RQ_GETTHERM	    ACTION(1,0,16)
#define RQ_GETLOGDATA	    ACTION(1,0,17)
#define RQ_GETAEDATA	    ACTION(1,0,18)
#define RQ_EVENTSOK	    ACTION(1,0,19)
#define RQ_GETADDITIONS	ACTION(1,0,20)
#define RQ_GETANALOGS	    ACTION(1,0,21)
#define RQ_GETEVENTS	    ACTION(1,0,22)
#define RQ_GETSTATUS	    ACTION(1,0,24)
#define RQ_UPLOAD	        ACTION(1,0,25)
#define RQ_DOWNLOAD	    ACTION(1,0,26)
#define RQ_GETVALUES	    ACTION(1,0,27)
#define RQ_GETMONITOR	    ACTION(1,0,28)

#endif // COM_COMMON_INCLUDED


/*	ERROR CODES							*/
#define ERR_NORMAL	    0
#define ERR_CHECKSUM	    1
#define ERR_INVPARAM	    2
#define ERR_INVREQUEST	    3
#define ERR_BADCONTROL	    4

