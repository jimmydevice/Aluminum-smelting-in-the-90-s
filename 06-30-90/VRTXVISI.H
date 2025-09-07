/* VRTX32 header file */

#define IAPX86				1

/* VRTX32 task-level function codes */

#define SCFTCREATE   0x0000 /* create task */
#define SCFTDELETE   0x0001 /* delete task */
#define SCFTSUSPEND  0x0002 /* suspend task */
#define SCFTRESUME   0x0003 /* resume task */
#define SCFTPRIORITY 0x0004 /* change task priority */
#define SCFTINQUIRY  0x0005 /* task status inquiry */
#define SCFGBLOCK    0x0006 /* get memory block */
#define SCFRBLOCK    0x0007 /* release memory block */
#define SCFPOST      0x0008 /* post message to mailbox */
#define SCFPEND      0x0009 /* pend for message from mailbox */
#define SCFGTIME     0x000A /* get time */
#define SCFSTIME     0x000B /* set time */
#define SCFTDELAY    0x000C /* task delay */
#define SCFGETC      0x000D /* get character */
#define SCFPUTC      0x000E /* put character */
#define SCFWAITC     0x000F /* wait for special character */
#define SCFTSLICE    0x0015 /* enable round-robin scheduling */
#define SCFFCREATE   0x0017 /* create event flag group */
#define SCFFDELETE   0x0018 /* delete event flag group */
#define SCFFPEND     0x0019 /* pend on event flag group */
#define SCFFPOST     0x001A /* post event to event flag group */
#define SCFFCLEAR    0x001B /* clear event */
#define SCFFINQUIRY  0x001C /* event flag group inquiry */
#define SCFQJAM      0x001E /* jam message to queue */
#define SCFQECREATE  0x001F /* create FIFO message queue */
#define SCFLOCK      0x0020 /* disable task rescheduling */
#define SCFUNLOCK    0x0021 /* enable task rescheduling */
#define SCFPCREATE   0x0022 /* create memory partition */
#define SCFPEXTEND   0x0023 /* extend memory partition */
#define SCFACCEPT    0x0025 /* accept message from mailbox */
#define SCFQPOST     0x0026 /* post message to queue */
#define SCFQPEND     0x0027 /* pend for message from queue */
#define SCFQACCEPT   0x0028 /* accept message from queue */
#define SCFQCREATE   0x0029 /* create message queue */
#define SCFQINQUIRY  0x002A /* queue status inquiry */
#define SCFSCREATE   0x002B /* create semaphore */
#define SCFSDELETE   0x002C /* delete semaphore */
#define SCFSPEND     0x002D /* pend on semaphore */
#define SCFSPOST     0x002E /* post unit to semaphore */
#define SCFSINQUIRY  0x002F /* semaphore inquiry */

/* VRTX32 interrupt-level function codes */

#define UIFEXIT    0x0011 /* exit interrupt handler */
#define UIFTIMER   0x0012 /* announce timer interrupt */
#define UIFRXCHR   0x0013 /* received-character interrupt */
#define UIFTXRDY   0x0014 /* transmit-ready interrupt */
#define UIFENTER   0x0016 /* enter interrupt handler */

/* VRTX32 initialization function codes */

#define VRTXFINIT  0x0030 /* initialize VRTX32 */
#define VRTXFGO    0x0031 /* start application execution */

/* System-wide error codes */

#ifndef RET_OK
#define RET_OK     0x0000 /* successful return */
#endif

/* VRTX32 error codes */

