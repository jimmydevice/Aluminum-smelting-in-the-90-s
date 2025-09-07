/* RTscope system call function codes */

#define DBFINIT         0x0100 /* Initialize RTscope */
#define DBFGO           0x0101 /* Start RTscope in command mode */
#define DBFENTER        0x0102 /* Enter interrupt handler */
#define DBFEXIT         0x0103 /* Exit interrupt handler */
#define DBFRXCHR        0x0104 /* Received character interrupt */
#define DBFTXRDY        0x0105 /* Transmit character interrupt */
#define DBFPUTC         0x0107 /* Put character to RTscope terminal */
#define DBFCMD          0x0110 /* Enter command mode */
#ifdef M68K
#define DBGOTC          0x0111 /* Enter command or tasking mode */
#endif

/* RTscope error codes */

#define DBEQFL          0x000D /* Input queue full */
#define DBENCP          0x0010 /* No character present */
#define DBEWTS          0x0100 /* Workspace too small */

/* RTscope Configuration Table */

typedef struct DBCONFIG {
#ifdef M68K
   DWORD           dbvrtxcode; /* VRTX32 Codespace Address */
   DWORD           dbwrkspace; /* RTscope Workspace Address */
   DWORD           dbwssize;   /* RTscope Workspace Size */
   WORD            dbillegal;  /* RTscope Illegal Instruction  */
   DWORD           dbtrapxref; /* Trap Transfer Address */
   WORD            dbcdl;      /* Component Disable Level */
   WORD            dbtpri;     /* RTscope Task Priority */
   WORD            dbtid;      /* RTscope Task ID */
   DWORD           dbutrap;    /* User VRTX32 Trap Routine */
   DWORD           dbioconfig; /* I/O Configuration Table Address */
   DWORD           dbres1;     /* Reserved  */
   DWORD           dbres2;     /* Reserved  */
   DWORD           dbres3;     /* Reserved  */
   DWORD           dbres4;     /* Reserved  */
   DWORD           dbvrtxws;   /* VRTX32 Workspace Address */
   DWORD           dbvrtxtrap; /* VRTX32 Trap Number */
   DWORD           dbsetup;    /* RTscope Setup Table Address */
   DWORD           dbres6;     /* Reserved */
   DWORD           dbres7;     /* Reserved */
#endif
#ifdef IAPX86
   DWORD           dbvrtxcode; /* VRTX32 Codespace Address */
   WORD            dbwrkspace; /* RTscope Workspace Segment */
   WORD            dbwssize;   /* RTscope Workspace Size (paragraphs) */
   BYTE            dbtpri;     /* RTscope Task Priority */
   BYTE            dbtid;      /* RTscope Task ID */
   WORD            dbioconfig; /* I/O Configuration Table Segment */
   WORD            dbres1;     /* Reserved  */
   WORD            dbres2;     /* Reserved  */
   WORD            dbres3;     /* Reserved  */
   WORD            dbres4;     /* Reserved  */
   WORD            dbvrtxws;   /* VRTX32 Workspace Segment */
   WORD            dbres5;     /* Reserved */
   WORD            dbres6;     /* Reserved */
   WORD            dbres7;     /* Reserved */
   WORD            dbvrtxtrap; /* VRTX32 INT Number */
#endif
#ifdef I386
   FPTR            dbvrtxcode; /* VRTX32 Codespace Address */
   WORD            dbwrkspace; /* RTscope Workspace Selector */
   DWORD           dbwssize;   /* RTscope Workspace Size (paragraphs) */
   FPTR            dbtrapxref; /* Breakpoint Transfer Address */
   BYTE            dbtpri;     /* RTscope Task Priority */
   BYTE            dbtid;      /* RTscope Task ID */
   WORD            dbioconfig; /* I/O Configuration Table Selector */
   WORD            dbres1;     /* Reserved  */
   WORD            dbres2;     /* Reserved  */
   WORD            dbres3;     /* Reserved  */
   WORD            dbres4;     /* Reserved  */
   FPTR            dbvrtxws;   /* VRTX32 Workspace Address */
   WORD            dbvrtxtrap; /* VRTX32 INT Number */
   DWORD           dbres5;     /* Reserved */
   DWORD           dbres6;     /* Reserved */
   DWORD           dbres7;     /* Reserved */
#endif
} DBCONFIG;

/* RTscope I/O Configuration Table */

typedef struct DBIOCONFIG {
#ifdef M68K
   DWORD           dbqid;      /* Queue ID number */
   DWORD           dbqsize;    /* Queue size */
   WORD            dblinelen;  /* Input line length */
   WORD            dbhstack;   /* Number of history lines */
   DWORD           dbaliasize; /* Alias table size */
   DWORD           dbsymsize;  /* Symbol table size */
#endif
#ifdef IAPX86
   WORD            dbqid;      /* Queue ID number */
   WORD            dbqsize;    /* Queue size */
   WORD            dblinelen;  /* Input line length */
   WORD            dbhstack;   /* Number of history lines */
   WORD            dbaliasize; /* Alias table size */
   WORD            dbsymsize;  /* Symbol table size */
#endif
#ifdef I386
   DWORD           dbqid;      /* Queue ID number */
   DWORD           dbqsize;    /* Queue size */
   WORD            dblinelen;  /* Input line length */
   WORD            dbhstack;   /* Number of history lines */
   DWORD           dbaliasize; /* Alias table size */
   DWORD           dbsymsize;  /* Symbol table size */
#endif
   WORD            dbnumports; /* Number of ports */
   BYTE            dbtoggle;   /* Toggle character */
   BYTE            dbxon;      /* XON character */
   BYTE            dbxoff;     /* XOFF character */
   BYTE            dbhostexit; /* Host exit character */
   STATRP          dbtxrdy;    /* TXRDY driver address */
   FPTR            dbifilter;  /* Input filter address */
   FPTR            dbofilter;  /* Output filter address */
   FPTR            dbpgetc;    /* Terminal input poll */
   FPTR            dbpputc;    /* Terminal output poll */
   FPTR            dbpgetc2;   /* Host input poll */
   FPTR            dbpputc2;   /* Host output poll */
#ifdef I386
   WORD            dbspeckeys; /* Special key table selector */
#else
   FPTR            dbspeckeys; /* Special key table address */
#endif
} DBIOCONFIG;

/* RTscope Special Key Table */

typedef struct DBSPECKEY {
   FPTR            dbabort;    /* Abort */
   FPTR            dbeline;    /* Erase line */
   FPTR            dbbs;       /* Backspace */
   FPTR            dbnl;       /* New line */
   FPTR            dbpl;       /* Line reprint */
   FPTR            dbup;       /* Up arrow */
   FPTR            dbdown;     /* Down arrow */
   FPTR            dbrepeat;   /* Reissue */
} DBSPECKEY;
#ifdef M68K

/* RTSCOPE Setup Table */

typedef struct DBSETUP {
   WORD            dbpagesz;   /* RTscope output page size */
   WORD            dbmode;     /* RTscope input base mode */
   DWORD           dbasm;      /* Inline assembler address */
   DWORD           dbsetres;   /* Reserved */
} DBSETUP;
#endif
