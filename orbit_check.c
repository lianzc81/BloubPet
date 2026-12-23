#include <stdio.h>
#include "desk.c"
static U buf[WID*WINH];
static void save(FILE*f){for(int i=0;i<WID*TOPPAD;i++)canvas[i]=0;for(int i=0;i<WID*WID;i++)canvas[WID*TOPPAD+i]=pixels[i];drawclock();fwrite(canvas,sizeof(U),WID*WINH,f);}
int main(void){
 canvas=buf;clockOn=1;clockValue=remain(16,45,6,1080);
 float e[9];eyeColor=0xf4f8ff;
 if(!decode(shapeStart[0],body))return 1;
 FILE*f=fopen("orbit_preview.raw","wb");if(!f)return 2;
 for(int j=0;j<3;j++){
  int dx=j==0?60:j==1?700:-700,dy=j==0?-45:200;
  attention=gazeTarget(j==2,dx,dy);for(int i=0;i<WID*WID;i++)pixels[i]=tintBody(body[i],palette[0]);
  for(int k=0;k<2;k++){matrixsingle(0,0,j==0?420:j==1?768:-768,j==0?-250:250,k,e);rendereye(e,1000);}save(f);
 }
 for(int k=0;k<(int)reactions[ORBIT_REACTION].count;k+=4){if(!decode(reactions[ORBIT_REACTION].start+k,pixels))return 3;save(f);}
 fclose(f);return 0;
}
