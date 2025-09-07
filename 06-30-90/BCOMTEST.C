/***********************************************************************/
/* bcomtest.c - binary comms test routine, ver 1.0x 1-29-90						*/
/* exercises binary comms, checks ECC and unpacks packets 							*/
/***********************************************************************/

	#define STX	'\x02'
	#define ETX	'\x03'
	#define ENQ	'\x05'
	#define ACK	'\x06'
	#define ACM	'\x86'	/* -ACK */
	#define DLE	'\x10'
	#define DC1	'\x11'
	#define DC2	'\x12'
	#define DC4	'\x14'
	#define NAK	'\x15'
	#define NIL	'\0'
	#define NOERR	 0


int inqh, com_stat;
int stopped;
int dlecount;

int inlength;
int outlength;
int pcnumber;
int code;
unsigned char frompc[256];
unsigned char temptopc[256];
unsigned char topc[256];
int error;


 /*---------------------------- REMOVEDLE --------------------------------
	 |																																			|
	 |  To check for start of packet (STX),                                 |
	 |      and remove stuffed double DLEs																	|
	 |																																			|
	 -----------------------------------------------------------------------*/

	short removedle()
		{

		short j, i = 0;

		for(i = 0, j = 0; i < inlength; i++)
			{												/* throw out all before STX */
			if(frompc[i] == STX)
				frompc[j++] = frompc[i];
			else if(j)									/* keep on transferring */
				frompc[j++] = frompc[i];
		}
		if(j)
   	inlength = j;
												/* unstuff DLEs */
		for(i = 0, j = 0; i < inlength; i++)
			{
			if(frompc[i] == DLE)
				{
				switch(frompc[i+1])
					{
					case 'P':
						frompc[j++] = DLE;	/*	change to DLE */
						break;
					case 'Q':
						frompc[j++] = 17;	/*	^Q to remove DLE  */
						break;
					case 'S':
						frompc[j++] = 19;	/*	^S to remove DLE  */
						break;
					case 'C':
						frompc[j++] = ETX;	/*	change to ETX */
						break;
					default:
						return(2);		/*	illegal DLE error code  */
						break;
				}
			}
		}
		if(j)
			inlength = j;
		for(i = 0; i < 10; i++)
			temptopc[i] = frompc[i];		/* header into answer message */
	}

	/*------------------------------- CHECKECC ------------------------------
	 |																																			|
	 |  Verify ECC (checksum) of incoming message, and squawk if an error 	|
	 |  is detected.																												|
	 |																																			|
	 -----------------------------------------------------------------------*/

 short checkecc()
 	{
		short i, length = 12;
		unsigned short inecc = 0;

		length = inlength - 1;						/* 	less ETX  */

						/*---------------------------------------------------
						 |	ErrorCheckCode should come up = 0 since the			|
						 |  incoming ECC is 2s complement of calculated			|
						 |  ECC before transmission. 												|
						 ---------------------------------------------------*/

		for(i = 0; i < length; i++)
			inecc += frompc[i];
		inecc = ~inecc + 1;
		return(inecc);
	}

	/*------------------------------ CHECKHEADER ----------------------------
	 |																																			|
	 |  Check master message header.                                        |
	 |																																			|
	 -----------------------------------------------------------------------*/

	short checkheader()
		{

		if(frompc[0] != STX)
			return(1);
		else
			temptopc[0] = STX;		/* just to make sure */
		if(frompc[1] == ACK | frompc[1] == ACM)
			return(99);				/* no answer is needed to master */
		if(frompc[1] == ENQ | frompc[1] == DC1)
			temptopc[1] = ACK;		
		if((short) frompc[2] != pcnumber)
			return(4);				/* bad pc number */
		code = (short) frompc[6];
	}

	/*-------------------------- DOECC ----------------------------------------
	 |																																				|
	 |  To calculate ErrorCheckCode (checksum) of output message.							|
	 |																																				|
	 -------------------------------------------------------------------------*/

	void doecc()
		{
		unsigned short outecc = 0;
		short i;

		for(i = 0; i < outlength; i++)
			outecc += temptopc[i];
		outecc = ~outecc + 1;		/* 2s complement */
		*(unsigned short*) &temptopc[outlength] = outecc;
		outlength += 2;
		temptopc[outlength++] = ETX;
	}

	/*----------------------- STUFFDLES --------------------------------------
	 |																																			 |
	 |  To condition buffer by deconfusing...																 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

	void stuffdles()
		{
		short i, j;

		for(i=0, j = 0; i < outlength; i++)
			{
			switch(temptopc[i])
				{
				case DLE:
					topc[j++] = DLE;
					topc[j++] = 'P';
					break;
				case 17:	/* ^Q */
					topc[j++] = DLE;
					topc[j++] = 'Q';
					break;
				case 19:	/* ^S */
					topc[j++] = DLE;
					topc[j++] = 'S';
					break;
				case ETX:
					topc[j++] = DLE;
					topc[j++] = 'C';
					break;
				default:
					topc[j++] = temptopc[i];
					break;
			}
		}
		outlength = j-1;
	}

putcoms(chbuf)
char *chbuf;
{
int c,i;
	for( i=0; i<outlength; i++ )
	{
	while( stopped );/* wait for tx buffer to clear */
	c = *chbuf++;
	putcom(c);
	}
}


/* binary level comms simulator, Ver 1.0X 1/29/90 */

main()
{
int i,comcode,param;					/* comm code to send to host */
dlecount = com_stat = 0;			/* reset dle count and tox message flag */
	cominit(9600,1);
	while(1)
		{
		com_stat = 0;
		inqh = 0;							/* reset the buffer */
		scanf("%d %d",&comcode,&param);
		printf("comcode = %d\n",comcode);
		temptopc[0] = STX;
		temptopc[1] = ENQ;
		temptopc[2] = 1;
		temptopc[3] = 0;
		temptopc[4] = 0;
		temptopc[5] = 0;
		temptopc[6] = 0;
		temptopc[7] = 0;
		temptopc[8] = 0;
		temptopc[9] = (unsigned char ) comcode;
		i=10;
		if(param > 0 )
			{
			temptopc[i++] = 0;
			temptopc[i++] = (unsigned char ) param;
			}
		temptopc[i++] = 0;
		temptopc[i++] = 0;
		outlength =i;
		for(i=0;i<outlength;i++)
			printf("%02X ",temptopc[i]);
		printf("\n");
		doecc();
		printf("ecc outlength = %d\n",outlength);
		for(i=0;i<outlength;i++)
			printf("%02X ",temptopc[i]);
		printf("\n");
		stuffdles();
		printf("stuffdle outlength = %d\n",outlength);
		for(i=0;i<outlength;i++)
			printf("%02X ",topc[i]);
		printf("\n");
		putcoms(topc);
		while( ! (com_stat || scr_poll() ) );
	  i = scr_getc();
		printf("stat = %d inqh = %d\n",com_stat,inqh);
	  inlength = inqh;
		printf("inlength = %d\n",inlength);
		error = removedle();
		printf("removedle = %d\n",error);
		printf("inlength = %d\n",inlength);
		error = checkecc();
		printf("checkecc = %04X\n",error);
		printf("inlength = %d\n",inlength);
		for(i=0;i<inlength;i++)
			printf(" %02X",frompc[i]);
		printf("\n");
		}
}


