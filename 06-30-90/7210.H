/**************************************************************************
  7210.inc  --  Nec 7210 IEEE 488 GPIB I/O Chip equates
  Copyright 1990, Industrial Control Resources
 
  file name:	 7217.inc
 
  NEC 7210 - IEEE 488 interface controller (GPIB)
 
  Board: 		UMAC 6000
 
  Date:		Apr 22, 1990             Jim Davis
 
**************************************************************************/

 
/**********************************
*     Register definitions        *
**********************************/
 
/************
*    READ   *
************/

#define    GPIB_DIN		0x300           /* DATA IN                  */
#define    GPIB_INTS1	0x301           /* INTERRUPT STATUS 1       */
#define    GPIB_INTS2	0x302           /* INTERRUPT STATUS 2       */
#define    GPIB_SPS		0x303           /* SERIAL POLL STATUS       */
#define    GPIB_ADRS		0x304           /* ADDRESS STATUS           */
#define    GPIB_CPT		0x305           /* COMMAND PASS THROUGH     */
#define    GPIB_ADR0		0x306           /* ADDRESS 0                */
#define    GPIB_ADR1		0x307           /* ADDRESS 1                */

/************
*   WRITE   *
************/

#define    GPIB_DOUT		0x300           /* BYTE OUT                 */
#define    GPIB_INTM1	0x301           /* INTERRUPT MASK 1         */
#define    GPIB_INTM2	0x302           /* INTERRUPT MASK 2         */
#define    GPIB_SPM		0x303           /* SERIAL POLL MODE         */
#define    GPIB_ADRM		0x304           /* ADDRESS MODE             */
#define    GPIB_AUXM		0x305           /* AUXILLARY MODE           */
#define    GPIB_ADR01	0x306           /* ADDRRESS 1/0             */
#define    GPIB_EOS		0x307           /* END OF STRING            */

/**********************
*  Auxilary commands  *
**********************/

#define    GPIB_XIEP   0x0             /* IMMEDIATE EXECUTE        */
#define    GPIB_XCRS   0x2             /* CHIP RESET               */
#define    GPIB_XFHS   0x3             /* FINISH HANDSHAKE         */
#define    GPIB_XTRIG  0x4             /* TRIGGER                  */
#define    GPIB_XSTRL  0xD             /* SET RETURN TO LOCAL      */
#define    GPIB_XRRTL  0x5             /* RESET RETURN TO LOCAL    */
#define    GPIB_XSEOI  0x6             /* SEND EOI                 */
#define    GPIB_XVLD   0xF             /* VALID                    */
#define    GPIB_XNLVD  0x7             /* NON-VALID                */
#define    GPIB_XSPPF  0x9             /* SET PARALLEL POLL FLAG   */
#define    GPIB_XRPPF  0x1             /* RESET PARALLEL POLL FLAG */
#define    GPIB_XGTS   0x10            /* GO TO STANDBY            */
#define    GPIB_XTCA   0x11            /* TAKE CONTROL ASYNC       */
#define    GPIB_XTCS   0x12            /* TAKE CONTROL SYNC        */
#define    GPIB_XTCSE  0x1A            /* TAKE CONTROL SYNC ON END */
#define    GPIB_NLTN   0x13            /* LISTEN                   */
#define    GPIB_XLTNC  0x1B            /* LISTEN in CONTINOUS MODE */
#define    GPIB_XLUN   0x1C            /* LOCAL UNLISTEN           */
#define    GPIB_XEPP   0x1D            /* EXECUTE PARALLEL POLL    */
#define    GPIB_XSIFC  0x1E            /* SET IFC                  */
#define    GPIB_XRIFC  0x16            /* RESET IFC                */
#define    GPIB_XSREN  0x1F            /* SET REN                  */
#define    GPIB_XXREN  0x17            /* RESET REN                */
#define    GPIB_XDSC   0x14            /* DISABLE SYSTEM CONTROL   */


