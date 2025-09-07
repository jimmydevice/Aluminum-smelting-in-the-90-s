; RTscope system call function codes

DBFINIT         EQU 0100H ; Initialize RTscope
DBFGO           EQU 0101H ; Start RTscope in command mode
DBFENTER        EQU 0102H ; Enter interrupt handler
DBFEXIT         EQU 0103H ; Exit interrupt handler
DBFRXCHR        EQU 0104H ; Received character interrupt
DBFTXRDY        EQU 0105H ; Transmit character interrupt
DBFPUTC         EQU 0107H ; Put character to RTscope terminal
DBFCMD          EQU 0110H ; Enter command mode

; RTscope error codes

DBEQFL          EQU 000DH ; Input queue full
DBENCP          EQU 0010H ; No character present
DBEWTS          EQU 0100H ; Workspace too small

; RTscope Configuration Table

DBCONFIG   STRUC
DBVRTXCODE DD  F000:F000H 	; 00H VRTX32 Codespace Address
DBWRKSPACE DW  0000H  		  ; 04H RTscope Workspace Segment
DBWSSIZE   DW  4000H  		  ; 06H RTscope Workspace Size (paragraphs)
DBTPRI     DB  ?  		      ; 08H RTscope Task Priority
DBTID      DB  ?  		      ; 09H RTscope Task ID
DBIOCONFIG DW  ?  		      ; 0AH I/O Configuration Table Segment
DBRES1     DW  ?  		      ; 0CH Reserved 
DBRES2     DW  ?  		      ; 0EH Reserved 
DBRES3     DW  ?  		      ; 10H Reserved 
DBRES4     DW  ?  		      ; 12H Reserved 
DBVRTXWS   DW  ?  		      ; 14H VRTX32 Workspace Segment
DBRES5     DW  ?  		      ; 16H Reserved
DBRES6     DW  ?  		      ; 18H Reserved
DBRES7     DW  ?  		      ; 1AH Reserved
DBVRTXTRAP DW  ?  		      ; 1CH VRTX32 INT Number
DBCONFIG   ENDS

DBCONFIGB  EQU   1EH ; total size in bytes
DBCONFIGP  EQU     2 ; total size in paragraphs

; RTscope I/O Configuration Table

DBIOCONFIG STRUC
DBQID      DW  ?  ; 00H Queue ID number
DBQSIZE    DW  ?  ; 02H Queue size
DBLINELEN  DW  ?  ; 04H Input line length
DBHSTACK   DW  ?  ; 06H Number of history lines
DBALIASIZE DW  ?  ; 08H Alias table size
DBSYMSIZE  DW  ?  ; 0AH Symbol table size
DBNUMPORTS DW  ?  ; 0CH Number of ports
DBTOGGLE   DB  ?  ; 0EH Toggle character
DBXON      DB  ?  ; 0FH XON character
DBXOFF     DB  ?  ; 10H XOFF character
DBHOSTEXIT DB  ?  ; 11H Host exit character
DBTXRDY    DD  ?  ; 12H TXRDY driver address
DBIFILTER  DD  ?  ; 16H Input filter address
DBOFILTER  DD  ?  ; 1AH Output filter address
DBPGETC    DD  ?  ; 1EH Terminal input poll
DBPPUTC    DD  ?  ; 22H Terminal output poll
DBPGETC2   DD  ?  ; 26H Host input poll
DBPPUTC2   DD  ?  ; 2AH Host output poll
DBSPECKEYS DD  ?  ; 2EH Special key table address
DBIOCONFIG ENDS

DBIOCONFIGB EQU   32H ; total size in bytes
DBIOCONFIGP EQU     4 ; total size in paragraphs

; RTscope Special Key Table

DBSPECKEY  STRUC
DBABORT    DD  ?  ; 00H Abort
DBELINE    DD  ?  ; 04H Erase line
DBBS       DD  ?  ; 08H Backspace
DBNL       DD  ?  ; 0CH New line
DBPL       DD  ?  ; 10H Line reprint
DBUP       DD  ?  ; 14H Up arrow
DBDOWN     DD  ?  ; 18H Down arrow
DBREPEAT   DD  ?  ; 1CH Reissue
DBSPECKEY  ENDS

DBSPECKEYB EQU   20H ; total size in bytes
DBSPECKEYP EQU     2 ; total size in paragraphs
