/* Exercise the actual settings command path with lightweight Win32 message stubs. */
#include "desk.c"
#include <assert.h>
#include <stdio.h>
static ST fakeTime={2026,12,0,31,20,47,30,0};
static UL fakeTick=2000;
static int hour=9,minute=0,endHour=21,endMinute=0,nHours,nMinutes,saves,destroyed;
static void fakeLocalTime(ST *t){*t=fakeTime;}
static UL fakeTickCount(void){return fakeTick;}
static B fakeSave(const W*a,const W*b,const W*c,const W*d){(void)a;(void)b;(void)c;(void)d;saves++;return 1;}
static L fakeSend(H h,U m,UL w,L l){
 int *choice=h==(H)11?&hour:h==(H)12?&minute:h==(H)13?&endHour:&endMinute;
 if(m==CB_ADDSTRING){int *n=h==(H)11?&nHours:&nMinutes;W* s=(W*)l;assert(s[0]=='0'+*n/10&&s[1]=='0'+*n%10&&!s[2]);return (*n)++;}
 if(m==CB_SETCURSEL){*choice=(int)w;return (L)w;}
 if(m==CB_GETCURSEL)return *choice;
 return 0;
}
static B fakeDestroy(H h){destroyed++;timeProc(h,2,0,0);return 1;}
static B fakeDelete(H h){(void)h;return 1;}
static int fakeMessage(H h,const W*t,const W*c,U f){(void)h;(void)t;(void)c;(void)f;return 1;}
int (*p_MessageBoxW)(H,const W*,const W*,U)=fakeMessage;
static L fakeDef(H h,U m,UL w,L l){(void)h;(void)m;(void)w;(void)l;return 0;}
void (*p_GetLocalTime)(ST*)=fakeLocalTime;
UL (*p_GetTickCount64)(void)=fakeTickCount;
B (*p_WritePrivateProfileStringW)(const W*,const W*,const W*,const W*)=fakeSave;
L (*p_SendMessageW)(H,U,UL,L)=fakeSend;
B (*p_DestroyWindow)(H)=fakeDestroy;
B (*p_DeleteObject)(H)=fakeDelete;
L (*p_DefWindowProcW)(H,U,UL,L)=fakeDef;
static void openSettings(void){timeDialog=(H)10;timeHour=(H)11;timeMinute=(H)12;timeEndHour=(H)13;timeEndMinute=(H)14;timeMode=0;}
int main(void){
 workDays=127; /* legacy daily clock cases */
 ini[0]='x';openSettings();
 fillTimeCombo(timeHour,24,9,0);fillTimeCombo(timeMinute,60,0,0);
 assert(nHours==24&&nMinutes==60&&hour==9&&minute==0);
 /* User sets a future end with the countdown initially hidden. */
 hour=9;minute=0;endHour=21;endMinute=0;clockOn=0;timeProc(timeDialog,0x111,1,0);
 assert(clockOn&&startmin==540&&endmin==1260&&clockValue==750&&saves==3&&destroyed==1&&!departPending);
 fakeTick+=1000;fakeTime.s++;pollClock(fakeTick);assert(clockValue==749);
 openSettings();hour=10;endHour=17;timeProc(timeDialog,0x111,2,0);
 assert(startmin==540&&endmin==1260&&clockOn&&saves==3&&destroyed==2);
 /* Past end now displays rest, not tomorrow. No departure on setting change. */
 openSettings();hour=9;endHour=18;timeProc(timeDialog,0x111,1,0);
 assert(clockValue==0&&clockKind==3&&clockOn&&saves==6&&!departPending);
 fakeTick+=1000;fakeTime=(ST){2027,1,0,1,0,0,0,0};pollClock(fakeTick);
 assert(clockKind==3&&!departPending);
 fakeTick+=1000;fakeTime.h=8;fakeTime.m=59;fakeTime.s=59;pollClock(fakeTick);assert(clockKind==3);
 fakeTick+=1000;fakeTime.h=9;fakeTime.m=0;fakeTime.s=0;pollClock(fakeTick);assert(clockKind==0&&clockValue==32400);
 fakeTick+=1000;fakeTime.h=17;fakeTime.m=59;fakeTime.s=59;pollClock(fakeTick);assert(clockValue==1);
 fakeTick+=2000;fakeTime.h=18;fakeTime.m=0;fakeTime.s=1;pollClock(fakeTick);assert(clockValue==0&&clockKind==0&&departPending);
 departPending=0;fakeTick+=1000;fakeTime.s=2;pollClock(fakeTick);assert(clockKind==3&&clockValue==0&&!departPending);
 /* Invalid/reversed ranges and cancel must not save. */
 openSettings();hour=19;endHour=18;timeProc(timeDialog,0x111,1,0);assert(timeDialog&&saves==6);
 hour=-1;timeProc(timeDialog,0x111,1,0);assert(timeDialog&&saves==6);
 timeProc(timeDialog,0x111,2,0);assert(!timeDialog&&startmin==540&&endmin==1080);
 /* Launch after shift, then change start/end, no stale departure. */
 resetDepartureClock();clockValue=-1;pollClock(fakeTick);assert(clockKind==3&&!departPending);
 openSettings();hour=18;minute=30;endHour=22;endMinute=0;timeProc(timeDialog,0x111,1,0);assert(startmin==1110&&endmin==1320&&clockKind==3&&saves==9);
 fakeTick+=1000;fakeTime.m=30;fakeTime.s=0;pollClock(fakeTick);assert(clockKind==0&&clockValue==12600);
 puts("PASS: work interval dropdowns, persistence, invalid range, cancel, launch after work, before start, start, departure crossing, next day, custom hours.");
}
