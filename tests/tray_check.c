/* Mock the native Shell_NotifyIcon path, Explorer restart and hidden state. */
#include "desk.c"
#include <stdio.h>
#include <assert.h>
static int adds,removes,showCalls,hideCalls,lastRate,fail,created,rows;
static U flags[5];static UL ids[5];static W labels[5][80];
static UL fakeTick=10000;
static int exstyle=0x80088,styleFail=0,styleWrites=0;static U error=0;
static int getStyle(H h,int index){assert(h==win&&index==EXSTYLE_INDEX);return exstyle;}
static int setStyle(H h,int index,int value){assert(h==win&&index==EXSTYLE_INDEX);if(styleFail){error=5;return 0;}int old=exstyle;exstyle=value;styleWrites++;return old;}
static void setError(U e){error=e;}
static U getError(void){return error;}
static B pos(H h,H a,int x,int y,int w,int t,U f){assert(h==win&&f==0x37);return 1;}
int (*p_GetWindowLongW)(H,int)=getStyle;int (*p_SetWindowLongW)(H,int,int)=setStyle;void (*p_SetLastError)(U)=setError;U (*p_GetLastError)(void)=getError;B (*p_SetWindowPos)(H,H,int,int,int,int,U)=pos;
static B notify(U op,TRAYDATA*d){
 assert(d->size==976&&d->hwnd==win&&d->id==1&&d->callback==TRAY_CALLBACK&&d->icon==trayIcon);
 assert(d->flags==7&&d->tip[0]!=0);if(op==0){adds++;return !fail;}assert(op==2);removes++;return 1;
}
static B show(H h,int n){assert(h==win);if(n==0)hideCalls++;else if(n==4)showCalls++;else assert(0);return 1;}
static UL timer(H h,UL id,U rate,H p){(void)p;assert(h==win&&id==1);lastRate=rate;return 1;}
static UL now(void){return fakeTick;}
static B save(const W*a,const W*b,const W*c,const W*d){(void)a;(void)b;(void)c;(void)d;return 1;}
static H makeMenu(void){created++;rows=0;return (H)5;}
static B menuRow(H h,U f,UL id,const W*t){assert(h==(H)5&&rows<5);flags[rows]=f;ids[rows]=id;int i=0;if(t)for(;i<79&&t[i];i++)labels[rows][i]=t[i];labels[rows++][i]=0;return 1;}
B (*p_Shell_NotifyIconW)(U,TRAYDATA*)=notify;
B (*p_ShowWindow)(H,int)=show;
UL (*p_SetTimer)(H,UL,U,H)=timer;
UL (*p_GetTickCount64)(void)=now;
B (*p_WritePrivateProfileStringW)(const W*,const W*,const W*,const W*)=save;
H (*p_CreatePopupMenu)(void)=makeMenu;
B (*p_AppendMenuW)(H,U,UL,const W*)=menuRow;
int main(void){
 win=(H)1;trayIcon=(H)2;
 assert(trayAdd()&&trayRegistered&&adds==1);assert(trayCanHide()&&!trayPetHidden());
 buildTrayMenu();assert(rows==5&&ids[0]==TRAY_SHOW_HIDE&&flags[0]==0&&ids[1]==TRAY_CLICK_THROUGH&&flags[1]==0&&flags[2]==0x800&&ids[3]==TRAY_ABOUT&&ids[4]==TRAY_EXIT&&labels[0][0]=='H');
 assert(!clickThrough&&setClickThrough(1)&&clickThrough&&exstyle==0x800a8);buildTrayMenu();assert(flags[1]==8);
 assert(setClickThrough(0)&&!clickThrough&&exstyle==0x80088&&styleWrites==2);
 styleFail=1;assert(!setClickThrough(1)&&!clickThrough&&exstyle==0x80088);styleFail=0;
 grabbed=1;assert(!setClickThrough(1));grabbed=0;assert(setClickThrough(1)&&clickThrough);
 trayHidePet();assert(manualHidden&&trayPetHidden()&&!quietHidden&&hideCalls==1&&lastRate==250&&!trayCanHide());
 buildTrayMenu();assert(labels[0][0]=='S'&&flags[0]==0);
 trayHidePet();assert(hideCalls==1);assert(trayClickAllowed(20000)&&!trayClickAllowed(20100)&&trayClickAllowed(21000));
 trayExplorerRestart();assert(trayRegistered&&adds==2&&manualHidden&&!showCalls);
 fail=1;trayExplorerRestart();assert(!trayRegistered&&adds==3&&!manualHidden&&showCalls==1&&lastRate==16&&!clickThrough&&exstyle==0x80088);
 assert(!setClickThrough(1));
 buildTrayMenu();assert(flags[0]==1);trayHidePet();assert(hideCalls==1);
 trayPulse(fakeTick+9999);assert(adds==3);fail=0;trayPulse(fakeTick+10001);assert(trayRegistered&&adds==4);
 quietHidden=1;assert(trayPetHidden());quietHidden=0;
 zh=1;buildTrayMenu();assert(labels[0][0]==0x9690); /* 隐 */
 trayRemove();assert(!trayRegistered&&removes==1);trayRemove();assert(removes==1);
 puts("PASS: x64 notification icon layout, add/delete, one-click hide, no duplicate hide, double-click debounce, Explorer restart and safe fallback on missing icon, bilingual quick menu; click-through toggle, style preservation, enable refusal, automatic input recovery on tray failure.");
}
