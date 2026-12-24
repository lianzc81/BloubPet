#include <stdio.h>
#include "desk.c"
static U picture[216*216],header[216*45],other[144*144],clockHD[432*90];
int main(void){
 FILE*f=fopen("lunch-preview.raw","wb");if(!f)return 1;
 lunchOn=1;clockKind=1;clockValue=5;renderNativeClock(header,216,45,150);fwrite(header,sizeof(U),216*45,f);
 clockKind=2;for(int i=0;i<(LUNCH_DURATION+999)/1000;i++){clockValue=1800-i;renderNativeClock(header,216,45,150);fwrite(header,sizeof(U),216*45,f);}
 U colors[]={palette[0],palette[8]};int shapes[]={0,6};
 for(int i=0;i<2;i++){plush=i;eyeColor=eyeforrgb(colors[i]);
  for(int t=0;t<LUNCH_DURATION;t+=40){
   if(!renderLunchFrame(picture,216,216,shapes[i],colors[i],t))return 2;
   for(int j=0;j<216*216;j++){U p=picture[j],a=p>>24;if((p&255)>a||((p>>8)&255)>a||((p>>16)&255)>a)return 3;}
   fwrite(picture,sizeof(U),216*216,f);
  }
 }
 fclose(f);
 FILE*icons=fopen("clock-icons.raw","wb");if(!icons)return 8;
 clockOn=1;lunchOn=1;
 for(int kind=0;kind<4;kind++){clockKind=kind;clockValue=kind==0?21599:kind==1?3605:1799;renderNativeClock(clockHD,432,90,300);fwrite(clockHD,sizeof(U),432*90,icons);}
 // Only a centered crescent during rest, never a background or text.
 for(int y=0;y<90;y++)for(int x=0;x<432;x++)if((x<188||x>244||y<14||y>70)&&clockHD[y*432+x])return 9;
 U moon[432*90];for(int i=0;i<432*90;i++)moon[i]=clockHD[i];
 zh=1;clockKind=3;clockValue=0;renderNativeClock(clockHD,432,90,300);
 for(int i=0;i<432*90;i++)if(moon[i]!=clockHD[i])return 10;
 fwrite(clockHD,sizeof(U),432*90,icons);zh=0;
 fclose(icons);clockOn=0;lunchOn=0;
 // All shapes, both styles, multiple keyframes at standard DPI.
 for(int i=0;i<2;i++)for(int sh=0;sh<8;sh++){plush=i;eyeColor=eyeforrgb(palette[sh]);for(int t=0;t<LUNCH_DURATION;t+=600){
  if(!renderLunchFrame(other,144,144,sh,palette[sh],t))return 4;
  if(!(other[72*144+72]>>24)||other[0]||other[143*144+143])return 5;
 }}
 for(int style=0;style<2;style++){
  plush=style;lunchActive=1;float e[2][9];for(int j=0;j<2;j++)matrixsingle(0,0,0,0,j,e[j]);
  for(int y=0;y<144*144;y++)other[y]=0;
  if(!renderIdleNative(other,144,144,shapeStart[0],palette[0],e,1000,0,0))return 6;
  U before=other[126*144+72];drawLunchRest(other,144,144,1200000);
  if(before==other[126*144+72]||!(other[126*144+72]>>24))return 7;
  lunchActive=0;
 }
 puts("PASS: persistent rest bowl and lunch animation rendered at 216px and every shape/classic/plush at 144px; premultiplied alpha valid.");
}
