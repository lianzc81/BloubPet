#include <stdio.h>
#include "desk.c"
int main(void){
 static U buf[WID*WINH];canvas=buf;clockOn=1;clockValue=3840;
 float e[9];if(!decode(shapeStart[0],body))return 1;
 FILE*f=fopen("glance_preview.raw","wb");if(!f)return 2;
 UL ts[]={0,5000,12200,19400,28000,35800};
 for(int j=0;j<6;j++){
  int ax,ay;ambientGaze(ts[j],&ax,&ay);
  for(int i=0;i<WID*WID;i++)pixels[i]=tintBody(body[i],palette[0]);
  for(int k=0;k<2;k++){matrixsingle(0,0,displayGaze(ax,768,0),displayGaze(ay,200,0),k,e);rendereye(e,1000);}
  presentClock();for(int i=0;i<WID*WID;i++)canvas[WID*TOPPAD+i]=pixels[i];
  fwrite(canvas,sizeof(U),WID*WINH,f);
 }
 fclose(f);return 0;
}
