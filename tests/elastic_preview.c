#include <stdio.h>
#include "desk.c"
static U out[288*288];
int main(void){
 FILE*f=fopen("elastic-preview.raw","wb");if(!f)return 1;
 for(int mode=0;mode<2;mode++){
  softReset();plush=mode;blackEyes=0;color=colorPrev=mode?8:7;int sh=mode?6:2;
  for(int n=0;n<120;n++){
   UL now=1000+n*33;int g=0,ms=0;int x=0,y=0,mo=0;
   if(n==15)softDown(now,0,0,1);
   if(n==22)softUp(now,1);
   if(n>=22&&n<33){g=1;ms=(n-22)*33;mo=3;}
   if(n==48)softDown(now,0,0,1);
   if(n>=49&&n<=68){x=(n-48)*8;y=-(n-48)*3;softDrag(now,x,y,100);}
   if(n==69)softUp(now,0);
   softAdvance(now);
   float e[2][9];for(int j=0;j<2;j++)matrixsingle(sh,mo,0,0,j,e[j]);
   if(!renderInteractiveNative(out,288,288,shapeStart[sh],palette[color],e,1000,g,ms))return 2;
   fwrite(out,sizeof(U),288*288,f);
  }
 }
 fclose(f);return 0;
}
