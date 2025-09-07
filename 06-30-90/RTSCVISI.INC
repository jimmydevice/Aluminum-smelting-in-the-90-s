;  RTSCOPE functions

DBFINIT	 	EQU	100H 	        ; DB initialization call code
DBFGO	 	EQU	101H 	        ; DB start up call code
DBFENTER 	EQU	102H 	        ; for "compatibility"
DBFEXIT  	EQU	103H 	        ; for "compatibility"
DBFRXCHR 	EQU 	104H 	        ; receive char input
DBFTXRDY 	EQU	105H 	        ; transmit char
DBFPUTC	 	EQU	107H 	        ; output char from filter
DBFCMD	 	EQU	110H 	        ; Entry point into command mode

;  RTSCOPE error codes

DBWTS           EQU  	100H            ; RTSCOPE workspace too small
BUFF_FULL       EQU   	0DH            	; Buffer full

;  Configuration table

IDB_CONFIG STRUC
  DBVRTXCODE    DD  ?   ; VRTX32 code address (segment:offset)
  DBWRKSPACE    DW  ?   ; RTscope workspace segment
  DBWSSIZE      DW  ?   ; RTscope workspace size (paragraphs)
  DBTPRI        DB  ?   ; RTscope task priority
  DBTID         DB  ?   ; RTscope task id
  DBIOCONFIG    DW  ?   ; I/O configuration table segment
  RES_1         DW  ?   ; reserved
  RES_2         DW  ?   ; reserved
  RES_3         DW  ?   ; reserved
  RES_4         DW  ?   ; reserved
  DBVRTXWS      DW  ?   ; VRTX32 workspace segment
  RES_5         DW  ?   ; reserved
  RES_6         DW  ?   ; reserved
  RES_7         DW  ?   ; reserved
  DBVRTXTRAP    DW  ?   ; IVT entry number for VRTX32
IDB_CONFIG ENDS

;  I/O configuration table

IDB_IO_CONFIG STRUC
  DBQID         DW  ?   ; RTscope queue id
  DBQSIZE       DW  ?   ; RTscope Queue size
  DBLINELEN     DW  ?   ; input line length
  DBHSTACK      DW  ?   ; Number of history lines
  DBALIASIZE    DW  ?   ; Alias table size
  DBSYMSIZE     DW  ?   ; Symbol table size
  DBNUMCHANS    DW  ?   ; Number of channels
  DBTOGGLE      DB  ?   ; Toggle character
  DBXON         DB  ?   ; Xon character
  DBXOFF        DB  ?   ; Xoff character
  DBHOSTEXIT    DB  ?   ; Host exit character
  DBTXRDY       DD  ?   ; TXRDY driver address
  DBIFILTER     DD  ?   ; Input filter address
  DBOFILTER     DD  ?   ; Output filter address
  DBPGETC       DD  ?   ; Terminal input polling routine
  DBPPUTC       DD  ?   ; Terminal output polling routine
  DBPGETC2      DD  ?   ; Host input polling routine
  DBPPUTC2      DD  ?   ; Host output polling routine
  DBSPECKEYS    DD  ?   ; Pointer to special keys table
IDB_IO_CONFIG ENDS

;  Special keys configuration table offsets

ISPECIAL_KEYS STRUC
  DBABORT       DD  ?   ; Abort
  DBELINE       DD  ?   ; Erase line
  DBBS          DD  ?   ; Backspace
  DBNL          DD  ?   ; New line
  DBPL          DD  ?   ; Line reprint
  DBUP          DD  ?   ; Up arrow
  DBDOWN        DD  ?   ; Down arrow
  DBREPEAT      DD  ?   ; Reissue
ISPECIAL_KEYS ENDS


