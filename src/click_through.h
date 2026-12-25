/* Native layered-window input transparency. The setting is deliberately
   session-local: a fresh launch always starts clickable. The tray is the
   reversible control before any mouse-through style may be enabled. */
#define CLICK_THROUGH_CMD 21
#define PASS_STYLE 0x20 /* WS_EX_TRANSPARENT on a WS_EX_LAYERED window */
#define EXSTYLE_INDEX (-20)
I(int,SetWindowLongW,(H,int,int));
static int canEnableClickThrough(void){
 return trayRegistered&&!grabbed&&!departDialog&&!departAnim&&!timeDialog&&!aboutWindow&&!updateBusy;
}
static int setClickThrough(int on){
 on=on!=0;
 if(!win||(on&&!canEnableClickThrough()))return 0;
 if(clickThrough==on)return 1;
 p_SetLastError(0);int style=p_GetWindowLongW(win,EXSTYLE_INDEX);
 if(!style&&p_GetLastError())return 0;
 int next=on?(style|PASS_STYLE):(style&~PASS_STYLE);
 if(next!=style){
  p_SetLastError(0);int before=p_SetWindowLongW(win,EXSTYLE_INDEX,next);
  if(!before&&p_GetLastError())return 0;
  /* Preserve layering, topmost, tool-window and all other flags. Verify the
     actual style rather than showing a false checkbox if the OS rejects it. */
  p_SetWindowPos(win,0,0,0,0,0,0x37);
  int applied=p_GetWindowLongW(win,EXSTYLE_INDEX);
  if(((applied&PASS_STYLE)!=0)!=on)return 0;
 }
 clickThrough=on;
 resetClicks();softReset();if(!on){lastCursor.x=-99999;nearState=hoverState=contactState=0;}
 return 1;
}
static void toggleClickThrough(void){
 if(!setClickThrough(!clickThrough))p_MessageBoxW(win,tr(S("The mouse-through mode could not be changed. Use the system tray or restart BloubPet."),S("无法切换鼠标穿透，请通过系统托盘操作或重新启动桌宠。")),tr(S("BloubPet"),S("桌宠Bloub")),0x30);
}
