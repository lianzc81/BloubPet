/* Exercise the actual duplicate-instance acquisition and departure completion. */
#include "desk.c"
#include <assert.h>
#include <stdio.h>
static int mode,calls,closed,slept,restored,shown,foreground,resetError,unresponsive;
static int kills,sets,animDestroyed,mainDestroyed,restartFails,warning;
static U fakeError=0;
static const H mainWindow=(H)7,animWindow=(H)8,leaseHandle=(H)9;
static void setError(U n){assert(n==0);fakeError=n;resetError++;}
static H mutex(H a,B b,const W*name){(void)a;(void)b;assert(name[0]=='L');calls++;if(mode==4){fakeError=5;return 0;}if(mode==2||mode==3||mode==1||(mode==5&&calls<4))fakeError=183;return leaseHandle;}
static U getError(void){return fakeError;}
static H findWindow(const W*a,const W*b){(void)a;(void)b;return mode==2||mode==3||mode==6?mainWindow:0;}
static B closeHandle(H h){assert(h==leaseHandle);closed++;return 1;}
static void delay(U t){assert(t==100);slept++;}
static L ping(H h,U m,UL w,L l,U f,U ms,UL*out){(void)w;(void)l;(void)f;assert(h==mainWindow&&m==0&&ms==1200);*out=0;return !unresponsive;}
static B post(H h,U m,UL w,L l){(void)w;(void)l;assert(h==mainWindow&&m==RESTORE_PET);restored++;return 1;}
static B show(H h,int m){assert(h==mainWindow&&m==4);shown++;return 1;}
static B foregroundWindow(H h){assert(h==mainWindow);foreground++;return 1;}
static UL timer(H h,UL id,U ms,H proc){(void)proc;assert(h==mainWindow&&id==1&&ms==16);sets++;return restartFails?0:1;}
static B kill(H h,UL id){assert(h==animWindow&&id==2);kills++;return 1;}
static B destroy(H h){if(h==animWindow)animDestroyed++;else if(h==mainWindow)mainDestroyed++;else assert(0);return 1;}
static H selectObject(H dc,H obj){(void)dc;(void)obj;return 0;}
static B deleteObject(H h){(void)h;return 1;}
static B deleteDC(H h){(void)h;return 1;}
static int message(H h,const W*t,const W*c,U f){(void)h;(void)t;(void)c;(void)f;warning++;return 1;}
void (*p_SetLastError)(U)=setError;
H (*p_CreateMutexW)(H,B,const W*)=mutex;
U (*p_GetLastError)(void)=getError;
H (*p_FindWindowW)(const W*,const W*)=findWindow;
B (*p_CloseHandle)(H)=closeHandle;
void (*p_Sleep)(U)=delay;
L (*p_SendMessageTimeoutW)(H,U,UL,L,U,U,UL*)=ping;
B (*p_PostMessageW)(H,U,UL,L)=post;
B (*p_ShowWindowAsync)(H,int)=show;
B (*p_ShowWindow)(H,int)=show;
B (*p_SetForegroundWindow)(H)=foregroundWindow;
UL (*p_SetTimer)(H,UL,U,H)=timer;
B (*p_KillTimer)(H,UL)=kill;
B (*p_DestroyWindow)(H)=destroy;
H (*p_SelectObject)(H,H)=selectObject;
B (*p_DeleteObject)(H)=deleteObject;
B (*p_DeleteDC)(H)=deleteDC;
int (*p_MessageBoxW)(H,const W*,const W*,U)=message;
static void reset(int m){mode=m;calls=closed=slept=restored=shown=foreground=resetError=0;singleInstance=0;fakeError=183;unresponsive=m==3;}
int main(void){
 reset(0);assert(openSingleton()==INSTANCE_READY&&singleInstance==leaseHandle&&resetError==1&&!closed);
 reset(1);assert(openSingleton()==INSTANCE_LOCKED&&calls==20&&closed==20&&slept==19);
 reset(2);assert(openSingleton()==INSTANCE_RESTORED&&closed==1&&restored==1&&shown==1&&foreground==1);
 reset(3);assert(openSingleton()==INSTANCE_LOCKED&&closed==1&&!restored&&!shown);
 reset(4);assert(openSingleton()==INSTANCE_FAILED&&calls==1&&!closed);
 reset(5);assert(openSingleton()==INSTANCE_READY&&calls==4&&closed==3&&slept==3);
 reset(6);assert(openSingleton()==INSTANCE_RESTORED&&closed==1&&shown==1); // legacy window without mutex
 win=mainWindow;departAnim=animWindow;departPreview=0;finishDeparture();
 assert(!departAnim&&kills==1&&animDestroyed==1&&mainDestroyed==1&&sets==0);
 departAnim=animWindow;departPreview=1;finishDeparture();
 assert(!departAnim&&kills==2&&animDestroyed==2&&mainDestroyed==1&&sets==1&&shown==2);
 departAnim=animWindow;restartFails=1;finishDeparture();
 assert(!departAnim&&kills==3&&animDestroyed==3&&mainDestroyed==2&&sets==2&&warning==1);
 puts("PASS: restore running/legacy window, reject unresponsive or orphan lock, retry until previous exit, clear stale last error, close actual departure, resume preview, fail visibly if timer cannot restart.");
}
