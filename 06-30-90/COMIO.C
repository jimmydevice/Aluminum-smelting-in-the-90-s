/***********************************************************************/
/* bcomtest.c - binary comms test routine, ver 1.0x 1-29-90						*/
/* exercises binary comms, checks ECC and unpacks packets 							*/
/***********************************************************************/


extern int inqh, com_stat;
extern int stopped;
extern int dlecount;
int outlength;

/* binary level comms simulator, Ver 1.0X 1/29/90 */
main()
{
char instring[256]
dlecount = 0;			/* reset dle count for low level comms */
	cominit,(9600,1);
	while(1)
		{
		scanf("%s",instring);
		}
}


 /*---------------------------- REMOVEDLE --------------------------------
	 |																																			|
	 |  To check for start of packet (STX),                                 |
	 |      and remove stuffed double DLEs																	|
	 |																																			|
	 -----------------------------------------------------------------------*/

	short removedle()
		{

		short j, i = 0;

		for(i, j = 0; i < inlength; i++)
			{												/* throw out all before STX */
			if(fromsc[i] == STX)
				fromsc[j++] = fromsc[i];
			else if(j)									/* keep on transferring */
				fromsc[j++] = fromsc[i];
		}
   inlength = j;
												/* unstuff DLEs */
		for(i, j = 0; i < inlength; i++)
			{
			if(fromsc[i] == DLE)
				{
				switch(fromsc[i+1])
					{
					case DLE:
						fromsc[j++] = fromsc[i];	/*	shuffle to remove dup DLE  */
						break;
					case 'Q':
						fromsc[j++] = 17;	/*	^Q to remove DLE  */
						break;
					case 'S':
						fromsc[j++] = 19;	/*	^S to remove DLE  */
						break;
					default:
						return(2);		/*	illegal DLE error code  */
						break;
				}
			}
		}
		inlength = j;
		for(i = 0; i < 10; i++)
			temptosc[i] = fromsc[i];		/* header into answer message */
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

		length = inlength - 2;						/* 	less DLE & ETX  */

						/*---------------------------------------------------
						 |	ErrorCheckCode should come up = 0 since the			|
						 |  incoming ECC is 2s complement of calculated			|
						 |  ECC before transmission. 												|
						 ---------------------------------------------------*/

		for(i = 0; i < length; i++)
			inecc += fromsc[i];
		return(inecc);
	}

	/*------------------------------ CHECKHEADER ----------------------------
	 |																																			|
	 |  Check master message header.                                        |
	 |																																			|
	 -----------------------------------------------------------------------*/

	short checkheader()
		{

		if(fromsc[0] != STX)
			return(1);
		else
			temptosc[0] = STX;		/* just to make sure */
		if(fromsc[1] == ACK | fromsc[1] == ACM)
			return(99);				/* no answer is needed to master */
		if(fromsc[1] == ENQ | fromsc[1] == DC1)
			temptosc[1] = ACK;		
		if((short) fromsc[2] != d.pcnumber)
			return(4);				/* bad pc number */
		code = (short) fromsc[6];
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
			outecc += temptosc[i];
		outecc = ~outecc + 1;		/* 2s complement */
		*(unsigned short*) &temptosc[outlength] = outecc;
		outlength += 2;
		temptosc[outlength++] = DLE;
		temptosc[outlength] = ETX;
		outlength++;
	}

	/*----------------------- STUFFDLES --------------------------------------
	 |																																			 |
	 |  To condition buffer by deconfusing...																 |
	 |																																			 |
	 ------------------------------------------------------------------------*/

	void stuffdles()
		{
		short i, j;

		for(i, j = 0; i < outlength; i++)
			{
			switch(temptosc[i])
				{
				case DLE:
					tosc[j++] = DLE;
					tosc[j++] = temptosc[i];
					break;
				case 17:	/* ^Q */
					tosc[j++] = DLE;
					tosc[j++] = 'Q';
					break;
				case 19:	/* ^S */
					tosc[j++] = DLE;
					tosc[j++] = 'S';
					break;
				default:
					tosc[j++] = temptosc[i];
					break;
			}
		}
		outlength = j;
	}

putcoms(chbuf)
char *chbuf;
{
int c;
	while( *chbuf != 0 )
	{
	while( stopped );/* wait for tx buffer to clear */
	c = *chbuf++;
	putcom(c);
	}
	putcom(0x0d);
	putcom(0x0a);
}
