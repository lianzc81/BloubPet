#include <stdio.h>
#include <assert.h>
#include "desk.c"
static int storedAuto=-1,storedFixed=-1;
static int eq(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static U readPref(const W*s,const W*k,int def,const W*p){
 if(eq(k,S("autoMoods")))return storedAuto<0?(U)def:(U)storedAuto;
 if(eq(k,S("fixedMood")))return storedFixed<0?(U)def:(U)storedFixed;
 assert(0);return 0;
}
static B savePref(const W*s,const W*k,const W*v,const W*p){
 int n=0;while(*v)n=n*10+*v++-'0';
 if(eq(k,S("autoMoods")))storedAuto=n;
 else if(eq(k,S("fixedMood")))storedFixed=n;
 else assert(0);
 return 1;
}
U (*p_GetPrivateProfileIntW)(const W*,const W*,int,const W*)=readPref;
B (*p_WritePrivateProfileStringW)(const W*,const W*,const W*,const W*)=savePref;
int main(void){
 ini[0]='x';ini[1]=0;loadMoodPreference();assert(autoMoods&&mood==0);
 storedAuto=0;loadMoodPreference();assert(!autoMoods&&fixedMood==0&&mood==0);
 storedFixed=999;loadMoodPreference();assert(fixedMood==0&&mood==0);
 for(int i=0;i<MOOD_COUNT;i++){
  chooseMoodMode(i,1000);assert(!autoMoods&&fixedMood==i&&mood==i&&storedAuto==0&&storedFixed==i);
  mood=moodFrom=0;loadMoodPreference();assert(mood==i&&moodFrom==i&&!autoMoods);
 }
 chooseMoodMode(4,2000);
 /* Idle, schedule and ordinary hover do not replace a chosen face. */
 RECT r={0,0,144,144};POINT far={300,72},near={72,72};
 lastMotion=2000;lastCursor.x=-99999;
 for(int mode=0;mode<2;mode++){tracking=mode;for(int phase=0;phase<4;phase++){
  setDayPhase(phase,10000+phase*100000);
  moodTick(20000+phase*100000,far,r);moodTick(80000+phase*100000,far,r);
  assert(mood==4);
 }}
 resetClicks();interact(500000,50);assert(mood==3&&fixedMood==4);
 gesture=0;restoreFixedMood(502199);assert(mood==3);restoreFixedMood(502200);assert(mood==4);
 resetClicks();interact(510000,50);interact(510100,50);flushMulti(510100+clickGap);assert(mood==10);
 restoreFixedMood(moodHold);assert(mood==4);
 resetClicks();interact(520000,50);interact(520100,50);interact(520200,50);assert(react<0&&pendingMulti);flushMulti(520200+clickGap);assert(react==ORBIT_REACTION&&mood==5);
 restoreFixedMood(moodHold);assert(mood==5);react=-1;restoreFixedMood(moodHold);assert(mood==4);
 resetClicks();interact(530000,50);interact(530100,50);interact(530200,50);assert(react<0&&pendingMulti);interact(530300,50);assert(mood==6&&react<0&&!pendingMulti);gesture=0;restoreFixedMood(moodHold);assert(mood==4);
 interact(540000,600);assert(mood==13);gesture=0;restoreFixedMood(moodHold);assert(mood==4);
 for(int mode=0;mode<2;mode++){
  UL t=550000+mode*10000;tracking=mode;lastCursor.x=-99999;lastMotion=t;eventAt=0;setMood(4,0,t-1000);
  moodTick(t,far,r);moodTick(t+16,near,r);assert(mood==8);restoreFixedMood(moodHold);assert(mood==4);
 }
 chooseMoodMode(-1,600000);assert(autoMoods&&storedAuto==1&&storedFixed==4);
 loadMoodPreference();assert(autoMoods&&mood==0&&fixedMood==4);
 puts("PASS: all 16 fixed preferences persist, legacy migrated, both tracking modes & schedules, click/hold/orbit/rapid-approach return to selected face, auto restored.");
 return 0;
}
