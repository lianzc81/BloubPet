#include <stdio.h>
#include <time.h>
#include "desk.c"
static U pic[VECTOR_MAX*VECTOR_MAX],before[VECTOR_MAX*VECTOR_MAX],logical[WID*WID];
static int valid(const U *p,int w,int h){
 int n=0;for(int i=0;i<w*h;i++){U a=p[i]>>24;if((p[i]&255)>a||((p[i]>>8)&255)>a||((p[i]>>16)&255)>a)return 0;n+=a>128;}
 return n>w*h/20&&n<w*h*8/10&&!p[0]&&!p[w*h-1];
}
int main(void){
 FILE *f=fopen("/tmp/plush-test.raw","wb");if(!f)return 1;float e[2][9];
 int colors[]={0,8,2,9,4,5,6,11};
 for(int sh=0;sh<8;sh++){
  U tint=palette[colors[sh]];eyeColor=eyeforrgb(tint);
  for(int j=0;j<2;j++)matrixsingle(sh,sh%4,0,0,j,e[j]);
  for(int mode=0;mode<2;mode++){
   plush=mode;
   if(!renderIdleNative(pic,288,288,shapeStart[sh],tint,e,1000,0,0)||!valid(pic,288,288))return 2;
   fwrite(pic,4,288*288,f);
  }
  for(int k=0;k<12;k++){
   eyeColor=eyeforrgb(palette[k]);
   if(!renderIdleNative(pic,144,144,shapeStart[sh],palette[k],e,1000,1,85)||!valid(pic,144,144))return 3;
  }
  int next=(sh+1)%8;eyeColor=eyeforrgb(tint);
  for(int s=0;s<28;s++){
   if(!renderIdleNative(pic,216,216,transitionStart[sh][next]+s,tint,e,1000,0,0)||!valid(pic,216,216))return 4;
  }
 }
 fclose(f);
 /* Cache correctness under gaze change, and premultiplied alpha at all display scales. */
 plush=1;eyeColor=eyeforrgb(palette[8]);
 for(int j=0;j<2;j++)matrixsingle(0,0,0,0,j,e[j]);
 if(!renderIdleNative(pic,432,432,shapeStart[0],palette[8],e,1000,0,0)||!valid(pic,432,432))return 5;
 for(int i=0;i<432*432;i++)before[i]=pic[i];
 for(int j=0;j<2;j++)matrixsingle(0,0,700,-200,j,e[j]);
 if(!renderIdleNative(logical,144,144,shapeStart[0],palette[8],e,1000,0,0))return 6;
 if(!renderIdleNative(pic,432,432,shapeStart[0],palette[8],e,1000,0,0))return 7;
 int diff=0;for(int i=0;i<432*432;i++)diff+=before[i]!=pic[i];if(diff<10)return 8;
 clock_t begin=clock();for(int i=0;i<200;i++)renderIdleNative(pic,432,432,shapeStart[0],palette[8],e,1000,0,0);
 printf("200 cached 432px frames: %.3f s\n",(double)(clock()-begin)/CLOCKS_PER_SEC);
 for(int k=0;k<HD_ORBIT_COUNT;k+=5){if(!decodeOrbitHD(HD_ORBIT_START+k))return 9;orbitAt(pic,216,216,palette[8]);furOrbit(pic,216,216,palette[8]);for(int i=0;i<216*216;i++){U a=pic[i]>>24;if((pic[i]&255)>a||((pic[i]>>8)&255)>a||((pic[i]>>16)&255)>a)return 10;}}
 puts("PASS: 8 shapes, 12 colors, all 28 sampled steps of 8 shape transitions, active gesture, eye movement, orbit and premultiplied alpha.");
 return 0;
}
