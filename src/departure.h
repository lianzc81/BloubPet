/* Native layered commute picker and a short, independent desktop animation. */
#include "departure_assets.h"
#define DPW 320
#define DPH 308
#define CARD_W 140
#define CARD_H 92
#define CARD_X 16
#define CARD_Y 66
#define CARD_DX 148
#define CARD_DY 98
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
static U departSprite[240*160],departFront[240*160],departPet[WID*WID];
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
 if(x>=280&&x<=302&&y>=19&&y<=41)return 4;
 if(x>=107&&x<=213&&y>=266&&y<=291)return 4;
 for(int i=0;i<4;i++){int l=CARD_X+(i%2)*CARD_DX,t=CARD_Y+(i/2)*CARD_DY;if(x>=l&&x<l+CARD_W&&y>=t&&y<t+CARD_H)return i;}
 return -1;
}
typedef struct{int x,y,scale,side,tip;} DepPlacement;
/* Side is relative to the pet: above, below, left, right. Keep the
   bubble in the monitor work area, preferring above even at 80% scale. */
static DepPlacement depPlaceDialog(RECT pet,RECT work,int desired){
 int pad=scaledFor(6,desired),gap=scaledFor(4,desired);
 RECT b={work.left+pad,work.top+pad,work.right-pad,work.bottom-pad};
 int bw=b.right-b.left,bh=b.bottom-b.top;
 if(bw<1||bh<1)b=work,bw=b.right-b.left,bh=b.bottom-b.top;
 int px=(pet.left+pet.right)/2,py=(pet.top+pet.bottom)/2;
 int avail[]={pet.top-b.top-gap,b.bottom-pet.bottom-gap,pet.left-b.left-gap,b.right-pet.right-gap};
 int best=-1,scale=0;
 for(int side=0;side<4;side++){
  int aw=side<2?bw:avail[side],ah=side<2?avail[side]:bh;
  int fit=clamp(desired,0,clamp(aw*100/DPW,0,desired));
  fit=clamp(fit,0,clamp(ah*100/DPH,0,desired));
  if(fit>scale){best=side;scale=fit;}
  if(side==0&&fit>=desired*80/100){best=0;scale=fit;break;}
 }
 if(scale<desired*45/100){best=-1;int fit=bw*100/DPW;int fh=bh*100/DPH;if(fh<fit)fit=fh;scale=clamp(desired,1,fit>0?fit:1);}
 int w=scaledFor(DPW,scale),h=scaledFor(DPH,scale);
 int x=px-w/2,y=py-h/2;
 if(best==0)y=pet.top-gap-h;else if(best==1)y=pet.bottom+gap;
 else if(best==2)x=pet.left-gap-w;else if(best==3)x=pet.right+gap;
 x=clamp(x,b.left,b.right-w>=b.left?b.right-w:b.left);
 y=clamp(y,b.top,b.bottom-h>=b.top?b.bottom-h:b.top);
 int tip=best<2?clamp(unscaledFor(px-x,scale),31,DPW-32):clamp(unscaledFor(py-y,scale),31,DPH-32);
 return (DepPlacement){x,y,scale,best,tip};
}
static DepPlacement depPlacement;
/* Antialiased small pointer stays aligned to the pet even at a screen edge.
   Existing rounded panel occupies x/y 8..W/H-9. */