/*********************************
* INTERRUPT STATUS AND MASK BITS *
*********************************/

#define    GPIB_BDI    0x01            /* DATA INPUT               */
#define    GPIB_BDO    0x02            /* DATA OUTPUT              */
#define    GPIB_BERR   0x04            /* ERROR                    */
#define    GPIB_BDEC   0x08            /* DEVICE CLEAR             */
#define    GPIB_BEND   0x10            /* END                      */
#define    GPIB_BDET   0x20            /* DEVICE TRIGGER           */
#define    GPIB_BAPT   0x40            /* ADDRESS PASS THROUGH     */
#define    GPIB_BCPT   0x80            /* COMMAND PASS THROUGH     */
#define    GPIB_BADSC  0x01            /* ADDRESS CHANGE STATUS    */
#define    GPIB_BREMC  0x02            /* REMODE CHANGE            */
#define    GPIB_BLOKC  0x04            /* LOCKOUT CHANGE           */
#define    GPIB_BCO    0x08            /* COMMAND OUTPUT           */
#define    GPIB_BDMAI  0x10            /* DMA INPUT                */
#define    GPIB_BDMAO  0x20            /* DMA OUTPUT               */
#define    GPIB_BSRQI  0x40            /* SERVICE REQUEST INPUT    */
#define    GPIB_BINT   0x80            /* INTERRUPT                */
#define    GPIB_BMJMN  0x01 /* MAJOR T OR L ADRS/MINOR T OR L ADRS */
#define    GPIB_BTA    0x02            /* TALK ADDRESS             */
#define    GPIB_BLA    0x04            /* LISTEN ADDRESS           */
#define    GPIB_BTPAS  0x08            /* TALK PRIMARY ADDR STATE  */
#define    GPIB_BLPAS  0x10            /* LSTN PRIMARY ADDR STATE  */
#define    GPIB_BSPMS  0x20            /* SERIAL POLL MODE STATE   */
#define    GPIB_BATN   0x40            /* ATTENTION                */
#define    GPIB_BCIC   0x80            /* CONTROLLER IN CHARGE     */
#define    GPIB_BRQS   0x40            /* REQUEST SERVICE          */


/*********************
* FLAG REGISTER BITS *
*********************/

#define    GPIB_BTA_ERR    0x01        /* TALK ADDRESS ERROR       */
#define    GPIB_BLA_ERR    0x02        /* LISTEN ADDRESS ERROR     */
#define    GPIB_BSND_MN    0x04        /* MINOR SEND ROUTINE       */
#define    GPIB_BSND_MJ    0x08        /* MAJOR SEND ROUTINE       */
#define    GPIB_BRCV_MN    0x10        /* MINOR RECEIVE ROUTINE    */
#define    GPIB_BRCV_MJ    0x20        /* MAJOR RECEIVE ROUTINE    */


/***********************
* GPIB REMOTE MESSAGES *
***********************/


#define    GPIB_DCL    0x14             /* DEVICE CLEAR            */
#define    GPIB_LLO    0x11             /* LOCAL LOCK OUT          */
#define    GPIB_PPU    0x15             /* LOCAL LOCKOUT           */
#define    GPIB_SPD    0x19             /* SERIAL POLL DISABLE     */
#define    GPIB_SPE    0x18             /* SERIAL POLL ENABLE      */
#define    GPIB_GET    0x08             /* GROUP EXECUTE TRIGGER   */
#define    GPIB_GTL    0x01             /* GO TO LOCAL             */
#define    GPIB_PPC    0x05             /* PARALLEL POLL CONFIGURE */
#define    GPIB_SDC    0x04             /* SELECTED DEVICE CLEAR   */
#define    GPIB_TCT    0x09             /* TAKE CONTROL            */
#define    GPIB_UNL    0x3F             /* UNLISTEN                */
#define    GPIB_UNT    0x5F             /* UNTALK                  */
#define    GPIB_PPD    0x70             /* PARALLEL POLL DISABLE   */


