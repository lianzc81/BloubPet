#include <stdio.h>
#include <assert.h>
#include "desk.c"
static U out[432*432];
static void settle(UL now){
 for(int i=1;i<=80;i++)softAdvance(now+i*8);
 assert(!softBusy());assert(soft.press.p==0&&soft.x.p==0&&soft.y.p==0);
}
static void edgeCheck(int w,int h){
 int area=0;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  U p=out[y*w+x],a=p>>24;
  assert((p&255)<=a&&((p>>8)&255)<=a&&((p>>16)&255)<=a);
  if(a>64)area++;
  /* No visible cut-off at the edges, including when the plush fibers stretch. */
  if(x==0||x==w-1||y==0||y==h-1)assert(a<96);
 }
 assert(area>w*h/10);
}
int main(void){
 softReset();assert(!softBusy());
 softDown(1000,120,120,1);softAdvance(1080);
 assert(soft.press.p>.02f&&soft.press.p<.095f);
 float sx=1,sy=1,ox=0,oy=0;softCompose(&sx,&sy,&ox,&oy);
 assert(sx>1.02f&&sy<.98f&&oy>0);
 softUp(1090,1);int crossed=0;
 for(int i=1;i<65;i++){softAdvance(1090+i*8);if(soft.press.p<0)crossed=1;}
 assert(crossed);settle(1610);
 /* Even a sub-frame click gets a visible spring response. */
 softDown(3000,0,0,1);softUp(3002,1);softAdvance(3034);
 assert(soft.press.p>.005f);settle(3040);
 /* Drag maintains cursor anchoring but native body lags opposite velocity. */
 softDown(4000,100,100,1);
 for(int i=1;i<=8;i++)softDrag(4000+i*16,100+i*16,100,100);
 softAdvance(4144);assert(soft.x.p<-.5f&&softAbs(soft.x.p)<=7.f);
 sx=sy=1;ox=oy=0;softCompose(&sx,&sy,&ox,&oy);
 assert(ox<-.5f&&sx>1&&sy<1);
 softUp(4150,0);crossed=0;
 for(int i=1;i<65;i++){softAdvance(4150+i*8);if(soft.x.p>0)crossed=1;}
 assert(crossed);settle(4670);
 /* Scaling a physical motion by DPI gives the same logical spring response. */
 float left[2];
 for(int k=0;k<2;k++){softReset();int scale=k?200:100;softDown(5000,0,0,1);
  for(int i=1;i<=8;i++)softDrag(5000+i*16,i*16*scale/100,0,scale);
  softAdvance(5144);left[k]=soft.x.p;
 }
 assert(softAbs(left[0]-left[1])<.001f);
 /* Header press and capture-loss paths should not leave visible deformation. */
 softReset();softDown(6000,0,0,0);softAdvance(6100);assert(!softBusy());
 softUp(6110,1);assert(!softBusy());softDown(7000,0,0,1);softAdvance(7070);softUp(7070,0);softAdvance(8070);assert(!softBusy());
 /* Native vector and full plush alpha rendering over all eight shapes.
    Hit both press and directional drag extremes, and both eye colors. */
 for(int mode=0;mode<2;mode++)for(int sh=0;sh<8;sh++)for(int k=0;k<3;k++){
  plush=mode;blackEyes=k&1;color=colorPrev=8;float e[2][9];
  for(int j=0;j<2;j++)matrixsingle(sh,3,0,0,j,e[j]);
  softReset();soft.press.p=k==0?.085f:0.f;soft.x.p=k==1?-6.f:0.f;soft.y.p=k==2?6.f:0.f;
  for(int sz=144;sz<=432;sz+=288){
   assert(renderInteractiveNative(out,sz,sz,shapeStart[sh],palette[color],e,1000,0,0));
   edgeCheck(sz,sz);
  }
 }
 puts("PASS: immediate squeeze, quick tap, underdamped rebound, drag lag, screen scale invariance, release/capture recovery, all 8 shapes with native flat/plush and both eye colors.");
 return 0;
}
