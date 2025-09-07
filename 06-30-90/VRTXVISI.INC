;
;  vrtxvisi.inc  --  VRTX definitions file 

;          VRTX task-level function codes 

SCFTCREATE    EQU 0000H ; task create                          
SCFTDELETE    EQU 0001H ; task delete                          
SCFTSUSPEND   EQU 0002H ; task suspend                         
SCFTRESUME    EQU 0003H ; task resume                          
SCFTPRIORITY  EQU 0004H ; task priority change                 
SCFTINQUIRY   EQU 0005H ; task status inquiry                  
SCFGBLOCK     EQU 0006H ; get memory block                     
SCFRBLOCK     EQU 0007H ; release memory block                 
SCFPOST       EQU 0008H ; post message to mailbox              
SCFPEND       EQU 0009H ; pend for message from mailbox        
SCFGTIME      EQU 000AH ; get time                             
SCFSTIME      EQU 000BH ; set time                             
SCFTDELAY     EQU 000CH ; task delay                           
SCFGETC       EQU 000DH ; get character                        
SCFPUTC       EQU 000EH ; put character                        
SCFWAITC      EQU 000FH ; wait for special character           
SCFTSLICE     EQU 0015H ; enable round-robin scheduling        
SCFFCREATE    EQU 0017H ; create an event flag group           
SCFFDELETE    EQU 0018H ; delete an event flag group           
SCFFPEND      EQU 0019H ; pend on an event flag                
SCFFPOST      EQU 001AH ; post an event flag                   
SCFFCLEAR     EQU 001BH ; clear an event flag                  
SCFFINQUIRY   EQU 001CH ; get event flag group                 
SCFQJAM       EQU 001EH ; jam a message to a queue             
SCFQECREATE   EQU 001FH ; create FIFO message queue            
SCFLOCK       EQU 0020H ; disable task rescheduling            
SCFUNLOCK     EQU 0021H ; enable task rescheduling             
SCFPCREATE    EQU 0022H ; create memory partition              
SCFPEXTEND    EQU 0023H ; extend memory partition              
SCFACCEPT     EQU 0025H ; accept message from mailbox          
SCFQPOST      EQU 0026H ; post message to queue                
SCFQPEND      EQU 0027H ; pend for message from queue          
SCFQACCEPT    EQU 0028H ; accept message from queue            
SCFQCREATE    EQU 0029H ; create message queue                 
SCFQINQUIRY   EQU 002AH ; queue status inquiry                 
SCFSCREATE    EQU 002BH ; create a semaphore                   
SCFSDELETE    EQU 002CH ; delete a semaphore                   
SCFSPEND      EQU 002DH ; pend on a semaphore                  
SCFSPOST      EQU 002EH ; post to a semaphore                  
SCFSINQUIRY   EQU 002FH ; semaphore inquiry                    

;        VRTX interrupt-level function codes 
       
UIFEXIT       EQU 0011H ; exit interrupt handler               
UIFTIMER      EQU 0012H ; announce timer interrupt             
UIFRXCHR      EQU 0013H ; received-character interrupt         
UIFTXRDY      EQU 0014H ; transmit-ready interrupt             
UIFENTER      EQU 0016H ; enter interrupt handler              

;        VRTX initialization function codes 

VRTXFINIT     EQU 0030H ; initialize VRTX                      
VRTXFGO       EQU 0031H ; start application execution          

;        System-wide error codes 

RET_OK        EQU 0000H ; successful return                    

;        VRTX error codes 
       
