#include "desk.c"
#include <stdio.h>
#include <assert.h>
static ST fakeTime={2026,12,4,24,10,0,0,0};
static UL now=1000;
static U fakeIdle=0;
static int noInputApi=0,saved=0,rate=0,modified=0;static W menuStatus[96];
static void local(ST*t){*t=fakeTime;}
static B last(LASTINPUT*i){assert(i->size==sizeof(*i));i->time=(U)now-fakeIdle;return !noInputApi;}
static B save(const W*a,const W*b,const W*c,const W*d){(void)a;(void)b;(void)c;(void)d;saved++;return 1;}
static UL timer(H h,UL id,U ms,H p){(void)h;(void)id;(void)p;rate=ms;return 1;}
void (*p_GetLocalTime)(ST*)=local;
B (*p_GetLastInputInfo)(LASTINPUT*)=last;
B (*p_WritePrivateProfileStringW)(const W*,const W*,const W*,const W*)=save;
UL (*p_SetTimer)(H,UL,U,H)=timer;
static UL getTime(void){return now;}
UL (*p_GetTickCount64)(void)=getTime;
static B modify(H menu,U pos,U flags,UL id,const W*s){assert(menu==stretchStatusMenu&&pos==0&&flags==0x401&&id==0);int i=0;for(;i<95&&s[i];i++)menuStatus[i]=s[i];menuStatus[i]=0;modified++;return 1;}
B (*p_ModifyMenuW)(H,U,U,UL,const W*)=modify;
static int eq(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static void expect(const W*en,const W*cn){W text[96];zh=0;stretchStatusText(text);assert(eq(text,en));zh=1;stretchStatusText(text);assert(eq(text,cn));zh=0;}
static void pulse(int seconds){for(int i=0;i<seconds;i++){now+=1000;pollStretch(now);}}
int main(void){
 assert(!stretchOn&&stretchMinutes==60);expect(S("Reminder off"),S("提醒已关闭"));
 assert(validStretchMinutes(1)==60&&validStretchMinutes(90)==90);
 ini[0]='x';applyStretchSetting(30,1);assert(stretchOn&&stretchMinutes==30&&saved==2);
 expect(S("Starting timer…"),S("准备计时…"));pollStretch(now);expect(S("Next reminder: 30:00"),S("下次提醒：30:00"));pulse(1799);assert(stretchElapsed==1799000&&!stretchPending&&!gesture);expect(S("Next reminder: 0:01"),S("下次提醒：0:01"));
 menuBusy=1;pulse(1);assert(stretchPending&&!gesture);expect(S("Due: waiting for a suitable moment"),S("已到时间，等待提醒"));
 menuBusy=0;pulse(1);assert(!stretchPending&&stretchElapsed==0&&gesture==STRETCH_GESTURE&&mood==4&&gestureAt==now);
 gesture=0;pulse(30);assert(stretchElapsed==30000);expect(S("Next reminder: 29:30"),S("下次提醒：29:30"));
 fakeIdle=300000;pulse(1);assert(!stretchElapsed&&!stretchPending);expect(S("Paused: resting"),S("暂停：休息中"));
 fakeIdle=0;pulse(2);assert(stretchElapsed==1000);
 now+=300000;pollStretch(now);assert(!stretchElapsed);
 fakeTime.dow=6;pulse(1);assert(!stretchElapsed&&!stretchPending);expect(S("Paused: outside work hours"),S("暂停：非工作时段"));
 fakeTime.dow=4;fakeTime.h=19;pulse(1);assert(!stretchElapsed);
 fakeTime.h=11;fakeTime.m=45;lunchOn=1;pulse(1);assert(!stretchElapsed);expect(S("Paused: lunch break"),S("暂停：午饭时间"));
 lunchOn=0;fakeTime.h=10;pulse(2);assert(stretchElapsed==1000);
 quietHidden=1;pulse(1);assert(!stretchElapsed);quietHidden=0;
 noInputApi=1;pulse(1);assert(!stretchElapsed);expect(S("Paused: activity unavailable"),S("暂停：无法读取电脑活动"));noInputApi=0;
 stretchStatusMenu=(H)6;menuBusy=1;now+=1000;refreshStretchMenuStatus(stretchStatusMenu);assert(modified==1&&eq(menuStatus,S("Next reminder: 30:00")));now+=1000;refreshStretchMenuStatus(stretchStatusMenu);assert(modified==2&&eq(menuStatus,S("Next reminder: 29:59")));menuBusy=0;stretchStatusMenu=0;
 assert(idleAge(0x100000005ULL,0xfffffffbU)==10);
 applyStretchSetting(90,0);assert(!stretchOn&&stretchMinutes==90&&saved==4);
 UL before=stretchElapsed;beginStretch(now);assert(gesture==STRETCH_GESTURE&&stretchElapsed==before&&!stretchOn);
 float sx,sy,ox,oy;gesturePose(STRETCH_GESTURE,0,&sx,&sy,&ox,&oy);assert(sx==1&&sy==1&&ox==0&&oy==0);
 gesturePose(STRETCH_GESTURE,220,&sx,&sy,&ox,&oy);assert(oy<-12);
 gesturePose(STRETCH_GESTURE,700,&sx,&sy,&ox,&oy);assert(oy<-15);
 gesturePose(STRETCH_GESTURE,STRETCH_BOUNCE_MS+1000,&sx,&sy,&ox,&oy);assert(sy>1.18f&&sx<.95f&&stretchBlink(STRETCH_BOUNCE_MS+1000)<300);
 gesturePose(STRETCH_GESTURE,STRETCH_DURATION,&sx,&sy,&ox,&oy);assert(sx==1&&sy==1&&ox==0&&oy==0&&stretchBlink(STRETCH_DURATION)==1000);
 clockOn=lunchOn=0;clockValue=-1;assert(stretchBadgeActive&&clockVisible()&&headerKind()==4);
 updateStretchBadge(now+200);assert(headerValue()==1&&stretchBadgeActive);
 updateStretchBadge(now+9999);assert(stretchBadgeActive);
 updateStretchBadge(now+10000);assert(!stretchBadgeActive&&!clockVisible());
 clockOn=1;clockKind=0;clockValue=123;showStretchBadge(now);assert(headerKind()==4);
 dismissStretchBadge();assert(headerKind()==0&&headerValue()==123&&clockVisible());
 puts("PASS: configurable continuous-use timer, deferred interaction, no catch-up after sleep/absence, weekend/after-work/lunch/fullscreen suppression, input tick wrap, independent preview and continuous stretch pose; bilingual countdown and pause reasons refresh on submenu opening.");
}
