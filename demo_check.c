#include <stdio.h>
#include "desk.c"
/* Offline visual samples from the same renderer; no live Windows session required. */
static U buf[WID*WINH];
static void sample(FILE *f,int x,int y,int seconds,int enabled){
 clockOn=enabled;clockValue=seconds;
 float e[9];for(int i=0;i<WID*WID;i++)pixels[i]=tintBody(body[i],palette[0]);
 for(int k=0;k<2;k++){matrixsingle(0,0,x,y,k,e);rendereye(e,1000);}
 presentClock();for(int i=0;i<WID*WID;i++)canvas[WID*TOPPAD+i]=pixels[i];
 fwrite(canvas,sizeof(U),WID*WINH,f);
}
int main(void){
 canvas=buf;if(!decode(shapeStart[0],body))return 1;
 FILE *f=fopen("docs/gaze_demo.raw","wb");if(!f)return 2;
 int points[][2]={{0,0},{-86,-45},{-95,48},{90,40},{92,-48},{0,0}};
 for(int k=0;k<5;k++)for(int j=0;j<20;j++){
  float t=j<12?smooth01(j/12.f):1.f;int dx=(int)mix(points[k][0],points[k+1][0],t),dy=(int)mix(points[k][1],points[k+1][1],t);
  int denom=absval(dx)>absval(dy)?absval(dx):absval(dy);if(denom<110)denom=110;
  sample(f,dx*768/denom,dy*560/denom,0,0);
 }
 fclose(f);f=fopen("docs/countdown_demo.raw","wb");if(!f)return 3;
 for(int j=0;j<90;j++){
  int x,y;ambientGaze((UL)j*80+3700,&x,&y);
  int value=j<12?5:clamp(5-(j-12)/12,0,5);
  sample(f,x,y,value,j>=12);
 }
 fclose(f);return 0;
}