ER_TID        EQU 0001H ; task ID error                        
ER_TCB        EQU 0002H ; no TCBs available                    
ER_MEM        EQU 0003H ; no memory available                  
ER_NMB        EQU 0004H ; not a memory block                   
ER_MIU        EQU 0005H ; mailbox in use                       
ER_ZMW        EQU 0006H ; zero message                         
ER_BUF        EQU 0007H ; buffer full                          
ER_WTC        EQU 0008H ; WAITC in progress                    
ER_ISC        EQU 0009H ; invalid system call                  
ER_TMO        EQU 000AH ; timeout                              
ER_NMP        EQU 000BH ; no message present                   
ER_QID        EQU 000CH ; queue ID error                       
ER_QFL        EQU 000DH ; queue full                           
ER_PID        EQU 000EH ; partition ID error                   
ER_INI        EQU 000FH ; fatal initialization error           
ER_NCP        EQU 0010H ; no character present                 
ER_ICP        EQU 0011H ; invalid config parameter during init 
ER_IIP        EQU 0012H ; invalid input parameter for PCREATE and PEXTEND            
ER_CVT        EQU 0020H ; component vector table not present   
ER_COM        EQU 0021H ; undefined component                  
ER_OPC        EQU 0022H ; undefined opcode for component       
ER_NOCB       EQU 0030H ; No control block available           
ER_ID         EQU 0031H ; object ID error                      
ER_PND        EQU 0032H ; tasks pending on object              
ER_DEL        EQU 0033H ; object is deleted                    
ER_OVF        EQU 0034H ; flag overflow                        

;        TBSTAT task status flags 

TBSSUSP       EQU 0001H ; explicitly suspended                 
TBSMBOX       EQU 0002H ; suspended for mailbox message        
TBSGETC       EQU 0004H ; suspended for character input        
TBSPUTC       EQU 0008H ; suspended for character output       
TBSWAITC      EQU 0010H ; suspended for special character      
TBSDELAY      EQU 0020H ; suspended for task delay/timeout     
TBSQUEUE      EQU 0040H ; suspended for queue message          
TBIDLE        EQU 0100H ; idle task                            
TBSFLAG       EQU 0200H ; suspended for event                  
TBSSEMA       EQU 0400H ; suspended for semaphore unit         

;        Task Control Block (TCB) 
TCB  STRUC
  TBRSVD1      	DD  ?          	; reserved for VRTX32				 
  TBEXT	       	DD  ?          	; pointer to user TCB extention 
  TBPRI	       	DB  ?          	; task priority						 
  TBID	       	DB  ?          	; task id								 
  TBSTAT       	DW  ?          	; task status word					 
  TBAX	       	DW  ?          	; task ax register					 
  TBBX         	DW  ?          	; task bx register					 
  TBCX	       	DW  ?          	; task cx register					 
  TBDX	       	DW  ?          	; task dx register					 
  TBES	       	DW  ?          	; task es register					 
  TBSS	       	DW  ?          	; task ss register					 
  TBSP	       	DW  ?          	; task sp register					 
  TBCS         	DW  ?          	; original code segment			 
  TBSTACK      	DW  ?          	; original stack pointer			 
  TBSTACK_SEG  	DW  ?          	; original stack segment			 
  TBFLAGS      	DW  ?          	; task flags							 
  TBDEL_VAL    	DD  ?          	; task delay value					 
  TBQID        	DW  ?          	; pended queue id					 
  TBRSVD2      	DW  19 DUP (?) 	; reserved for VRTX32				 
TCB ENDS

TCBB          EQU 004EH ; TCB size (bytes)                     

;        Configuration table

CFTBL  STRUC
 CFWSADDR  	DW  ?   		; VRTX32 workspace address (segment)   
 CFWSSIZE  	DW  ?    		; VRTX32 workspace size (paragraphs)   
 CFRSVD1   	DW  ?       		; reserved                             
 CFISTKSZ  	DW  ?    		; ISR stack size (paragraphs)          
 CFCBCOUNT 	DW  ?       		; for semaphores and event flags       
 CFIDLE    	DW  ?    		; idle task stack size (paragraphs)    
 CFRSVD2   	DW  ?       		; reserved                             
 CFUSTKSZ  	DW  ?    		; task stack size (paragraphs)         
 CFRSVD3   	DD  ?       		; reserved                             
 CFUTSKCT  	DW  ?    		; max active tasks                     
 CFRSVD4   	DW  ?       		; reserved                             
 CFTXRDY   	DD  ?			; TXRDY driver routine                 
 CFTCREATE 	DD  ?       		; TCREATE routine pointer              
 CFTDELETE 	DD  ?       		; TDELETE routine pointer              
 CFTSWITCH 	DD  ?       		; TSWITCH routine pointer              
 CFCVTADDR 	DD  ?	  		; component vector table address       
CFTBL  ENDS