#ifndef ER_TID
#define ER_TID     0x0001 /* task ID error */
#define ER_TCB     0x0002 /* no TCBs available */
#define ER_MEM     0x0003 /* no memory available */
#define ER_NMB     0x0004 /* not a memory block */
#define ER_MIU     0x0005 /* mailbox in use */
#define ER_ZMW     0x0006 /* zero message */
#define ER_BUF     0x0007 /* buffer full */
#define ER_WTC     0x0008 /* WAITC in progress */
#define ER_ISC     0x0009 /* invalid system call */
#define ER_TMO     0x000A /* timeout */
#define ER_NMP     0x000B /* no message present */
#define ER_QID     0x000C /* queue ID error */
#define ER_QFL     0x000D /* queue full */
#define ER_PID     0x000E /* partition ID error */
#define ER_INI     0x000F /* fatal initialization error */
#define ER_NCP     0x0010 /* no character present */
#define ER_ICP     0x0011 /* invalid config parameter during INIT */
#define ER_IIP     0x0012 /* invalid input parameter, PCREATE/PEXTEND */
#define ER_CVT     0x0020 /* component vector table not present */
#define ER_COM     0x0021 /* undefined component */
#define ER_OPC     0x0022 /* undefined opcode for component */
#define ER_NOCB    0x0030 /* no control blocks available */
#define ER_ID      0x0031 /* event flag group or semaphore ID error */
#define ER_PND     0x0032 /* tasks pending on ev flag group/semaphore */
#define ER_DEL     0x0033 /* event flag group or semaphore is deleted */
#define ER_OVF     0x0034 /* event flag already set or semaphore overflow */
#endif

/* Task Control Block */

typedef struct TCB {
#ifdef IAPX86
   WORD            tbnext;  /* reserved */
   WORD            tblink;  /* reserved */
   FPTR            tbext;   /* pointer to user's TCB extension */
   BYTE            tbpri;   /* priority */
   BYTE            tbid;    /* task ID number */
   WORD            tbstat;  /* status */
   WORD            tbax;    /* saved AX */
   WORD            tbbx;    /* saved BX */
   WORD            tbcx;    /* saved CX */
   WORD            tbdx;    /* saved DX */
   WORD            tbes;    /* saved ES */
   WORD            tbss;    /* saved SS */
   WORD            tbsp;    /* saved SP */
   WORD            tbcs;    /* reserved (original CS) */
   FPTR            tbstack; /* reserved (original stack pointer) */
   WORD            tbflags; /* reserved */
   DWORD           tbdelay; /* reserved */
   WORD            tbqid;   /* reserved */
   WORD            tbrsv[19];/* reserved */
#endif
#ifdef M68K
   DWORD           tbrsv1[2];/* reserved */
   FPTR            tbext;   /* pointer to user's TCB extension */
   BYTE            tbpri;   /* priority */
   BYTE            tbid;    /* task ID number */
   WORD            tbstat;  /* status */
   DWORD           tbd0;    /* saved D0 */
   DWORD           tbd1;    /* saved D1 */
   DWORD           tbd2;    /* saved D2 */
   DWORD           tbd3;    /* saved D3 */
   DWORD           tbd4;    /* saved D4 */
   DWORD           tbd5;    /* saved D5 */
   DWORD           tba0;    /* saved A0 */
   DWORD           tba1;    /* saved A1 */
   DWORD           tba2;    /* saved A2 */
   DWORD           tba3;    /* saved A3 */
   FPTR            tbssp;   /* supervisor-mode stack pointer */
   FPTR            tbusp;   /* user-mode stack pointer */
   FPTR            tbstack; /* reserved (original stack pointer) */
   WORD            tbflags; /* reserved */
   WORD            tbrsv2[5];/* reserved */
#endif
#ifdef NS32000
   FPTR            tbnext;  /* reserved */
   FPTR            tblink;  /* reserved */
   FPTR            tbext;   /* pointer to user's TCB extension */
   BYTE            tbpri;   /* priority */
   BYTE            tbid;    /* task ID number */
   WORD            tbstat;  /* status */
   DWORD           tbr4;    /* saved R4 */
   DWORD           tbr3;    /* saved R3 */
   DWORD           tbr2;    /* saved R2 */
   DWORD           tbr1;    /* saved R1 */
   DWORD           tbr0;    /* saved R0 */
   DWORD           tbsp1;   /* user stack pointer */
   DWORD           tbfp;    /* frame pointer */
   FPTR            tbstack; /* reserved (original stack pointer) */
   WORD            tbflags; /* reserved */
   WORD            tbrsv1;  /* reserved */
   DWORD           tbdelay; /* reserved */
   WORD            tbqid;   /* reserved */
   BYTE            tbrsv2[6];/* reserved */
#endif
#ifdef VAX
   BYTE            tbdummy; /* for valid syntax only */
#endif
} TCB;

/* TBSTAT task status flags */

