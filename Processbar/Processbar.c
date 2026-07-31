#include"Processbar.h"
//version 1
//void Processbar1()
//{
//  char bar[101];
//  char sign[4] = {'-', '\\', '|', '/'};
//  memset(bar,sizeof(bar),'\0');
//  int i;
//  for(i=0;i<=num;i++)
//  {
//    if(i!=0)
//    {
//      bar[i-1]='#';
//    }
//    printf("[%-100s][%3d%%][%c]\r",bar,i,sign[i%4]);
//    fflush(stdout);
//    usleep(10000);
//  }
//  printf("\n");
//}
void Processbar2(double current,double total)
{
  char bar[101];
  memset(bar,'\0',sizeof(bar));
  char sign[4] = {'-', '\\', '|', '/'};
  int i=0;
  int nnum=(int)(current*100.0/total);
  while(i<=nnum)
  {
   if(i>0)
     {
       bar[i-1]='=';
     }
   i++;
  }
  printf("[%-100s][%.1lf%%][%c]\r",bar,current*100/total,sign[i%4]);
  fflush(stdout);
  usleep(100000);
}
void Download(double total)
{
  printf("Download begin->current:%.1lf(Bits) total:%.1lf(Bits) rate:%.1lf(Bits/s)\n",0.0,total,Rate);
  double current=0.0;
  while(current<total)
  {
    current+=0.1*Rate;
    if(current>total)
    {
      current=total;
    }
    Processbar2(current,total);
  }
  printf("\nDownload over!\n");
}
