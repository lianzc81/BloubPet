#include <stdio.h>
#include "desk.c"
#define N 216
static U out[288*288];
int main(void){
 FILE*f=fopen("life-preview.raw","wb");if(!f)return 1;
 lifeReset();plush=1;blackEyes=0;color=colorPrev=8;int sh=6,prevMood=0,face=0;UL faceAt=1000;
 for(int n=0;n<N;n++){
  UL now=1000+n*33,idle;int rest=0,near=0;
  if(n<55)idle=1000;
  else if(n<119)idle=45000+(n-55)*33;
  else if(n<160)idle=90000+(n-119)*33;
  else{idle=(n-160)*33;near=1;}
  int prevStage=life.stage;
  lifeUpdate(now,idle,1,0,rest,near);
  int m=lifeMood();if(m<0)m=near?4:0;
  if(m!=face){prevMood=face;face=m;faceAt=now;}
  float q=ease((float)clamp((int)(now-faceAt),0,450)/450.f);
  float e[2][9],a[9],b[9];for(int j=0;j<2;j++){matrixsingle(sh,prevMood,0,0,j,a);matrixsingle(sh,face,0,0,j,b);for(int k=0;k<9;k++)e[j][k]=mix(a[k],b[k],q);}
  int blink=lifeBlink(now-1000,0);if(life.openness<blink)blink=life.openness;
  if(!renderInteractiveNative(out,288,288,shapeStart[sh],palette[color],e,blink,0,0))return 2;
  fwrite(out,sizeof(U),288*288,f);
 }
 fclose(f);return 0;
}