#define TBSSUSP    0x0001 /* explicitly suspended */
#define TBSMBOX    0x0002 /* suspended for mailbox message */
#define TBSGETC    0x0004 /* suspended for character input */
#define TBSPUTC    0x0008 /* suspended for character output */
#define TBSWAITC   0x0010 /* suspended for special character */
#define TBSDELAY   0x0020 /* suspended for task delay/timeout */
#define TBSQUEUE   0x0040 /* suspended for queue message */
#define TBSRSV1    0x0080 /* reserved */
#define TBSIDLE    0x0100 /* idle task */
#define TBSFLAG    0x0200 /* suspended for event */
#define TBSSEMA    0x0400 /* suspended for semaphore unit */

/* Configuration Table */

typedef struct CFTBL {
#ifdef IAPX86
   WORD            cfwssel;   /* VRTX32 workspace selector */
#ifdef PEM286
   DWORD           cfrsrvd1;  /* reserved, must be zero */
#else
   WORD            cfwssize;  /* VRTX32 workspace size (paragraphs) */
   WORD            cfrsrvd1;  /* reserved, must be zero */
#endif
   WORD            cfistksz;  /* ISR stack size, if enabled (paragraphs) */
   WORD            cfcbcount; /* ev flag & semaphore control block count */
   WORD            cfidle;    /* idle task stack size (paragraphs) */
   WORD            cfrsrvd2;  /* reserved, must be zero */
   WORD            cfustksz;  /* user stack size per task (paragraphs) */
   DWORD           cfrsrvd3;  /* reserved, must be zero */
   WORD            cfutskct;  /* user task count */
   WORD            cfrsrvd4;  /* reserved, must be zero */
   STATRP          cftxrdy;   /* TXRDY driver routine pointer */
   STATRP          cftcreate; /* TCREATE routine pointer */
   STATRP          cftdelete; /* TDELETE routine pointer */
   STATRP          cftswitch; /* TSWITCH routine pointer */
#endif
#ifdef M68K
   FPTR            cfwsaddr;  /* VRTX32 workspace pointer */
   DWORD           cfwssize;  /* VRTX32 workspace size */
   WORD            cfsstksz;  /* supervisor-mode stack size per task */
   WORD            cfistksz;  /* ISR stack size, if enabled */
   WORD            cfcbcount; /* ev flag & semaphore control block count */
#ifdef MC68020
   WORD            cfrsrvd1[3];/* reserved, must be zero */
#else
   WORD            cfrsrvd1;  /* reserved, must be zero */
   WORD            cfidle;    /* idle task stack size */
   WORD            cfrsrvd2;  /* reserved, must be zero */
#endif
   WORD            cfdislev;  /* component disable level */
   WORD            cfustksz;  /* user-mode stack size per task */
   DWORD           cfrsrvd3;  /* reserved, must be zero */
   WORD            cfutskct;  /* user task count */
   WORD            cfrsrvd4;  /* reserved, must be zero */
   STATRP          cftxrdy;   /* TXRDY driver routine pointer */
   STATRP          cftcreate; /* TCREATE routine pointer */
   STATRP          cftdelete; /* TDELETE routine pointer */
   STATRP          cftswitch; /* TSWITCH routine pointer */
#endif
#ifdef NS32000
   DWORD           cfwssize;  /* VRTX workspace size */
   WORD            cfsstksz;  /* system stack size */
   WORD            cfustksz;  /* user stack size per task */
   DWORD           cfrsrvd1;  /* reserved, must be zero */
   WORD            cfutskct;  /* user task count */
   WORD            cfrsrvd2;  /* reserved, must be zero */
   DWORD           cftxrdy;   /* TXRDY driver descriptor */
   DWORD           cftcreate; /* TCREATE descriptor */
   DWORD           cftdelete; /* TDELETE descriptor */
   DWORD           cftswitch; /* TSWITCH descriptor */
#endif
   FPTR            cfcvtaddr; /* component vector table pointer */
#ifdef IAPX86
#ifdef PEM286
   DWORD           cfrsrvd5;  /* reserved, must be zero */
   DWORD           cfwsaddr;  /* VRTX workspace physical address */
   DWORD           cfwssize;  /* VRTX workspace size (paragraphs) */
   BOOLRP          cfdalo;    /* descriptor allocation routine pointer */
#endif
#endif
} CFTBL;
