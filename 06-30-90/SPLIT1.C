#include <stdio.h>
#include <fcntl.h>
main()
{
char buff[80];
int i;
 scanf("%s",buff);
 for(i=0;i<4097;i++)
   {
   scanf("%s",buff);
   printf("%s\n",buff);
   }
 for(i=0;i<4097;i++)
   {
   scanf("%s",buff);
   }
 }
