#include "desk.c"
#include <stdio.h>
#include <assert.h>
static H fg=(H)2,fgMon=(H)3;
static RECT fgRect={0,0,1920,1080};
static U owner=12;static int style=0,hideCalls,showCalls,rate,lastRate,iconic=0;
static const W* className=S("Chrome_WidgetWin_1");
static H getForeground(void){return fg;}
static U getOwner(H h,U*pid){(void)h;*pid=owner;return 1;}
static U ownPid(void){return 11;}
static int getClass(H h,W*w,int n){(void)h;int i=0;for(;i+1<n&&className[i];i++)w[i]=className[i];w[i]=0;return i;}
static B isIconic(H h){(void)h;return iconic;}
static int getStyle(H h,int i){(void)h;(void)i;return style;}
static H getMonitor(H h,U f){(void)f;return h==win?(H)3:fgMon;}
static B getInfo(H h,MONINFO*i){(void)h;i->monitor=(RECT){0,0,1920,1080};i->work=(RECT){0,0,1920,1040};return 1;}
static B getRect(H h,RECT*r){(void)h;*r=fgRect;return 1;}
static B show(H h,int n){assert(h==win);if(n==0)hideCalls++;else if(n==4)showCalls++;return 1;}
static UL timer(H h,UL id,U ms,H p){(void)p;assert(h==win&&id==1);rate++;lastRate=ms;return 1;}
static UL getTick(void){return 10000;}
H (*p_GetForegroundWindow)(void)=getForeground;
U (*p_GetWindowThreadProcessId)(H,U*)=getOwner;
U (*p_GetCurrentProcessId)(void)=ownPid;
int (*p_GetClassNameW)(H,W*,int)=getClass;
B (*p_IsIconic)(H)=isIconic;
int (*p_GetWindowLongW)(H,int)=getStyle;
H (*p_MonitorFromWindow)(H,U)=getMonitor;
B (*p_GetMonitorInfoW)(H,MONINFO*)=getInfo;
B (*p_GetWindowRect)(H,RECT*)=getRect;
B (*p_ShowWindow)(H,int)=show;
UL (*p_SetTimer)(H,UL,U,H)=timer;
UL (*p_GetTickCount64)(void)=getTick;
int main(void){
 win=(H)1;
 assert(foregroundFullscreen());
 assert(!fullscreenRect((RECT){0,0,1920,1040},(RECT){0,0,1920,1080},0));
 assert(!fullscreenRect(fgRect,fgRect,0x01c00000));
 assert(fullscreenRect((RECT){-1920,0,0,1080},(RECT){-1920,0,0,1080},0));
 fgMon=(H)4;assert(!foregroundFullscreen());fgMon=(H)3;
 owner=11;assert(!foregroundFullscreen());owner=12;
 className=S("WorkerW");assert(!foregroundFullscreen());className=S("Game");
 iconic=1;assert(!foregroundFullscreen());iconic=0;
 assert(quietTick(1000)&&quietHidden&&hideCalls==1);
 assert(quietTick(1100)&&hideCalls==1);
 assert(tickInterval(2100,0,0,1000)==250);setPetTimer(250);assert(lastRate==250&&rate==1);
 fgRect.bottom=1040;assert(!quietTick(1500)&&!quietHidden&&showCalls==1&&lastRate==16);
 fgRect.bottom=1080;quietOverride=4000;assert(!quietTick(2000)&&!quietHidden);
 assert(quietTick(4200)&&hideCalls==2);quietMode=0;assert(!quietTick(4250)&&showCalls==2);
 quietMode=1;menuBusy=1;assert(!quietTick(4800));menuBusy=0;
 assert(tickInterval(7000,0,0,1000)==50);
 assert(tickInterval(7000,1,0,1000)==16&&tickInterval(7000,0,1,1000)==16&&tickInterval(7000,0,0,40)==16);
 renderMotionAt=6900;assert(tickInterval(7000,0,0,1100)==16);
 dayPhase=1;assert(dayMood(0,1000,0)==1&&dayMood(14,40000,0)==0&&dayMood(11,1000,1)==11);
 dayPhase=2;assert(dayMood(15,100000,0)==4);
 dayPhase=3;assert(dayMood(0,1000,0)==0&&dayMood(14,30000,0)==15&&dayMood(13,30000,1)==13);
 manualHidden=1;assert(quietTick(9000)&&tickInterval(9000,0,0,1000)==250);quietMode=0;assert(quietTick(9100)&&manualHidden);
 puts("PASS: fullscreen monitor, framed maximize, other monitor, own window, shell, minimized, hide/restore, override, active menu, adaptive timer, daily emotion baseline.");
}
