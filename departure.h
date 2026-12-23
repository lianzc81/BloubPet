/* Native layered commute picker and a short, independent desktop animation. */
#include "departure_assets.h"
#define DPW 440
#define DPH 500
#define DAW 440
#define DAH 220
typedef struct{U size;RECT monitor,work;U flags;} MONINFO;
I(H,MonitorFromWindow,(H,U));I(B,GetMonitorInfoW,(H,MONINFO*));
static H departDialog,departAnim,departDC,departDIB,departOld,departLogicalDIB;
static U *departBits,*departSurface;
static int depScale=100,depW,depH;
static int depFitScale(int desired,int w,int h,RECT r){
 int a=(r.right-r.left-16)*100/w,b=(r.bottom-r.top-16)*100/h;
 int max=a<b?a:b;return clamp(desired,25,max>=25?max:25);
}
static U departSprite[240*160],departPet[WID*WID];
static int departFocus=-1,departPreview=0,departMode=-1,menuBusy=0;
static UL departAt;
static POINT departOrigin,departPetCenter;
static RECT departMonitor;
static int depDecode(const U *r,U count,U *out,U n){
 U at=0;
 for(U i=0;i+1<count;i+=2){if(r[i]>n-at)return 0;for(U j=0;j<r[i];j++)out[at++]=r[i+1];}
 return at==n;
}
#define DEP_DECODE(a,b,n) depDecode(a,sizeof(a)/sizeof((a)[0]),b,n)
static int departHit(int x,int y){
 if(x>=403&&x<=426&&y>=13&&y<=36)return 4;
 if(x>=151&&x<=289&&y>=453&&y<=486)return 4;
 for(int i=0;i<4;i++){int l=18+(i%2)*208,t=157+(i/2)*145;if(x>=l&&x<l+196&&y>=t&&y<t+135)return i;}
 return -1;
}
static RECT monitorRect(int work){
 MONINFO info={0};info.size=sizeof(info);
 H mon=p_MonitorFromWindow(win,2);
 if(mon&&p_GetMonitorInfoW(mon,&info))return work?info.work:info.monitor;
 RECT r={p_GetSystemMetrics(76),p_GetSystemMetrics(77),0,0};r.right=r.left+p_GetSystemMetrics(78);r.bottom=r.top+p_GetSystemMetrics(79);return r;
}
static int depDib(int w,int h){
 H dc=p_GetDC(0);departDC=p_CreateCompatibleDC(dc);
 BI bi={0};bi.size=sizeof(bi);depW=scaledFor(w,depScale);depH=scaledFor(h,depScale);bi.width=depW;bi.height=-depH;bi.planes=1;bi.bits=32;
 departDIB=p_CreateDIBSection(dc,&bi,0,(void**)&departSurface,0,0);
 if(depW==w&&depH==h)departBits=departSurface;else{bi.width=w;bi.height=-h;departLogicalDIB=p_CreateDIBSection(dc,&bi,0,(void**)&departBits,0,0);}
 p_ReleaseDC(0,dc);
 if(!departDC||!departDIB||!departSurface||!departBits)return 0;
 departOld=p_SelectObject(departDC,departDIB);return departOld&&departOld!=(H)(L)-1;
}
static void depRelease(void){
 if(departDC&&departOld)p_SelectObject(departDC,departOld);
 if(departDIB)p_DeleteObject(departDIB);if(departLogicalDIB)p_DeleteObject(departLogicalDIB);if(departDC)p_DeleteDC(departDC);
 departDC=departDIB=departOld=departLogicalDIB=0;departBits=departSurface=0;
}
static int depPresent(H hwnd,int w,int h,POINT *pos){
 if(departBits!=departSurface)scalePixels(departBits,w,h,departSurface,depW,depH);SIZE s={depW,depH};POINT src={0,0};BLEND blend={0,0,255,1};return p_UpdateLayeredWindow(hwnd,0,pos,&s,departDC,&src,0,&blend,2);
}
static void drawDepartDialog(void){
 if(!departDialog||!departBits)return;
 if(!(zh?DEP_DECODE(departDialog1,departBits,DPW*DPH):DEP_DECODE(departDialog0,departBits,DPW*DPH)))return;
 if(departFocus>=0&&departFocus<4){
  int x=18+208*(departFocus%2),y=157+145*(departFocus/2);
  for(int i=4;i<192;i++){departBits[(y+2)*DPW+x+i]=0xffa0b4cc;departBits[(y+132)*DPW+x+i]=0xffa0b4cc;}
  for(int i=7;i<128;i++){departBits[(y+i)*DPW+x+2]=0xffa0b4cc;departBits[(y+i)*DPW+x+193]=0xffa0b4cc;}
 }
 if(departFocus==4)for(int i=158;i<282;i++)departBits[483*DPW+i]=0xffa0b4cc;
 depPresent(departDialog,DPW,DPH,0);
}
static void closeDepartureDialog(void){
 if(departDialog){H h=departDialog;departDialog=0;p_DestroyWindow(h);}
 depRelease();p_EnableWindow(win,1);lastframe=-1;
}
static void startDeparture(int mode);
static L departureProc(H h,U msg,UL w,L l){
 if(msg==0x200){int a=departHit(unscaledFor((short)l,depScale),unscaledFor((short)(l>>16),depScale));if(a!=departFocus){departFocus=a;drawDepartDialog();}return 0;}
 if(msg==0x202){int a=departHit(unscaledFor((short)l,depScale),unscaledFor((short)(l>>16),depScale));if(a>=0){closeDepartureDialog();if(a<4)startDeparture(a);}return 0;}
 if(msg==0x100){
  if(w==27){closeDepartureDialog();return 0;}
  if(w==13||w==32){int a=departFocus;closeDepartureDialog();if(a>=0&&a<4)startDeparture(a);return 0;}
  if(w==9||w==39||w==40||w==37||w==38){
   int step=(w==37||w==38)?-1:1;
   departFocus=(departFocus<0?0:(departFocus+step+5)%5);drawDepartDialog();return 0;
  }
 }
 if(msg==0x10){closeDepartureDialog();return 0;}
 return p_DefWindowProcW(h,msg,w,l);
}
static void showDepartureDialog(int preview){
 if(departDialog||departAnim)return;
 departPreview=preview;departFocus=-1;resetClicks();
 RECT r=monitorRect(1);depScale=depFitScale(dpiPct(),DPW,DPH,r);
 if(!depDib(DPW,DPH)){depRelease();return;}
 WC wc={0};wc.size=sizeof(wc);wc.proc=departureProc;wc.inst=inst;wc.cursor=p_LoadCursorW(0,(const W*)32512);wc.name=S("BloubDepartureChoice");p_RegisterClassExW(&wc);
 int x=r.left+(r.right-r.left-depW)/2,y=r.top+(r.bottom-r.top-depH)/2;
 departDialog=p_CreateWindowExW(0x80088,wc.name,tr(S("Time to go!"),S("下班啦！")),0x80000000,x,y,depW,depH,win,0,inst,0);
 if(!departDialog){depRelease();return;}
 p_EnableWindow(win,0);drawDepartDialog();p_ShowWindow(departDialog,5);p_SetForegroundWindow(departDialog);
}
static void depPut(int x,int y,U color){
 if(x<0||x>=DAW||y<0||y>=DAH)return;
 U a=color>>24;if(!a)return;U *p=departBits+y*DAW+x;if(a==255){*p=color;return;}
 U b=*p,q=255-a;
 *p=((a+((b>>24)*q+127)/255)<<24)|(( ((color>>16)&255)+(((b>>16)&255)*q+127)/255 )<<16)|(( ((color>>8)&255)+(((b>>8)&255)*q+127)/255 )<<8)|((color&255)+((b&255)*q+127)/255);
}
static void depSpriteAt(const U*data,int sw,int sh,int left,int top,int dw,int dh){
 if(dw<=0||dh<=0)return;
 for(int y=0;y<dh;y++){int yy=top+y;if(yy<0||yy>=DAH)continue;for(int x=0;x<dw;x++){int xx=left+x;if(xx>=0&&xx<DAW)depPut(xx,yy,data[(y*sh/dh)*sw+x*sw/dw]);}}
}
static void depPetAt(float x,float y,float radius){
 /* Original pet image stays intact, including selected color and shape. */
 int size=(int)(radius*144.f/46.f);if(size<1)size=1;
 depSpriteAt(departPet,WID,WID,(int)x-size/2,(int)y-size/2,size,size);
}
static float depEase(int t,int a,int b){return smooth01((float)(t-a)/(b-a));}
static void depFlame(int x,int y,int t){
 int len=25+(t/55%4)*4;
 for(int j=0;j<len;j++){int w=(len-j)*12/len;for(int k=-w;k<=w;k++)depPut(x+k,y+j,(absval(k)<w/3?0xffffd98e:0xffe8a25b));}
}
static void finishDeparture(void){
 int preview=departPreview;
 if(departAnim){H h=departAnim;departAnim=0;p_DestroyWindow(h);}
 depRelease();departMode=-1;
 if(preview){p_ShowWindow(win,4);lastframe=-1;return;}
 /* Selecting a transport is the explicit choice to leave for the day. */
 p_DestroyWindow(win);
}
static void depLine(int x0,int y0,int x1,int y1,U color){
 int dx=x1-x0,dy=y1-y0,n=absval(dx)>absval(dy)?absval(dx):absval(dy);
 if(!n){depPut(x0,y0,color);return;}
 for(int i=0;i<=n;i++)depPut(x0+dx*i/n,y0+dy*i/n,color);
}
static POINT drawDepartureFrame(int t){
 for(int i=0;i<DAW*DAH;i++)departBits[i]=0;
 int mode=departMode;
 static const int seatX[]={66,-16,-7,0},seatY[]={-8,-34,-20,8},seatR[]={12,31,20,17};
 float enter=depEase(t,350,1500),board=depEase(t,1500,2180),exit=depEase(t,2350,4350);
 int px=mode==3?176:144,py=mode==1?111:126;
 float vx=mode==3?px:mix(-125,px,enter),vy=mode==3?mix(-100,py,enter):py;
 POINT pos=departOrigin;
 if(t>=2350){
  if(mode==3)pos.y-=(int)((departOrigin.y+scaledFor(py+160,depScale)-departMonitor.top)*exit);
  else pos.x+=(int)((departMonitor.right-departOrigin.x+scaledFor(130,depScale))*exit);
 }
 if(t>=350){
  if(t>=2450&&t<4100){
   if(mode==3){for(int j=0;j<3;j++)depLine((int)vx-49+j*49,(int)vy+60,(int)vx-49+j*49,(int)vy+92,0x906c6490);}
   else for(int j=0;j<3;j++)depLine((int)vx-125-j*4,(int)vy-12+j*16,(int)vx-103-j*4,(int)vy-12+j*16,0x90708190);
  }
  if(mode==3&&t>=2350)depFlame((int)vx,(int)vy+47,t);
  depSpriteAt(departSprite,240,160,(int)vx-120,(int)vy-(mode==1?67:76),240,160);
 }
 if(t>=2180)depPetAt(vx+seatX[mode],vy+seatY[mode],seatR[mode]);
 else{
  float bump=4.f*board*(1.f-board)*50.f;
  depPetAt(mix(departPetCenter.x,px+seatX[mode],board),mix(departPetCenter.y,py+seatY[mode],board)-bump,mix(46.f,seatR[mode],board));
 }
 return pos;
}
static void animateDeparture(UL now){
 int t=(int)(now-departAt);if(t>=4400){finishDeparture();return;}
 POINT pos=drawDepartureFrame(t);
 depPresent(departAnim,DAW,DAH,&pos);
}
static L departAnimProc(H h,U msg,UL w,L l){if(msg==0x84)return -1;return p_DefWindowProcW(h,msg,w,l);}
static void startDeparture(int mode){
 if(mode<0||mode>3||departAnim)return;
 for(int i=0;i<WID*WID;i++)departPet[i]=pixels[i];
 int ok=mode==0?DEP_DECODE(departVehicle0,departSprite,240*160):mode==1?DEP_DECODE(departVehicle1,departSprite,240*160):mode==2?DEP_DECODE(departVehicle2,departSprite,240*160):DEP_DECODE(departVehicle3,departSprite,240*160);
 RECT r;p_GetWindowRect(win,&r);departMonitor=monitorRect(0);depScale=depFitScale(petScale,DAW,DAH,departMonitor);
 if(!ok||!depDib(DAW,DAH)){depRelease();return;}
 int cx=r.left+petPixels(WID/2),cy=r.top+petPixels(TOPPAD+WID/2);
 departOrigin.x=clamp(cx-scaledFor(260,depScale),departMonitor.left,departMonitor.right-depW);
 departOrigin.y=clamp(cy-scaledFor(130,depScale),departMonitor.top,departMonitor.bottom-depH);
 departPetCenter.x=unscaledFor(cx-departOrigin.x,depScale);departPetCenter.y=unscaledFor(cy-departOrigin.y,depScale);
 WC wc={0};wc.size=sizeof(wc);wc.proc=departAnimProc;wc.inst=inst;wc.name=S("BloubDepartureAnimation");p_RegisterClassExW(&wc);
 departAnim=p_CreateWindowExW(0x080800a8,wc.name,S("BloubPet"),0x80000000,departOrigin.x,departOrigin.y,depW,depH,0,0,inst,0);
 if(!departAnim){depRelease();return;}
 departMode=mode;departAt=p_GetTickCount64();persist();p_ShowWindow(win,0);
 animateDeparture(departAt);p_ShowWindow(departAnim,4);
}
static void maybeDeparture(void){
 if(departPending&&!departDialog&&!departAnim&&!menuBusy&&!grabbed&&!playing&&!timeDialog&&!aboutWindow&&!updateBusy){
  departPending=0;showDepartureDialog(0);
 }
}
