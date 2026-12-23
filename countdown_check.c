/* Exercise the actual settings command path with lightweight Win32 message stubs. */
#include "desk.c"
#include <assert.h>
#include <stdio.h>
static ST fakeTime={2026,12,0,31,20,47,30,0};
static UL fakeTick=2000;
static int hour=21,minute=0,nHours,nMinutes,saves,destroyed;
static void fakeLocalTime(ST *t){*t=fakeTime;}
static UL fakeTickCount(void){return fakeTick;}
static B fakeSave(const W*a,const W*b,const W*c,const W*d){(void)a;(void)b;(void)c;(void)d;saves++;return 1;}
static L fakeSend(H h,U m,UL w,L l){
 int *choice=h==(H)11?&hour:&minute;
 if(m==CB_ADDSTRING){int *n=h==(H)11?&nHours:&nMinutes;W* s=(W*)l;assert(s[0]=='0'+*n/10&&s[1]=='0'+*n%10&&!s[2]);return (*n)++;}
 if(m==CB_SETCURSEL){*choice=(int)w;return (L)w;}
 if(m==CB_GETCURSEL)return *choice;
 return 0;
}
static B fakeDestroy(H h){destroyed++;timeProc(h,2,0,0);return 1;}
static B fakeDelete(H h){(void)h;return 1;}
static L fakeDef(H h,U m,UL w,L l){(void)h;(void)m;(void)w;(void)l;return 0;}
void (*p_GetLocalTime)(ST*)=fakeLocalTime;
UL (*p_GetTickCount64)(void)=fakeTickCount;
B (*p_WritePrivateProfileStringW)(const W*,const W*,const W*,const W*)=fakeSave;
L (*p_SendMessageW)(H,U,UL,L)=fakeSend;
B (*p_DestroyWindow)(H)=fakeDestroy;
B (*p_DeleteObject)(H)=fakeDelete;
L (*p_DefWindowProcW)(H,U,UL,L)=fakeDef;
static void openSettings(void){timeDialog=(H)10;timeHour=(H)11;timeMinute=(H)12;}
int main(void){
 ini[0]='x';openSettings();
 fillTimeCombo(timeHour,24,18,0);fillTimeCombo(timeMinute,60,0,0);
 assert(nHours==24&&nMinutes==60&&hour==18&&minute==0);
 /* User sets a future target with the countdown initially hidden. */
 hour=21;minute=0;clockOn=0;timeProc(timeDialog,0x111,1,0);
 assert(clockOn&&endmin==1260&&clockValue==750&&saves==2&&destroyed==1&&!departPending);
 fakeTick+=1000;fakeTime.s++;pollClock(fakeTick);assert(clockValue==749);
 /* Cancel preserves existing timer and settings. */
 openSettings();hour=17;timeProc(timeDialog,0x111,2,0);
 assert(endmin==1260&&clockOn&&saves==2&&destroyed==2);
 /* Past time is tomorrow; no departure is triggered by changing the setting. */
 openSettings();hour=18;minute=0;timeProc(timeDialog,0x111,1,0);
 assert(clockValue==76349&&clockOn&&saves==4&&!departPending);
 /* Count through midnight, then cross the chosen time (including a skipped zero). */
 fakeTick+=1000;fakeTime=(ST){2027,1,0,1,0,0,0,0};pollClock(fakeTick);
 assert(clockValue==64800&&!departPending);
 fakeTick+=1000;fakeTime.h=17;fakeTime.m=59;fakeTime.s=59;pollClock(fakeTick);assert(clockValue==1);
 fakeTick+=2000;fakeTime.h=18;fakeTime.m=0;fakeTime.s=1;pollClock(fakeTick);assert(clockValue==0&&departPending);
 departPending=0;fakeTick+=1000;fakeTime.s=2;pollClock(fakeTick);assert(clockValue==86398&&!departPending);
 /* Invalid combo choice must not modify or close. */
 openSettings();hour=-1;minute=0;timeProc(timeDialog,0x111,1,0);assert(timeDialog&&saves==4);
 puts("PASS: 24 hours / 60 minutes; confirm enables and persists; cancel; tomorrow; midnight; crossing; invalid selection");
}
