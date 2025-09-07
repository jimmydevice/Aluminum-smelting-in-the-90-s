#include <stdio.h>
#include <fcntl.h>
main()
{
char buff[80];
int i;
 for(i=0;i<4098;i++)
   {
   scanf("%s",buff);
   }
 for(i=0;i<4096;i++)
   {
   scanf("%s",buff);
   printf("%s\n",buff);
   }
 }