static void depBubblePointer(U *dst,int side,int tip){
 if(side<0||side>3)return;
 for(int v=0;v<=9;v++)for(int u=-11;u<=11;u++){
  int coverage=0,inner=0;
  for(int sy=0;sy<4;sy++)for(int sx=0;sx<4;sx++){
   float p=u+(sx+.5f)/4.f,q=v+(sy+.5f)/4.f;
   float width=1.f+q;float ab=p<0?-p:p;
   if(ab<=width){coverage++;if(ab<=width-1.2f&&q>=1.f)inner++;}
  }
  if(!coverage)continue;
  int x,y;
  if(side==0){x=tip+u;y=DPH-1-v;}
  else if(side==1){x=tip+u;y=v;}
  else if(side==2){x=DPW-1-v;y=tip+u;}
  else{x=v;y=tip+u;}
  if(v>=8){dst[y*DPW+x]=0xfffbfcfe;continue;}
  U a=coverage*255/16,r=(219*(coverage-inner)+251*inner)*a/(coverage*255),g=(227*(coverage-inner)+252*inner)*a/(coverage*255),b=(236*(coverage-inner)+254*inner)*a/(coverage*255);
  dst[y*DPW+x]=(a<<24)|(r<<16)|(g<<8)|b;
 }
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
static int composeDepartDialog(int lang,int focus,DepPlacement place,U *dst){
 if(!(lang?DEP_DECODE(departDialog1,dst,DPW*DPH):DEP_DECODE(departDialog0,dst,DPW*DPH)))return 0;
 depBubblePointer(dst,place.side,place.tip);
 if(focus>=0&&focus<4){
  int x=CARD_X+CARD_DX*(focus%2),y=CARD_Y+CARD_DY*(focus/2);
  for(int yy=2;yy<CARD_H-2;yy++)for(int xx=2;xx<CARD_W-2;xx++){
   int ex=xx<10?10-xx:xx>CARD_W-11?xx-(CARD_W-11):0;
   int ey=yy<10?10-yy:yy>CARD_H-11?yy-(CARD_H-11):0;
   int d=ex*ex+ey*ey;if(d>=46&&d<=81)dst[(y+yy)*DPW+x+xx]=0xff8ca8be;
  }
 }
 if(focus==4)for(int i=116;i<205;i++)dst[288*DPW+i]=0xff8ca8be;
 return 1;
}
static void drawDepartDialog(void){
 if(!departDialog||!departBits||!composeDepartDialog(zh,departFocus,depPlacement,departBits))return;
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
 RECT r=monitorRect(1),pet;if(!p_GetWindowRect(win,&pet))return;
 if(!clockVisible())pet.top+=petPixels(TOPPAD);
 depPlacement=depPlaceDialog(pet,r,dpiPct());depScale=depPlacement.scale;
 if(!depDib(DPW,DPH)){depRelease();return;}
 WC wc={0};wc.size=sizeof(wc);wc.proc=departureProc;wc.inst=inst;wc.cursor=p_LoadCursorW(0,(const W*)32512);wc.name=S("BloubDepartureChoice");p_RegisterClassExW(&wc);
 int x=depPlacement.x,y=depPlacement.y;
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
static U depAlpha(U rgb,int alpha){
 U a=(U)clamp(alpha,0,255);return (a<<24)|((((rgb>>16)&255)*a/255)<<16)|((((rgb>>8)&255)*a/255)<<8)|((rgb&255)*a/255);
}
/* Subpixel coordinates and bilinear premultiplied-alpha interpolation. */
static void depSpriteAt(const U*data,int sw,int sh,float left,float top,float dw,float dh){
 if(dw<=0||dh<=0)return;
 int x0=clamp((int)left-1,0,DAW),y0=clamp((int)top-1,0,DAH);
 int x1=clamp((int)(left+dw)+2,0,DAW),y1=clamp((int)(top+dh)+2,0,DAH);
 for(int y=y0;y<y1;y++){float sy=(y+.5f-top)*sh/dh-.5f;if(sy<-.5f||sy>sh-.5f)continue;
  int iy=clamp((int)sy,0,sh-1),jy=iy<sh-1?iy+1:iy;
  U fy=(U)clamp((int)((sy-iy)*256),0,255);
  for(int x=x0;x<x1;x++){float sx=(x+.5f-left)*sw/dw-.5f;if(sx<-.5f||sx>sw-.5f)continue;
   int ix=clamp((int)sx,0,sw-1),jx=ix<sw-1?ix+1:ix;U fx=(U)clamp((int)((sx-ix)*256),0,255);
   depPut(x,y,lerpPixel(lerpPixel(data[iy*sw+ix],data[iy*sw+jx],fx),lerpPixel(data[jy*sw+ix],data[jy*sw+jx],fx),fy));
  }
 }
}
static void depPetAt(float x,float y,float radius,float squish){
 float size=radius*144.f/46.f,w=size*(1.f+squish*.7f),h=size*(1.f-squish);
 depSpriteAt(departPet,WID,WID,x-w*.5f,y-h*.5f,w,h);
}
static float depEase(int t,int a,int b){return smooth01((float)(t-a)/(b-a));}
static float depSat(float t){return t<0?0:t>1?1:t;}
/* Sinusoidal wheel rotation interpolated from a small cyclic unit circle. */
static float depSin(float a){
 static const float q[]={0,.383f,.707f,.924f,1,.924f,.707f,.383f,0,-.383f,-.707f,-.924f,-1,-.924f,-.707f,-.383f,0};
 int i=(int)a;if(a<0&&a!=i)i--;return mix(q[i&15],q[(i&15)+1],a-i);
}
static void depStroke(float x0,float y0,float x1,float y1,float radius,U rgb,int alpha){
 float dx=x1-x0,dy=y1-y0,d=dx*dx+dy*dy;
 int l=clamp((int)(x0<x1?x0:x1)-(int)radius-2,0,DAW),r=clamp((int)(x0>x1?x0:x1)+(int)radius+3,0,DAW);
 int t=clamp((int)(y0<y1?y0:y1)-(int)radius-2,0,DAH),b=clamp((int)(y0>y1?y0:y1)+(int)radius+3,0,DAH);
 for(int y=t;y<b;y++)for(int x=l;x<r;x++){
  float u=d?depSat(((x+.5f-x0)*dx+(y+.5f-y0)*dy)/d):0;
  float xx=x+.5f-x0-u*dx,yy=y+.5f-y0-u*dy;
  float a=depSat(((radius+.65f)*(radius+.65f)-xx*xx-yy*yy)/(2.f*radius+.3f));
  if(a>0)depPut(x,y,depAlpha(rgb,(int)(a*alpha)));
 }
}
static void depGlow(float cx,float cy,float rx,float ry,U rgb,int alpha){
 int l=clamp((int)(cx-rx)-1,0,DAW),r=clamp((int)(cx+rx)+2,0,DAW),t=clamp((int)(cy-ry)-1,0,DAH),b=clamp((int)(cy+ry)+2,0,DAH);
 for(int y=t;y<b;y++)for(int x=l;x<r;x++){float dx=(x+.5f-cx)/rx,dy=(y+.5f-cy)/ry;float a=depSat(1.f-dx*dx-dy*dy);if(a>0)depPut(x,y,depAlpha(rgb,(int)(alpha*a*a)));}
}
static void depSpokes(float x,float y,float r,float phase,int n,U rgb){
 for(int j=0;j<n;j++){float a=phase+j*16.f/n;depStroke(x,y,x+r*depSin(a+4),y+r*depSin(a),.72f,rgb,220);}
 depGlow(x,y,3.6f,3.6f,0x456967,230);
}
static void depFlame(float x,float y,int t,float power){
 if(power<=0)return;
 float flicker=depSin(t*.083f),len=(18.f+flicker*4.f)*power;
 depGlow(x,y+len*.8f,15.f*power,32.f*power,0xe7b7ff,100);
 depGlow(x,y+len*.5f,8.f*power,len+3.f,0xd6acff,215);
 depGlow(x,y+len*.3f,4.f*power,len*.7f+2,0xffe4a5,255);
 for(int j=0;j<6;j++){float q=(t*.003f+j*.163f);q-= (int)q;
  float yy=y+10+q*49,xx=x+(j%2?1:-1)*(2+q*(4+j));
  depGlow(xx,yy,2.8f*(1-q)+.7f,3.8f*(1-q)+.7f,0xd7c6f4,(int)(160*power*(1-q)));
 }
}
static void finishDeparture(void){
 int preview=departPreview;
 if(departAnim){H h=departAnim;departAnim=0;p_KillTimer(h,2);p_DestroyWindow(h);}
 depRelease();departMode=-1;
 if(preview){if(!p_SetTimer(win,1,16,0)){p_MessageBoxW(win,tr(S("Could not restart animation."),S("无法恢复桌宠动画。")),S("BloubPet"),0x30);p_DestroyWindow(win);return;}petTimerMs=16;p_ShowWindow(win,4);lastframe=-1;return;}
 /* Selecting a transport is the explicit choice to leave for the day. */
 p_DestroyWindow(win);
}
#define DEPART_DURATION 4700
static int loadDepartureVehicle(int mode){
 switch(mode){
 case 0:return DEP_DECODE(departVehicle0,departSprite,240*160)&&DEP_DECODE(departFront0,departFront,240*160);
 case 1:return DEP_DECODE(departVehicle1,departSprite,240*160)&&DEP_DECODE(departFront1,departFront,240*160);
 case 2:return DEP_DECODE(departVehicle2,departSprite,240*160)&&DEP_DECODE(departFront2,departFront,240*160);
 case 3:return DEP_DECODE(departVehicle3,departSprite,240*160)&&DEP_DECODE(departFront3,departFront,240*160);
 }
 return 0;
}
static POINT drawDepartureFrame(int t){
 for(int i=0;i<DAW*DAH;i++)departBits[i]=0;
 int mode=departMode;
 static const float seatX[]={66,-17,8,0},seatY[]={-9,-33,-22,4},seatR[]={12,29,14,15};
 float enter=depEase(t,250,1440),board=depEase(t,1580,2380);
 float launch=depSat((t-2630)/1900.f),exit=launch*launch*(2.f-launch);
 float px=mode==3?176.f:144.f,py=mode==1?111.f:126.f;
 float vx=mode==3?px:mix(-123,px,enter);
 float vy=mode==3?mix(-90,py,enter):py;
 float wheelPhase=(enter*267.f+exit*950.f)*.086f;
 float moving=(1.f-enter)*depEase(t,250,600)+launch;
 if(mode==1)vy+=depSin(wheelPhase)*1.6f*moving;
 if(mode==2)vy+=depSin(wheelPhase*.6f)*.8f*moving;
 if(mode==3&&t>=1440&&t<2630)vy+=depSin((t-1440)*.009f)*1.1f*(1-board);
 POINT pos=departOrigin;
 if(t>=2630){
  if(mode==3)pos.y-=(int)((departOrigin.y+scaledFor(DAH+8,depScale)-departMonitor.top)*exit);
  else pos.x+=(int)((departMonitor.right-departOrigin.x+scaledFor(8,depScale))*exit);
 }
 if(t>=250){
  if(mode!=3)depGlow(vx,vy+(mode==1?76:52),mode==0?108:mode==1?77:85,7,0x263743,39);
  if(mode!=3&&moving>.03f){
   float off=mode==0?114:mode==1?82:88;
   for(int j=0;j<3;j++)depStroke(vx-off-5-j*4,vy-9+j*18,vx-off-29-j*5-moving*17,vy-9+j*18,.9f,0x91aab9,(int)(105*moving*(1.f-j*.19f)));
  }
  if(mode==3){float power=t<1440?.4f*(1-enter):t>=2450?depEase(t,2450,2790):0;depFlame(vx,vy+47,t,power);}
  if(mode==1){
   depSpokes(vx-48,vy+46,26,wheelPhase,8,0x91a9a6);
   depSpokes(vx+50,vy+46,26,wheelPhase,8,0x91a9a6);
  }
  depSpriteAt(departSprite,240,160,vx-120,vy-(mode==1?67:76),240,160);
  if(mode==2){
   depSpokes(vx-51,vy+36,9,wheelPhase,5,0x7e909b);depSpokes(vx+51,vy+36,9,wheelPhase,5,0x7e909b);
  }
  if(mode==1){
   float a=wheelPhase*.65f,dx=depSin(a+4)*11,dy=depSin(a)*11;
   depStroke(vx-dx,vy+46-dy,vx+dx,vy+46+dy,1.4f,0x295652,255);
   depStroke(vx+dx-3,vy+46+dy,vx+dx+3,vy+46+dy,1.5f,0x29494c,255);
  }
 }
 /* anticipation, a lifted arc and a short landing/rebound; keep current pet shape and color. */
 float tx=vx+seatX[mode],ty=vy+seatY[mode];
 if(t>=2380)depPetAt(tx,ty,seatR[mode],.09f*(1-depEase(t,2380,2520)));
 else{
  float crouch=.15f*depEase(t,1360,1530)*(1-depEase(t,1530,1680));
  float bump=4.f*board*(1.f-board)*(mode==3?50.f:46.f);
  float y=mix(departPetCenter.y,py+seatY[mode],board)-bump+crouch*29;
  float x=mix(departPetCenter.x,px+seatX[mode],board);
  depPetAt(x,y,mix(46.f,seatR[mode],board),crouch-.09f*4.f*board*(1.f-board)+.10f*depEase(t,2290,2380));
 }
 if(t>=2240)depSpriteAt(departFront,240,160,vx-120,vy-(mode==1?67:76),240,160);
 return pos;
}
static void animateDeparture(UL now){
 int t=(int)(now-departAt);if(t>=DEPART_DURATION){finishDeparture();return;}
 POINT pos=drawDepartureFrame(t);
 depPresent(departAnim,DAW,DAH,&pos);
}
static L departAnimProc(H h,U msg,UL w,L l){
 if(msg==0x113&&w==2&&departAnim==h){animateDeparture(p_GetTickCount64());return 0;}
 if(msg==0x10&&departAnim==h){finishDeparture();return 0;}
 /* An external window close must not leave the main pet hidden without a timer. */
 if(msg==2&&departAnim==h){departAnim=0;p_KillTimer(h,2);finishDeparture();return 0;}
 if(msg==0x84)return -1;return p_DefWindowProcW(h,msg,w,l);
}
static int snapshotDeparture(void){
 if(mainSurface&&mainBodyValid){scalePixels(nativeBody(),mainW,bodyNativeH(),departPet,WID,WID);return 1;}
 float e[2][9];for(int j=0;j<2;j++)matrixat(0,0,j,e[j]);
 return renderIdleNative(departPet,WID,WID,shapeStart[shape],currenttint(p_GetTickCount64()),e,1000,0,0);
}
static void startDeparture(int mode){
 if(mode<0||mode>3||departAnim)return;
 if(!snapshotDeparture())return;
 int ok=loadDepartureVehicle(mode);
 RECT r;p_GetWindowRect(win,&r);departMonitor=monitorRect(0);depScale=depFitScale(petScale,DAW,DAH,departMonitor);
 if(!ok||!depDib(DAW,DAH)){depRelease();return;}
 int cx=r.left+petPixels(WID/2),cy=r.top+petPixels(TOPPAD+WID/2);
 departOrigin.x=clamp(cx-scaledFor(260,depScale),departMonitor.left,departMonitor.right-depW);
 departOrigin.y=clamp(cy-scaledFor(130,depScale),departMonitor.top,departMonitor.bottom-depH);
 departPetCenter.x=unscaledFor(cx-departOrigin.x,depScale);departPetCenter.y=unscaledFor(cy-departOrigin.y,depScale);
 WC wc={0};wc.size=sizeof(wc);wc.proc=departAnimProc;wc.inst=inst;wc.name=S("BloubDepartureAnimation");p_RegisterClassExW(&wc);
 departAnim=p_CreateWindowExW(0x080800a8,wc.name,S("BloubPet"),0x80000000,departOrigin.x,departOrigin.y,depW,depH,0,0,inst,0);
 if(!departAnim){depRelease();return;}
 if(!p_SetTimer(departAnim,2,16,0)){H h=departAnim;departAnim=0;p_DestroyWindow(h);depRelease();return;}
 departMode=mode;departAt=p_GetTickCount64();persist();p_KillTimer(win,1);p_ShowWindow(win,0);
 animateDeparture(departAt);p_ShowWindow(departAnim,4);
}
static void maybeDeparture(void){
 if(departPending&&!lunchAnimating&&!departDialog&&!departAnim&&!menuBusy&&!grabbed&&!timeDialog&&!aboutWindow&&!updateBusy){
  departPending=0;showDepartureDialog(0);
 }
}
