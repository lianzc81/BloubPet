#include <stdio.h>
#include <assert.h>
#include "desk.c"
static U out[432*432];
static void verifyAlpha(int sz){
 int area=0;for(int i=0;i<sz*sz;i++){U p=out[i],a=p>>24;assert((p&255)<=a&&((p>>8)&255)<=a&&((p>>16)&255)<=a);if(a>64)area++;}
 assert(area>sz*sz/10);
}
int main(void){
 lifeReset();
 lifeUpdate(1000,0,1,0,0,0);assert(life.stage==LIFE_AWAKE&&life.openness==1000);
 int lo=life.sy,hi=life.sy,changes=0,previous=life.stamp;
 for(UL t=1050;t<9000;t+=50){lifeUpdate(t,0,1,0,0,0);if(life.sy<lo)lo=life.sy;if(life.sy>hi)hi=life.sy;if(previous!=life.stamp)changes++;previous=life.stamp;}
 assert(hi-lo>=12&&hi-lo<=20&&changes<75); /* tiny breathing, cache-friendly */
 lifeUpdate(44000,44000,1,0,0,0);assert(life.stage==LIFE_AWAKE);
 lifeUpdate(45000,45000,1,0,0,0);assert(life.stage==LIFE_DROWSY&&lifeMood()==14);
 lifeUpdate(45800,45800,1,0,0,0);assert(life.openness<500);
 lifeUpdate(48000,48000,1,0,0,0);assert(life.openness>600);
 lifeUpdate(90000,90000,1,0,0,0);assert(life.stage==LIFE_ASLEEP&&lifeMood()==15);
 lifeUpdate(91200,91200,1,0,0,0);assert(life.openness<=75);
 lifeUpdate(93000,0,1,0,0,1);assert(life.stage==LIFE_WAKING&&life.openness<=75);
 lifeUpdate(93480,480,1,0,0,1);assert(life.openness>300&&life.openness<850);
 lifeUpdate(94100,1100,1,0,0,1);assert(life.stage==LIFE_AWAKE&&life.openness==1000);
 /* Fixed expressions, meals and explicit clicks cannot be overridden. */
 lifeUpdate(200000,120000,0,0,0,0);assert(life.stage==LIFE_AWAKE&&life.openness==1000);
 lifeUpdate(201000,120000,1,1,0,0);assert(life.stage==LIFE_AWAKE&&life.openness==1000);
 lifeUpdate(202000,120000,1,0,0,0);assert(life.stage==LIFE_ASLEEP);
 lifeUpdate(202500,0,1,1,0,1);assert(life.stage==LIFE_AWAKE&&life.openness==1000);
 /* Rest schedule: only one small stretch per cooldown. Never during activity. */
 lifeReset();lifeUpdate(10000,9000,1,0,1,0);assert(life.relaxAt==10000);
 lifeUpdate(10600,9600,1,0,1,0);assert(life.sy>25&&life.openness<900);
 lifeUpdate(12000,11000,1,0,1,0);assert(!life.relaxAt);
 lifeUpdate(22000,12000,1,0,1,0);assert(!life.relaxAt);
 lifeUpdate(145000,10000,1,0,1,0);assert(life.relaxAt==145000);
 lifeUpdate(145050,0,1,0,1,1);assert(!life.relaxAt);
 /* Nonuniform blink spacing and smooth closure/recovery. */
 int soon=0;assert(lifeBlink(0,&soon)==1000&&!soon);
 assert(lifeBlink(3015,&soon)==1000&&soon);
 assert(lifeBlink(3115,&soon)<100&&soon);
 assert(lifeBlink(3245,&soon)==1000);
 assert(lifeBlink(3750,&soon)==1000&&!soon);
 /* Native pose and eyelids still render all shapes in classic and plush. */
 for(int mode=0;mode<2;mode++)for(int sh=0;sh<8;sh++)for(int i=0;i<3;i++){
  plush=mode;blackEyes=i==1;color=colorPrev=8;lifeReset();
  if(i==0){lifeUpdate(10000,9000,1,0,1,0);lifeUpdate(10600,9600,1,0,1,0);}
  else if(i==1){lifeUpdate(90000,90000,1,0,0,0);lifeUpdate(91200,91200,1,0,0,0);}
  else{lifeUpdate(45000,45000,1,0,0,0);lifeUpdate(45800,45800,1,0,0,0);}
  int mo=lifeMood();if(mo<0)mo=0;float e[2][9];for(int j=0;j<2;j++)matrixsingle(sh,mo,0,0,j,e[j]);
  assert(renderInteractiveNative(out,432,432,shapeStart[sh],palette[color],e,life.openness,0,0));verifyAlpha(432);
 }
 /* Four-click sequence has no intermediate orbit; a true triple still works. */
 resetClicks();react=-1;autoMoods=1;clickGap=330;
 interact(300000,40);interact(300140,40);interact(300280,40);flushMulti(300550);
 assert(react<0&&pendingMulti);interact(300570,40);assert(react<0&&mood==6&&!pendingMulti);
 flushMulti(301000);assert(react<0&&mood==6);
 resetClicks();interact(302000,40);interact(302140,40);interact(302280,40);flushMulti(302609);assert(react<0);flushMulti(302610);assert(react==ORBIT_REACTION);
 puts("PASS: subtle breathing, variable blink, rest stretch, causal drowsy/sleep/wake, fixed moods, native 8-shape flat/plush poses; four clicks never play orbit.");
 return 0;
}
