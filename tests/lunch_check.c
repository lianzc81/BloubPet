/* Verify both clocks, midnight/clock jumps, native dropdown confirmation and
   saved lunch choices with the actual app's message handler. */
#include "desk.c"
#include <assert.h>
#include <stdio.h>
static ST fakeTime={2026,12,0,24,11,29,58,0};
static UL fakeTick=1000;
static int picks[]={11,30,12,0},saves,destroyed,warning;
static void fakeLocal(ST*t){*t=fakeTime;}
static UL fakeNow(void){return fakeTick;}
static B fakeSave(const W*a,const W*b,const W*c,const W*d){(void)a;(void)b;(void)c;(void)d;saves++;return 1;}
static B fakeDestroy(H h){destroyed++;timeProc(h,2,0,0);return 1;}
static L fakeSend(H h,U m,UL w,L l){(void)w;(void)l;return m==CB_GETCURSEL?picks[(UL)h-11]:0;}
static B fakeDelete(H h){(void)h;return 1;}
static L fakeDef(H h,U m,UL w,L l){(void)h;(void)m;(void)w;(void)l;return 0;}
static int fakeMessage(H h,const W*t,const W*c,U f){(void)h;(void)t;(void)c;(void)f;warning++;return 1;}
void (*p_GetLocalTime)(ST*)=fakeLocal;
UL (*p_GetTickCount64)(void)=fakeNow;
B (*p_WritePrivateProfileStringW)(const W*,const W*,const W*,const W*)=fakeSave;
L (*p_SendMessageW)(H,U,UL,L)=fakeSend;
B (*p_DestroyWindow)(H)=fakeDestroy;
B (*p_DeleteObject)(H)=fakeDelete;
L (*p_DefWindowProcW)(H,U,UL,L)=fakeDef;
int (*p_MessageBoxW)(H,const W*,const W*,U)=fakeMessage;
static void at(int day,int h,int m,int s){fakeTick+=1000;fakeTime.day=day;fakeTime.h=h;fakeTime.m=m;fakeTime.s=s;pollClock(fakeTick);}
static void openLunch(void){timeDialog=(H)10;timeHour=(H)11;timeMinute=(H)12;timeEndHour=(H)13;timeEndMinute=(H)14;timeMode=1;}
int main(void){
 workDays=127; /* legacy daily clock cases */
 assert(!lunchOn&&lunchStart==690&&lunchEnd==720);
 ini[0]='x';openLunch();timeProc(timeDialog,0x111,1,0);
 assert(!lunchActive&&lunchOn&&lunchStart==690&&lunchEnd==720&&saves==3&&destroyed==1&&clockKind==1&&clockValue==2&&!lunchPending);
 at(24,11,29,59);assert(clockKind==1&&clockValue==1);
 at(24,11,30,1);assert(clockKind==2&&clockValue==1799&&lunchPending&&lunchActive);
 assert(mealAction(fakeTick,1)==MEAL_NONE&&mealAction(fakeTick,0)==MEAL_INTRO);
 startMeal(fakeTick,MEAL_INTRO);assert(lunchAnimating&&lunchMode==MEAL_INTRO);
 fakeTick+=LUNCH_INTRO_MS;stopLunch();
 assert(lunchActive&&!lunchAnimating&&lunchNextBite>fakeTick&&mealAction(fakeTick,0)==MEAL_NONE);
 assert(mealAction(lunchNextBite,0)==MEAL_BITE&&mealAction(lunchNextBite,1)==MEAL_NONE);
 lunchPending=0;at(24,11,30,2);assert(!lunchPending);
 at(24,11,29,59);at(24,11,30,1);assert(!lunchPending); // clock rollback doesn't replay
 clockOn=1;endmin=1080;resetDepartureClock();
 at(24,11,45,0);assert(clockKind==2&&clockValue==900);
 at(24,12,0,0);assert(clockKind==0&&clockValue==21600&&!lunchPending&&!lunchActive&&lunchEnding&&mealAction(fakeTick,0)==MEAL_OUTRO);lunchEnding=0;assert(mealAction(fakeTick+100000,0)==MEAL_NONE);
 at(24,18,0,1);assert(clockKind==0&&clockValue==0&&departPending);
 departPending=0;at(24,18,0,2);assert(clockKind==3&&clockValue==0);
 at(25,8,59,59);assert(clockKind==3&&clockValue==0);
 at(25,9,0,0);assert(clockKind==1&&clockValue==9000);
 at(25,11,29,59);assert(clockKind==1&&clockValue==1);
 at(25,11,30,0);assert(lunchPending&&clockKind==2&&clockValue==1800);
 lunchPending=0;at(25,12,1,0);assert(!lunchPending);
 clockOn=0;at(25,12,1,1);assert(clockKind==3&&clockValue==0);
 // Missed break after sleep, and enabling during break, do not replay stale events.
 resetLunchClock();at(26,12,20,0);assert(!lunchPending);
 resetLunchClock();at(27,11,45,0);assert(clockKind==2&&clockValue==900&&!lunchPending&&lunchActive&&mealAction(fakeTick+1500,0)==MEAL_BITE);
 // Invalid interval and cancel do not write or close until explicitly cancelled.
 openLunch();picks[2]=11;picks[3]=0;timeProc(timeDialog,0x111,1,0);assert(timeDialog&&warning==1&&saves==3);
 timeProc(timeDialog,0x111,2,0);assert(!timeDialog&&destroyed==2&&saves==3);
 openLunch();picks[0]=12;picks[1]=10;picks[2]=13;picks[3]=0;timeProc(timeDialog,0x111,1,0);assert(!timeDialog&&lunchStart==730&&lunchEnd==780&&saves==6&&destroyed==3);
 assert(!validLunch(-1,800)&&!validLunch(800,800)&&!validLunch(900,800)&&!validLunch(800,1440));
 // Both toggles off hides the header; work-only follows the chosen schedule.
 lunchOn=0;clockOn=0;at(27,20,0,0);assert(!clockVisible());
 clockOn=1;resetDepartureClock();at(27,20,1,0);assert(clockVisible()&&clockKind==3&&!departPending);
 at(28,8,59,59);assert(clockKind==3);at(28,9,0,0);assert(clockKind==0&&clockValue==32400);
 // Active lunch wins even when the scheduled workday has ended or not begun.
 lunchOn=1;startmin=540;endmin=735;lunchStart=730;lunchEnd=780;
 resetDepartureClock();resetLunchClock();
 at(28,12,9,59);assert(clockKind==1&&clockValue==1);
 at(28,12,10,0);assert(clockKind==2&&clockValue==3000&&lunchActive&&lunchPending);
 lunchPending=0;at(28,12,15,0);assert(clockKind==2&&clockValue==2700&&lunchActive&&departPending);
 departPending=0;at(28,12,30,0);assert(clockKind==2&&clockValue==1800&&lunchActive);
 resetDepartureClock();resetLunchClock();lunchActive=0;at(28,12,40,0);
 assert(clockKind==2&&clockValue==1200&&lunchActive&&!lunchPending&&!departPending);
 at(28,13,0,0);assert(clockKind==3&&!lunchActive&&lunchEnding);
 startmin=840;endmin=1080;resetLunchClock();resetDepartureClock();
 at(29,12,10,0);assert(clockKind==2&&clockValue==3000&&lunchActive);
 at(29,13,0,0);assert(clockKind==3&&!lunchActive);
 at(29,14,0,0);assert(clockKind==0&&clockValue==14400);
 // Default weekday schedule: no lunch or departure on Saturday/Sunday.
 workDays=62;startmin=540;endmin=1080;lunchStart=690;lunchEnd=720;clockOn=lunchOn=1;
 fakeTime.dow=6;resetDepartureClock();resetLunchClock();
 at(30,11,30,0);assert(clockKind==3&&dayPhase==3&&!lunchActive&&!lunchPending);
 at(30,18,1,0);assert(!departPending);
 fakeTime.dow=0;at(31,11,30,0);assert(clockKind==3&&!lunchActive);
 workDays|=1;refreshWorkDays();assert(clockKind==2&&dayPhase==2&&lunchActive&&!departPending);
 workDays&=~1;refreshWorkDays();assert(clockKind==3&&!lunchActive&&!lunchEnding);
 fakeTime.year=2027;fakeTime.month=1;fakeTime.dow=1;at(4,9,0,0);assert(clockKind==1&&dayPhase==1&&!departPending);
 at(4,11,30,0);assert(clockKind==2&&dayPhase==2&&lunchActive);
 at(4,12,0,0);assert(clockKind==0&&dayPhase==1&&!lunchActive);
 puts("PASS: persistent lunch state, repeated bites, outro, independent lunch and work timers, default interval, one-time crossing, rollback, next day, missed window, native confirm/cancel and valid/invalid time ranges.");
}
