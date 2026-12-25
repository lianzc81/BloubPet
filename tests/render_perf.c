/* Native rendering benchmark: Win32 presentation is stubbed, so time measures
   CPU rendering only, not Windows GUI/compositor or user PC utilization. */
#include <stdio.h>
#include <time.h>
#include "desk.c"
static U screen[VECTOR_MAX*(WINH*3)];static UL now=100000;static int frames=0;
static UL timeNow(void){return now;}
static B update(H a,H b,POINT*c,SIZE*d,H e,POINT*f,U g,BLEND*h,U i){(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;(void)i;frames++;return 1;}
UL (*p_GetTickCount64)(void)=timeNow;
B (*p_UpdateLayeredWindow)(H,H,POINT*,SIZE*,H,POINT*,U,BLEND*,U)=update;
static void bench(int pct,int mode,int active){
 petScale=pct;mainW=scaledFor(WID,pct);mainH=scaledFor(WINH,pct);mainSurface=screen;
 plush=mode;color=colorPrev=8;shape=shapeFrom=6;mood=moodFrom=0;
 lastframe=-1;oldBody=-1;lastLifeStamp=-1;lastTint=-1;lifeReset();softReset();
 clockOn=0;lunchOn=0;clockValue=-1;blackEyes=0;react=-1;gesture=0;morphing=0;
 now+=10000;moodAt=now-500;frames=0;
 clock_t start=clock();
 for(int i=0;i<240;i++){
  now+=active==1?16:active==2?80:50;
  lifeUpdate(now,active==2?120000:active?0:2000,1,active==1,0,0);
  int gx=active==1?((i*37)%1000)-500:0,gy=active==1?((i*19)%400)-200:0;
  int blink=lifeBlink(now%12000,0);if(life.openness<blink)blink=life.openness;showidle(gx,gy,blink);
 }
 double dur=(double)(clock()-start)/CLOCKS_PER_SEC;
 printf("%d%% %s %s: %.4f s, %d presented frames\n",pct,mode?"plush":"flat",active==2?"sleep":active?"gaze":"idle",dur,frames);
}
int main(void){
 for(int pct=100;pct<=150;pct+=25){
  bench(pct,0,0);bench(pct,1,0);bench(pct,1,1);
 }
 bench(300,1,0);bench(300,1,1);bench(125,1,2);bench(300,1,2);return 0;
}
