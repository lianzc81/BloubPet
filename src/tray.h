/* Explorer notification area. The main layered window remains the single owner. */
#define TRAY_CALLBACK 0x804a
#define TRAY_SHOW_HIDE 820
#define TRAY_ABOUT 821
#define TRAY_EXIT 822
#define TRAY_CLICK_THROUGH 823
typedef struct{
 U size;H hwnd;U id,flags,callback;H icon;
 W tip[128];U state,stateMask;W info[256];U version;W infoTitle[64];U infoFlags;
 unsigned char guid[16];H balloonIcon;
} TRAYDATA;
/* Exact NOTIFYICONDATAW layout on the x64 target. */
_Static_assert(sizeof(TRAYDATA)==976,"notification icon structure size");
_Static_assert(__builtin_offsetof(TRAYDATA,tip)==40,"notification icon tip offset");
I(B,Shell_NotifyIconW,(U,TRAYDATA*));I(U,RegisterWindowMessageW,(const W*));
static H trayIcon;static U taskbarCreated;static UL trayLastTry=0,trayLastClick=0;
static void fillTrayData(TRAYDATA *d){
 *d=(TRAYDATA){0};d->size=sizeof(*d);d->hwnd=win;d->id=1;d->flags=1|2|4;d->callback=TRAY_CALLBACK;d->icon=trayIcon;
 append(d->tip,tr(S("BloubPet"),S("桌宠Bloub")));
}
static int trayAdd(void){
 if(!win||!trayIcon)return 0;
 TRAYDATA d;fillTrayData(&d);trayRegistered=p_Shell_NotifyIconW(0,&d)!=0;return trayRegistered;
}
static void trayRemove(void){
 if(!trayRegistered)return;
 TRAYDATA d;fillTrayData(&d);p_Shell_NotifyIconW(2,&d);trayRegistered=0;
}
static void trayPulse(UL now){
 if(trayRegistered||now-trayLastTry<10000)return;
 trayLastTry=now;
 if(!trayAdd()){if(clickThrough)setClickThrough(0);if(manualHidden){manualHidden=0;lastframe=-1;p_ShowWindow(win,4);setPetTimer(16);}}
}
static void trayExplorerRestart(void){
 trayRegistered=0;trayLastTry=p_GetTickCount64();
 if(!trayAdd()){if(clickThrough)setClickThrough(0);if(manualHidden){manualHidden=0;lastframe=-1;p_ShowWindow(win,4);setPetTimer(16);}}
}
static int trayPetHidden(void){return manualHidden||quietHidden||departAnim!=0;}
static int trayCanHide(void){
 return trayRegistered&&!manualHidden&&!departDialog&&!departAnim&&!timeDialog&&!aboutWindow&&!updateBusy&&!grabbed;
}
/* Separate manual hiding from fullscreen auto-hide so leaving fullscreen cannot
   accidentally undo a deliberate hide. Reopening the executable restores either. */
static void trayHidePet(void){
 if(!trayCanHide())return;
 if(lunchAnimating)stopLunch();
 resetClicks();softReset();lifeReset();gesture=0;react=-1;manualHidden=1;quietHidden=0;lastframe=-1;
 resetStretch();dismissStretchBadge();p_ShowWindow(win,0);setPetTimer(250);
}
static void trayToggle(void){if(trayPetHidden())revealPet();else trayHidePet();}
static int trayClickAllowed(UL now){
 if(trayLastClick&&now-trayLastClick<clickGap)return 0;
 trayLastClick=now;return 1;
}
static H buildTrayMenu(void){
 H m=p_CreatePopupMenu();if(!m)return 0;
 int hidden=trayPetHidden();
 p_AppendMenuW(m,hidden||trayCanHide()?0:1,TRAY_SHOW_HIDE,hidden?tr(S("Show BloubPet"),S("显示桌宠")):tr(S("Hide BloubPet"),S("隐藏桌宠")));
 p_AppendMenuW(m,(clickThrough?8:0)|(!clickThrough&&!canEnableClickThrough()?1:0),TRAY_CLICK_THROUGH,tr(S("Mouse pass-through"),S("鼠标穿透")));
 p_AppendMenuW(m,0x800,0,0);
 p_AppendMenuW(m,0,TRAY_ABOUT,tr(S("About"),S("关于")));
 p_AppendMenuW(m,0,TRAY_EXIT,tr(S("Exit"),S("退出")));
 return m;
}
static void trayMenu(void){
 if(menuBusy)return;
 H m=buildTrayMenu();if(!m)return;POINT p;
 if(!p_GetCursorPos(&p)){p_DestroyMenu(m);return;}
 p_SetForegroundWindow(win);menuBusy=1;
 U cmd=p_TrackPopupMenu(m,0x102,p.x,p.y,0,win,0);
 menuBusy=0;p_DestroyMenu(m);p_PostMessageW(win,0,0,0); /* allow dismissal on outside click */
 if(cmd==TRAY_SHOW_HIDE)trayToggle();
 else if(cmd==TRAY_CLICK_THROUGH)toggleClickThrough();
 else if(cmd==TRAY_ABOUT){if(aboutWindow)p_SetForegroundWindow(aboutWindow);else if(timeDialog)p_SetForegroundWindow(timeDialog);else if(!updateBusy&&!departAnim)about(win);}
 else if(cmd==TRAY_EXIT)p_DestroyWindow(win);
}
static void trayEvent(UL id,L event){
 if(id!=1)return;
 if(event==0x202){if(trayClickAllowed(p_GetTickCount64()))trayToggle();}
 else if(event==0x205||event==0x7b)trayMenu();
}
