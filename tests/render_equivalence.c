#include <stdio.h>
#include "desk.c"
static U out[VECTOR_MAX*VECTOR_MAX],screen[VECTOR_MAX*(WINH*3)];
static UL now=100000;
static UL timeNow(void){return now;}
static B update(H a,H b,POINT*c,SIZE*d,H e,POINT*f,U g,BLEND*h,U i){return 1;}
UL (*p_GetTickCount64)(void)=timeNow;B (*p_UpdateLayeredWindow)(H,H,POINT*,SIZE*,H,POINT*,U,BLEND*,U)=update;
static UL hash(UL a,const U*p,int n){for(int i=0;i<n;i++){a^=p[i];a*=1099511628211ULL;}return a;}
int main(void){
 UL sum=1469598103934665603ULL;
 for(int mode=0;mode<2;mode++)for(int sh=0;sh<8;sh++)for(int s=0;s<3;s++){
  plush=mode;color=colorPrev=(sh+s)%12;blackEyes=s&1;
  int sz=s==0?144:s==1?180:432;float e[2][9];for(int j=0;j<2;j++)matrixsingle(sh,(sh+s)%16,110,-50,j,e[j]);
  if(!renderPoseNative(out,sz,sz,shapeStart[sh],palette[color],e,1000,1.f+(s-1)*.07f,1.f-(s-1)*.05f,(float)(s-1)*3.f,2.f))return 1;
  sum=hash(sum,out,sz*sz);
  if(!renderPoseNative(out,sz,sz,transitionStart[sh][(sh+1)%8]+13,palette[color],e,630,1,1,0,0))return 2;
  sum=hash(sum,out,sz*sz);
 }
 printf("native body/eyes checksum: %016llx\n",sum);
 UL gui=1469598103934665603ULL;
 for(int k=0;k<3;k++){
  petScale=100+k*25;mainW=scaledFor(WID,petScale);mainH=scaledFor(WINH,petScale);mainSurface=screen;
  shape=shapeFrom=6;color=colorPrev=8;plush=1;clockOn=1;clockKind=0;clockValue=3500;lastframe=-1;lastLifeStamp=-1;lastTint=-1;lifeReset();softReset();
  now+=10000;mood=moodFrom=0;moodAt=now-500;gesture=0;react=-1;morphing=0;blackEyes=0;
  for(int i=0;i<30;i++){now+=50;lifeUpdate(now,2000,1,0,0,0);if(i%10==0){clockValue--;lastframe=-1;}showidle((i%3)*3,0,1000);gui=hash(gui,mainSurface,mainW*mainH);}
 }
 printf("rendered native body + clock checksum: %016llx\n",gui);
 return 0;
}
