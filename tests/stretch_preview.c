#include <stdio.h>
#include "desk.c"
static U preview[216*216],header[216*45];
#define FRAMES 111
static int frameTime(int i){return i<80?i*50:i<110?4000+(i-80)*200:10000;}
int main(void){
 FILE*f=fopen("stretch-preview.raw","wb");if(!f)return 1;
 for(int style=0;style<2;style++){
  zh=style;plush=style;int sh=style?6:0;U tint=palette[style?8:0];eyeColor=eyeforrgb(tint);
  clockOn=1;clockKind=0;clockValue=3600;showStretchBadge(1000);
  for(int i=0;i<FRAMES;i++){
   int ms=frameTime(i);updateStretchBadge(1000+ms);
   float e[2][9];for(int j=0;j<2;j++)matrixsingle(sh,ms<STRETCH_DURATION+1200?4:1,0,0,j,e[j]);
   if(!renderIdleNative(preview,216,216,shapeStart[sh],tint,e,ms<STRETCH_DURATION?stretchBlink(ms):1000,ms<STRETCH_DURATION?STRETCH_GESTURE:0,ms))return 2;
   if(ms<STRETCH_BOUNCE_MS)drawStretchRays(preview,216,216,ms);
   for(int k=0;k<216*216;k++){U p=preview[k],a=p>>24;if((p&255)>a||((p>>8)&255)>a||((p>>16)&255)>a)return 3;}
   if(preview[0]||preview[216*216-1])return 4;
   clockValue=3600-ms/1000;renderNativeClock(header,216,45,150);
   for(int k=0;k<216*45;k++){U p=header[k],a=p>>24;if((p&255)>a||((p>>8)&255)>a||((p>>16)&255)>a)return 5;}
   if((ms<10000)!=(headerKind()==4))return 6;
   fwrite(header,sizeof(U),216*45,f);fwrite(preview,sizeof(U),216*216,f);
  }
 }
 fclose(f);puts("PASS: two hops, stretch, motion rays, bilingual 10-second badge and countdown restoration; valid premultiplied alpha.");return 0;
}
