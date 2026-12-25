/* BloubPet: native Win32 renderer for frames sampled from Jérémy Perret's MIT Bloub engine. */
typedef unsigned int U;typedef unsigned long long UL;typedef long long L;typedef unsigned short W;typedef int B;typedef void* H;
typedef struct{int x,y;} POINT;typedef struct{int cx,cy;} SIZE;typedef struct{int left,top,right,bottom;} RECT;
typedef struct{H hwnd;U msg;UL w;L l;U time;POINT pt;U priv;} MSG;
typedef struct{U size,style;L(*proc)(H,U,UL,L);int a,b;H inst,icon,cursor,brush;const W*menu,*name;H small;} WC;
typedef struct{U size;int width,height;W planes,bits;U compression,sz;int xppm,yppm;U used,important;} BI;
typedef struct{unsigned char op,flags,alpha,format;} BLEND;
typedef struct{W year,month,dow,day,h,m,s,ms;} ST;
#define I(ret,name,args) extern ret (*p_##name) args __attribute__((visibility("hidden")))
#define S(x) ((const W*)L##x)
I(H,GetModuleHandleW,(const W*));I(void,ExitProcess,(U));I(UL,GetTickCount64,(void));I(void,GetLocalTime,(ST*));I(U,GetEnvironmentVariableW,(const W*,W*,U));I(B,CreateDirectoryW,(const W*,H));I(U,GetPrivateProfileIntW,(const W*,const W*,int,const W*));I(B,WritePrivateProfileStringW,(const W*,const W*,const W*,const W*));
I(U,RegisterClassExW,(WC*));I(H,CreateWindowExW,(U,const W*,const W*,U,int,int,int,int,H,H,H,H));I(L,DefWindowProcW,(H,U,UL,L));I(B,ShowWindow,(H,int));I(B,ShowWindowAsync,(H,int));I(L,SendMessageTimeoutW,(H,U,UL,L,U,U,UL*));I(B,GetMessageW,(MSG*,H,U,U));I(B,TranslateMessage,(MSG*));I(L,DispatchMessageW,(MSG*));I(void,PostQuitMessage,(int));I(H,LoadCursorW,(H,const W*));I(int,GetSystemMetrics,(int));I(UL,SetTimer,(H,UL,U,H));I(B,KillTimer,(H,UL));I(B,GetCursorPos,(POINT*));I(B,GetWindowRect,(H,RECT*));I(H,SetCapture,(H));I(B,ReleaseCapture,(void));I(B,SetWindowPos,(H,H,int,int,int,int,U));I(B,DestroyWindow,(H));I(H,GetDC,(H));I(int,ReleaseDC,(H,H));I(B,UpdateLayeredWindow,(H,H,POINT*,SIZE*,H,POINT*,U,BLEND*,U));
I(H,CreatePopupMenu,(void));I(B,AppendMenuW,(H,U,UL,const W*));I(U,TrackPopupMenu,(H,U,int,int,int,H,const RECT*));I(B,DestroyMenu,(H));I(B,SetForegroundWindow,(H));I(H,SetFocus,(H));I(L,SendMessageW,(H,U,UL,L));I(B,IsDialogMessageW,(H,MSG*));I(int,MessageBoxW,(H,const W*,const W*,U));
I(H,CreateCompatibleDC,(H));I(H,CreateDIBSection,(H,BI*,U,void**,H,U));I(H,SelectObject,(H,H));I(B,DeleteObject,(H));I(B,DeleteDC,(H));I(H,GetStockObject,(int));I(H,CreateFontW,(int,int,int,int,int,U,U,U,U,U,U,U,U,const W*));I(U,SetTextColor,(H,U));I(int,SetBkMode,(H,int));I(H,SetCursor,(H));I(U,GetDoubleClickTime,(void));I(H,GetSysColorBrush,(int));I(H,ShellExecuteW,(H,const W*,const W*,const W*,const W*,int));
I(H,LoadLibraryW,(const W*));I(void*,GetProcAddress,(H,const char*));I(B,FreeLibrary,(H));I(H,CreateMutexW,(H,B,const W*));I(U,GetLastError,(void));I(void,SetLastError,(U));I(void,Sleep,(U));I(H,FindWindowW,(const W*,const W*));I(H,LoadIconW,(H,const W*));I(H,CreateThread,(H,UL,U(*)(H),H,U,U*));I(B,CloseHandle,(H));I(B,PostMessageW,(H,U,UL,L));I(B,EnableWindow,(H,B));I(B,SetWindowTextW,(H,const W*));
I(int,SHGetKnownFolderPath,(const void*,U,H,W**));I(void,CoTaskMemFree,(void*));I(U,GetFileAttributesW,(const W*));I(H,CreateFileW,(const W*,U,U,H,U,U,H));I(B,WriteFile,(H,const void*,U,U*,H));I(B,MoveFileW,(const W*,const W*));I(B,DeleteFileW,(const W*));
I(int,BCryptOpenAlgorithmProvider,(H*,const W*,const W*,U));I(int,BCryptGetProperty,(H,const W*,unsigned char*,U,U*,U));I(int,BCryptCreateHash,(H,H*,unsigned char*,U,unsigned char*,U,U));I(int,BCryptHashData,(H,unsigned char*,U,U));I(int,BCryptFinishHash,(H,unsigned char*,U,U));I(int,BCryptDestroyHash,(H));I(int,BCryptCloseAlgorithmProvider,(H,U));
I(H,WinHttpOpen,(const W*,U,const W*,const W*,U));I(H,WinHttpConnect,(H,const W*,W,U));I(H,WinHttpOpenRequest,(H,const W*,const W*,const W*,const W*,const W**,U));I(B,WinHttpSetTimeouts,(H,int,int,int,int));I(B,WinHttpSendRequest,(H,const W*,U,H,U,U,UL));I(B,WinHttpReceiveResponse,(H,H));I(B,WinHttpQueryHeaders,(H,U,const W*,H,U*,U*));I(B,WinHttpReadData,(H,H,U,U*));I(B,WinHttpCloseHandle,(H));
#include "offsets.h"
#include "moods.h"

#define WID 144
#define TOPPAD 30
#define WINH (WID+TOPPAD)
#define NREACT (sizeof(reactions)/sizeof(reactions[0]))
#define ORBIT_REACTION 10
#define RESTORE_PET 0x8049
#define DEFAULT_TRACKING 0 /* Nearby only; honor saved values when present. */
static H win,inst,mem,bmp,oldbmp,singleInstance;
static U spritePixels[WID*WID],mainLogical[WID*WINH];static U *pixels=spritePixels,*canvas=mainLogical,*mainSurface;
static int petDpi=96,petSize=100,petScale=100,mainW=WID,mainH=WINH;
static int mainBodyValid=0,presentedClockW=-1,presentedClockH=-1,presentedClockValue=-2,presentedClockKind=-1,presentedClockLang=-1,presentedClockVisible=-1;
static U body[144*144],gesturePixels[144*144];static int bodyReady=-1,oldx=99999,oldy=99999,oldblink=-1,oldBody=-1,oldMood=-1,oldMix=-1;
static W ini[520];
static int clickThrough=0;
static int tracking=DEFAULT_TRACKING,top=1,grabbed=0,moved=0,react=-1,lastframe=-1,gx=0,gy=0;
static POINT grab;
static RECT base;
#include "elastic.h"
#include "life.h"
static int lastLifeStamp=-1;
static UL started=0,reactStart=0;
static int shape=0,shapeFrom=0,shapeQueued=-1,morphing=0,mood=0,moodFrom=0,autoMoods=1,fixedMood=0,attention=DEFAULT_TRACKING?1024:0;
static UL shapeAt=0,moodAt=0,moodHold=0,nextMood=0,lastMotion=0;static POINT lastCursor={-99999,-99999};
static UL sampleAt=0,hoverAt=0,lastEntry=0,reversalAt=0,candidateAt=0,tapAt=0,eventAt=0;static int nearState=0,hoverState=0,entries=0,reversals=0,moveX=0,moveY=0,candidate=-1,taps=0,contactState=0;static UL contactAt=0;static long long oldDist=0;
static const W *moodNames[]={S("Calm"),S("Focused"),S("Surprised"),S("Excited"),S("Happy"),S("Laughing"),S("Annoyed"),S("Sad"),S("Scared"),S("Suspicious"),S("Confused"),S("Curious"),S("Proud"),S("Shy"),S("Bored"),S("Sleepy")};
#define MOOD_COUNT ((int)(sizeof(moodNames)/sizeof(moodNames[0])))
#define MOOD_AUTO_CMD 800
#define MOOD_FIXED_CMD 801
static const W *shapeNames[]={S("Circle"),S("Pebble"),S("Squircle"),S("Capsule"),S("Triangle"),S("Hexagon"),S("Cloud"),S("Droplet")};
static const W *zhMoods[]={S("平静"),S("专注"),S("惊讶"),S("兴奋"),S("开心"),S("大笑"),S("生气"),S("难过"),S("害怕"),S("怀疑"),S("困惑"),S("好奇"),S("得意"),S("羞怯"),S("无聊"),S("困倦")};
static const W *zhShapes[]={S("圆形"),S("鹅卵石"),S("圆角方形"),S("胶囊"),S("三角形"),S("六边形"),S("云朵"),S("水滴")};
static const W *zhColors[]={S("墨色"),S("棕色"),S("红色"),S("橙色"),S("琥珀色"),S("绿色"),S("青绿色"),S("蓝色"),S("紫色"),S("粉色"),S("灰色"),S("奶油色")};
static int zh;
static const W *tr(const W *en,const W *cn){return zh?cn:en;}

static int color=0,colorPrev=0,lastTint=-1;
static UL colorAt=0,pressAt=0,clickAt=0,gestureAt=0,pendingMulti=0;
static U clickGap=330;
static int plush=0;
static int zh=0,clockOn=0,startmin=540,endmin=1080,clockValue=-1;
static int workDays=62,dayPhase=0;static UL dayPhaseAt=0; /* Sunday bit 0; weekdays by default. 0 neutral, 1 work, 2 lunch, 3 rest. */
static int quietMode=1,quietHidden=0,manualHidden=0,trayRegistered=0,petTimerMs=16;static UL quietPoll=0,quietOverride=0,renderMotionAt=0;static UL clockPoll=0;static H timeDialog,timeHour,timeMinute,timeEndHour,timeEndMinute,timeFont;static int timeMode=0;static int gesture=0;static U eyeColor=0xffffff;static int eyeContrast=0,blackEyes=0;
#define EYE_WHITE_CMD 120
#define EYE_BLACK_CMD 121
static const U palette[]={0x111a27,0x8b5e3c,0xe8483f,0xf08a24,0xf0b429,0x3ecf8e,0x2fbfa0,0x3b93f0,0x8b5cf6,0xe152b0,0xa3a3a3,0xf1efe9};
static const W *colorNames[]={S("Ink"),S("Brown"),S("Red"),S("Orange"),S("Amber"),S("Green"),S("Turquoise"),S("Blue"),S("Violet"),S("Pink"),S("Gray"),S("Cream")};
static U rng=0x5eed1234;
static void append(W*d,const W*s){while(*d)d++;while((*d++=*s++));}
static void put(const W*k,int n){if(!ini[0]||n<0)return;W b[16];int i=0;do{b[i++]='0'+n%10;n/=10;}while(n);b[i]=0;for(int a=0;a<i/2;a++){W z=b[a];b[a]=b[i-a-1];b[i-a-1]=z;}p_WritePrivateProfileStringW(S("desk"),k,b,ini);}
static int loadTracking(void){return ini[0]?p_GetPrivateProfileIntW(S("desk"),S("tracking"),DEFAULT_TRACKING,ini)!=0:DEFAULT_TRACKING;}
static int petPixels(int v);
static void persist(void){RECT r;if(p_GetWindowRect(win,&r)){put(S("x"),r.left-p_GetSystemMetrics(76));put(S("y"),r.top+petPixels(TOPPAD)-p_GetSystemMetrics(77));}put(S("tracking"),tracking);put(S("top"),top);}
static void number(W*d,int n){W b[16];int i=0;do{b[i++]='0'+n%10;n/=10;}while(n);while(*d)d++;while(i)*d++=b[--i];*d=0;}
static void playreaction(int i){react=i;reactStart=p_GetTickCount64();}
static U randomnext(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static int baselineMood(UL idle,int near,int hover,UL hoverDuration){
 if(idle>=90000)return 15; // Sleepy
 if(idle>=30000)return 14; // Bored
 if(hover&&idle>=1200&&hoverDuration>=4500)return 13; // Shy under lingering gaze
 if(hover&&idle>=1000&&hoverDuration>=1700)return 4; // Happy with company
 if(near&&idle<3500)return 11; // Curious about nearby motion
 if(idle<2200)return 1; // Focused while user is working
 return 0; // Calm, with no special event
}
static void setDayPhase(int phase,UL now){if(dayPhase!=phase){dayPhase=phase;dayPhaseAt=now;candidate=-1;}}
static UL phaseIdle(UL now,UL idle){UL since=now>=dayPhaseAt?now-dayPhaseAt:0;return dayPhase&&since<idle?since:idle;}
/* The real schedule provides the baseline; mouse reactions and held gestures win. */
static int dayMood(int base,UL idle,int interacting){
 if(interacting||!dayPhase)return base;
 if(dayPhase==2)return 4; /* happy at lunch */
 if(dayPhase==3)return idle>=25000?15:0; /* relaxed, then sleepy */
 if(dayPhase==1)return idle<25000?1:idle>=120000?15:0;
 return base;
}
static void setMood(int m,UL hold,UL now){
 if(m!=mood){moodFrom=mood;mood=m;moodAt=now;lastframe=-1;}
 moodHold=now+hold;nextMood=now+hold+500;candidate=-1;
}
/* Keep the selected resting face separate from temporary mouse reactions. */
static void loadMoodPreference(void){
 autoMoods=1;fixedMood=0;
 if(ini[0]){
  autoMoods=p_GetPrivateProfileIntW(S("desk"),S("autoMoods"),1,ini)!=0;
  U n=p_GetPrivateProfileIntW(S("desk"),S("fixedMood"),0,ini);
  if(n<(U)MOOD_COUNT)fixedMood=(int)n;
 }
 mood=moodFrom=autoMoods?0:fixedMood;
}
static void chooseMoodMode(int choice,UL now){
 if(choice<-1||choice>=MOOD_COUNT)return;
 autoMoods=choice<0;if(!autoMoods)fixedMood=choice;lifeReset();lastLifeStamp=-1;
 put(S("fixedMood"),fixedMood);put(S("autoMoods"),autoMoods);
 candidate=-1;moodHold=now;eventAt=0;nextMood=0;
 if(!autoMoods)setMood(fixedMood,0,now);
}
static void restoreFixedMood(UL now){
 if(!autoMoods&&now>=moodHold&&mood!=fixedMood&&!grabbed&&!gesture&&react<0&&!pendingMulti)setMood(fixedMood,0,now);
}
static void chooseShape(int want){UL now=p_GetTickCount64();if(want<0||want>=8||want==shape)return;if(morphing&&now-shapeAt<450){shapeQueued=want;return;}shapeFrom=shape;shape=want;morphing=1;shapeAt=now;put(S("shape"),shape);lastframe=-1;}

static void chooseColor(int c){if(c<0||c>=12||c==color)return;colorPrev=color;color=c;colorAt=p_GetTickCount64();put(S("color"),color);lastTint=-1;lastframe=-1;}
static void eventMood(int m,UL hold,UL now){if((autoMoods||m==8)&&now>=moodHold&&now-moodAt>=450&&(!eventAt||now-eventAt>=1400)){setMood(m,hold,now);eventAt=now;}}
static void resetClicks(void){clickAt=0;tapAt=0;taps=0;pendingMulti=0;}
static int clickKind(UL now,UL held){
 if(held>=500){resetClicks();return 3;}
 if(!clickAt||now-clickAt>clickGap){resetClicks();tapAt=now;taps=1;}else taps++;
 clickAt=now;
 if(taps>=4){resetClicks();return 4;}
 return taps==3?5:taps; // 1 = excitement, 2 = confusion, 5 = orbit
}
static void flushMulti(UL now){
 if(!pendingMulti||now<pendingMulti||grabbed)return;
 int count=taps;resetClicks();gesture=0;react=-1;lastframe=-1;
 if(count==3){react=ORBIT_REACTION;reactStart=now;setMood(5,4500,now);}
 else if(count==2)setMood(10,2400,now);
}
static void interact(UL now,UL held){
 int k=clickKind(now,held);pendingMulti=0;gesture=k;gestureAt=now;lastMotion=now;react=-1;lastframe=-1;
 if(k==1)setMood(3,2200,now);
 else if(k==2||k==5){gesture=0;pendingMulti=now+clickGap;} // resolve two/three only after no further click
 else if(k==3)setMood(13,3000,now);
 else if(k==4)setMood(6,2800,now);
}
#include "stretch_clock.h"
static int gestureDuration(int g){return g==STRETCH_GESTURE?STRETCH_DURATION:g==4?420:g==3?440:360;}
static void beginStretch(UL now){resetClicks();gesture=STRETCH_GESTURE;gestureAt=now;react=-1;lastframe=-1;setMood(4,STRETCH_DURATION+1200,now);showStretchBadge(now);}
static int absval(int x);
/* Tracking is always present; the setting selects its range. Smooth fade avoids a snap at the edge. */
static int gazeTarget(int full,int dx,int dy){
 if(full)return 1024;
 long long d=dx*1LL*dx+dy*1LL*dy;
 if(d<=175LL*175)return 1024;
 if(d>=215LL*215)return 0;
 return (int)((215LL*215-d)*1024/(215LL*215-175LL*175));
}
static int contactPixel(int x,int y){if(x<0||y<0||x>=WID||y>=WID||bodyReady<0)return 0;return (body[y*WID+x]>>24)>64;}
/* An actual fast approach, not nearby lateral motion, causes fear. */
static int fastApproach(long long before,long long after,int speed){
 return after<175LL*175&&before-after>1600&&speed>=1700;
}
static void contactMoodTick(UL now,POINT p,RECT r){
 int contact=contactPixel(p.x-r.left,p.y-r.top),mag=lastCursor.x==-99999?0:absval(p.x-lastCursor.x)+absval(p.y-lastCursor.y);UL span=now>sampleAt?now-sampleAt:16;
 if(lastCursor.x!=-99999&&!grabbed){
  int dx=p.x-(r.left+72),dy=p.y-(r.top+72),ox=lastCursor.x-(r.left+72),oy=lastCursor.y-(r.top+72);
  long long after=dx*1LL*dx+dy*1LL*dy,before=ox*1LL*ox+oy*1LL*oy;
  int speed=(int)(mag*1000LL/(long long)(span<8?8:span));
  if(fastApproach(before,after,speed)){lastMotion=now;eventMood(8,1900,now);}
 }
 if(contact&&!contactState){UL idle=now-lastMotion;contactAt=now;lastMotion=now;
  if(autoMoods&&!lifeOwnsMood()){if(idle>90000)eventMood(2,1500,now);else if(mag*1000LL/(long long)(span<8?8:span)>1700)eventMood(2,1400,now);else eventMood(11,1500,now);}}
 else if(!contact&&contactState){lastMotion=now;contactAt=0;}
 if((contact||dayPhase==1)&&mag>=2)lastMotion=now;contactState=contact;lastCursor=p;sampleAt=now;
 if(!autoMoods||now<moodHold||lifeOwnsMood())return;
 UL idle=now-lastMotion,hover=contact&&contactAt?now-contactAt:0;
 int wanted=dayMood(contact?(hover>=4500?13:hover>=1500?4:11):(idle>=90000?15:idle>=30000?14:0),phaseIdle(now,idle),contact);
 if(wanted!=candidate){candidate=wanted;candidateAt=now;return;}
 if(wanted!=mood&&now-candidateAt>=700&&now-moodAt>=1200)setMood(wanted,0,now);
}
static void moodTick(UL now,POINT p,RECT r){
 if(!tracking){contactMoodTick(now,p,r);return;}
 int dx=p.x-(r.left+72),dy=p.y-(r.top+72);long long dist=dx*1LL*dx+dy*1LL*dy;
 if(lastCursor.x==-99999){lastCursor=p;sampleAt=now;oldDist=dist;nearState=dist<175LL*175;hoverState=dist<75LL*75;hoverAt=hoverState?now:0;return;}
 int mx=p.x-lastCursor.x,my=p.y-lastCursor.y,mag=absval(mx)+absval(my);
 UL span=now>sampleAt?now-sampleAt:16;UL wasIdle=now-lastMotion;int speed=(int)(mag*1000LL/(long long)(span<8?8:span));
 int entering=!nearState&&dist<175LL*175;
 if(entering){nearState=1;if(lastEntry&&now-lastEntry<6000)entries++;else entries=1;lastEntry=now;}
 else if(nearState&&dist>215LL*215)nearState=0;
 if(!hoverState&&dist<70LL*70){hoverState=1;hoverAt=now;}
 else if(hoverState&&dist>88LL*88){hoverState=0;hoverAt=0;}
 if(mag>=2){lastMotion=now;
  if(!grabbed&&fastApproach(oldDist,dist,speed))eventMood(8,1900,now); // rapid approach
   else if(wasIdle>=90000&&!lifeOwnsMood())eventMood(2,1800,now); // sudden return from a nap
   else if(dist<65LL*65&&oldDist<65LL*65&&speed>=3000)eventMood(8,1900,now); // sudden motion directly over face
   else if(entering&&entries>=3)eventMood(9,2300,now); // repeatedly approach and leave
   
   if(nearState&&mag>=8&&absval(moveX)+absval(moveY)>=8&&(mx*1LL*moveX+my*1LL*moveY)<0){
    if(!reversalAt||now-reversalAt>1400){reversalAt=now;reversals=1;}else reversals++;
    if(reversals>=3){eventMood(10,2300,now);reversals=0;reversalAt=now;}
   }
  moveX=mx;moveY=my;
 }
 lastCursor=p;sampleAt=now;oldDist=dist;
 if(!autoMoods||now<moodHold||lifeOwnsMood())return;
 UL idle=now-lastMotion,hover=hoverState&&hoverAt?now-hoverAt:0;
 int wanted=dayMood(baselineMood(idle,nearState,hoverState,hover),phaseIdle(now,idle),nearState);
 // A baseline needs to be stable for a short period, avoiding twitchy expression changes.
 if(wanted!=candidate){candidate=wanted;candidateAt=now;return;}
 if(wanted!=mood&&now-candidateAt>=700&&now-moodAt>=1200)setMood(wanted,0,now);
}
static int absval(int x){return x<0?-x:x;}static int clamp(int x,int a,int b){return x<a?a:x>b?b:x;}
static int scaledFor(int v,int pct){return v>=0?(v*pct+50)/100:-((-v*pct+50)/100);}
static int unscaledFor(int v,int pct){return v>=0?(v*100+pct/2)/pct:-((-v*100+pct/2)/pct);}
static int petPixels(int v){return scaledFor(v,petScale);}
static int petUnits(int v){return unscaledFor(v,petScale);}
static int dpiPct(void){return clamp((petDpi*100+48)/96,75,400);}
static int effectiveScale(int dpi,int size){return clamp((dpi*size+48)/96,50,300);}
static U lerpPixel(U a,U b,U f){
 U r=(((a&0x00ff00ff)*(256-f)+(b&0x00ff00ff)*f)>>8)&0x00ff00ff;
 U g=(((((a>>8)&0x00ff00ff)*(256-f)+((b>>8)&0x00ff00ff)*f)>>8)&0x00ff00ff)<<8;
 return r|g;
}
/* Interpolate premultiplied BGRA, preserving transparent edges without a white halo. */
static void scalePixels(const U*src,int sw,int sh,U*dst,int dw,int dh){
 if(sw==dw&&sh==dh){for(int i=0;i<sw*sh;i++)dst[i]=src[i];return;}
 for(int y=0;y<dh;y++){
  int sy=clamp((2*y+1)*sh*128/dh-128,0,(sh-1)*256),y0=sy>>8,y1=y0<sh-1?y0+1:y0;U fy=sy&255;
  for(int x=0;x<dw;x++){
   int sx=clamp((2*x+1)*sw*128/dw-128,0,(sw-1)*256),x0=sx>>8,x1=x0<sw-1?x0+1:x0;U fx=sx&255;
   dst[y*dw+x]=lerpPixel(lerpPixel(src[y0*sw+x0],src[y0*sw+x1],fx),lerpPixel(src[y1*sw+x0],src[y1*sw+x1],fx),fy);
  }
 }
}
typedef U(*DpiWindowFn)(H);
typedef U(*DpiSystemFn)(void);
static int windowDpi(H h){
 H u=p_LoadLibraryW(S("user32.dll"));if(!u)return 96;
 DpiWindowFn f=(DpiWindowFn)p_GetProcAddress(u,"GetDpiForWindow");
 DpiSystemFn g=(DpiSystemFn)p_GetProcAddress(u,"GetDpiForSystem");
 int dpi=h&&f?(int)f(h):g?(int)g():96;p_FreeLibrary(u);return dpi>=72&&dpi<=768?dpi:96;
}
static RECT monitorRect(int work);
static int createMainSurface(int pct){
 int w=scaledFor(WID,pct),h=scaledFor(WINH,pct);if(mainSurface&&mainW==w&&mainH==h){petScale=pct;return 1;}
 H dc=p_GetDC(0);BI bi={0};bi.size=sizeof(bi);bi.width=w;bi.height=-h;bi.planes=1;bi.bits=32;U*bits=0;
 H next=p_CreateDIBSection(dc,&bi,0,(void**)&bits,0,0);p_ReleaseDC(0,dc);
 if(!next||!bits){if(next)p_DeleteObject(next);return 0;}
 H prev=p_SelectObject(mem,next);if(!prev||prev==(H)(L)-1){p_DeleteObject(next);return 0;}
 if(bmp)p_DeleteObject(bmp);else oldbmp=prev;
 bmp=next;mainSurface=bits;mainW=w;mainH=h;petScale=pct;mainBodyValid=0;presentedClockW=-1;lastframe=-1;return 1;
}
static void mainScaleAt(H h,int dpi,int size,RECT *suggested){
 RECT r;if(!p_GetWindowRect(h,&r))return;int oldW=mainW,oldPad=petPixels(TOPPAD),oldBody=petPixels(WID);
 if(!createMainSurface(effectiveScale(dpi,size)))return;petDpi=dpi;petSize=size;
 int x=suggested?suggested->left:r.left+(oldW-mainW)/2;
 int y=suggested?suggested->top:r.top+oldPad+oldBody/2-petPixels(TOPPAD)-petPixels(WID)/2;
 if(!suggested&&win){RECT m=monitorRect(1);x=clamp(x,m.left,m.right-mainW);y=clamp(y,m.top,m.bottom-mainH);}
 p_SetWindowPos(h,0,x,y,mainW,mainH,0x14);
 if(grabbed){p_GetWindowRect(h,&base);p_GetCursorPos(&grab);softRebase(p_GetTickCount64(),grab.x,grab.y);}
 lastCursor.x=-99999;nearState=hoverState=contactState=0;candidate=-1;lastframe=-1;
}

static U blendrgb(U a,U b,int k){int ar=(a>>16)&255,ag=(a>>8)&255,ab=a&255,br=(b>>16)&255,bg=(b>>8)&255,bb=b&255;return (U)(((ar*(256-k)+br*k)>>8)<<16|((ag*(256-k)+bg*k)>>8)<<8|((ab*(256-k)+bb*k)>>8));}
/* Eye color is independent of body tint; white is the default. */
static U eyeforrgb(U c){(void)c;return blackEyes?0x090c13:0xffffff;}
static int eyeShadowFor(U c){int lum=(((c>>16)&255)*77+((c>>8)&255)*150+(c&255)*29)/256;return blackEyes?clamp((120-lum)*100/115,0,100):clamp((lum-120)*100/115,0,100);}
static void loadEyePreference(void){blackEyes=ini[0]&&p_GetPrivateProfileIntW(S("desk"),S("blackEyes"),0,ini)==1;eyeColor=eyeforrgb(palette[color]);eyeContrast=eyeShadowFor(palette[color]);}
static void chooseEyeColor(int dark){blackEyes=dark!=0;eyeColor=eyeforrgb(palette[color]);eyeContrast=eyeShadowFor(palette[color]);put(S("blackEyes"),blackEyes);lastframe=-1;lastTint=-1;}
static U currenttint(UL now){UL t=now-colorAt;int k=t>=260?256:(int)(t*256/260);int inv=256-k;k=256-(inv*inv/256)*inv/256;U tint=blendrgb(palette[colorPrev],palette[color],k);eyeColor=eyeforrgb(tint);eyeContrast=eyeShadowFor(tint);return tint;}
static U tintBody(U p,U tint){U a=p>>24;if(!a)return 0;return (a<<24)|(((((tint>>16)&255)*a+127)/255)<<16)|(((((tint>>8)&255)*a+127)/255)<<8)|(((tint&255)*a+127)/255);}
static U recolor(U p,U tint){
 U alpha=p>>24;if(!alpha||(tint==palette[0]&&!blackEyes))return p;
 int r=((p>>16)&255)*255/alpha,g=((p>>8)&255)*255/alpha,b=(p&255)*255/alpha;
 int k=clamp((r-17)*256/227,0,256),gg=26+222*k/256,bb=39+216*k/256;
 if(absval(g-gg)>22||absval(b-bb)>22)return p;
 U v=blendrgb(tint,eyeforrgb(tint),k);
 /* Preserve the selected eye color in Orbit. A narrow contrasting
    AA fringe improves readability without recoloring the eye core. */
 if(k>0&&k<256){
  int strength=eyeShadowFor(tint),fringe=(k<128?k:256-k)*strength/128;
  if(blackEyes)v=blendrgb(v,0x939db5,fringe/2);else{int keep=256-fringe/2;v=(((v>>16)&255)*keep/256<<16)|(((v>>8)&255)*keep/256<<8)|((v&255)*keep/256);}
 }
 return (alpha<<24)|(((v>>16)&255)*alpha/255<<16)|(((v>>8)&255)*alpha/255<<8)|((v&255)*alpha/255);
}

static int nearest(int x,int unit){return x>=0?(x+unit/2)/unit:-((-x+unit/2)/unit);}
static U frame_for(int x,int y,int blink){int a=clamp(nearest(x,128)+6,0,12),b=clamp(nearest(y,112)+5,0,10);return (b*13+a)*3+blink;}
static int step(int old,int target){int d=target-old;return absval(d)<5?target:old+d/5;}
#include "vector_render.h"
static int decode(int index,U *dest){
 if(index>=VECTOR_START){
  if(!vectorMask(index,WID,WID,1,1,0,0,logicalMask))return 0;
  for(int i=0;i<WID*WID;i++)dest[i]=tintBody((U)logicalMask[i]<<24,palette[0]);return 1;
 }
 if(!decodeOrbitHD(index))return 0;orbitAt(dest,WID,WID,palette[0]);return 1;
}
/* Legacy helper retained for preview/tests; live clocks use the daily work interval. */
static int remain(int h,int m,int sec,int target){int x=target*60-h*3600-m*60-sec;return x<0?x+86400:x;}
static void pairtime(W*p,int n){p[0]='0'+n/10;p[1]='0'+n%10;}
static void timeText(W*b,int m){pairtime(b,m/60);b[2]=':';pairtime(b+3,m%60);b[5]=0;}
static int selectedTime(int h,int m){return h>=0&&h<24&&m>=0&&m<60?h*60+m:-1;}
/* Gregorian day number allows correct crossing at midnight, including month/year boundaries. */
static int clockDay(int y,int m,int d){
 static const int before[]={0,31,59,90,120,151,181,212,243,273,304,334};
 int yr=y-1;return yr*365+yr/4-yr/100+yr/400+before[m-1]+d+(m>2&&y%4==0&&(y%100!=0||y%400==0));
}
static int validWork(int start,int end){return start>=0&&end<1440&&start<end;}
static int isWorkDay(int dow){return dow>=0&&dow<7&&((workDays>>dow)&1);}
static int workInside(int sec){return sec>=startmin*60&&sec<endmin*60;}
static int departDay=-1,departSecond=-1,departPending=0,departFiredDay=-1;
static int departCross(int day,int sec,int target){
 int dueDay=-1;
 if(departDay==day&&departSecond>=startmin*60&&departSecond<target&&sec>=target)dueDay=day;
 departDay=day;departSecond=sec;
 if(dueDay<0||dueDay<=departFiredDay)return 0;
 departFiredDay=dueDay;return 1;
}
static void resetDepartureClock(void){departDay=-1;departSecond=-1;departPending=0;departFiredDay=-1;}
#include "lunch_clock.h"
static void pollClock(UL now){
 if(!clockOn&&!lunchOn){setDayPhase(0,now);updateLunchPresence(now,-1);if(clockValue>=0){clockValue=-1;clockKind=0;}return;}
 if(clockPoll==now/1000&&clockValue>=0)return;
 clockPoll=now/1000;ST t;p_GetLocalTime(&t);int day=clockDay(t.year,t.month,t.day),sec=t.h*3600+t.m*60+t.s;
 if(!isWorkDay(t.dow)){
  setDayPhase(3,now);departPending=0;lunchPending=0;
  departDay=day;departSecond=sec;lunchDay=day;lunchSecond=sec;
  updateLunchPresence(now,-1);lunchEnding=0;
  if(clockKind!=3||clockValue!=0){clockKind=3;clockValue=0;}return;
 }
 setDayPhase(lunchOn&&lunchInside(sec)?2:workInside(sec)?1:3,now);
 if(departDay>=0&&departDay!=day)departPending=0;
 int work=clockOn&&workInside(sec)?endmin*60-sec:-1;
 if(clockOn&&departCross(day,sec,endmin*60)){departPending=1;work=0;}
 if(lunchOn){if(lunchCross(day,sec))lunchPending=1;if(!lunchInside(sec))lunchPending=0;}
 updateLunchPresence(now,sec);
 int kind=0,n=chooseClock(sec,work,&kind);
 if(n!=clockValue||kind!=clockKind){clockValue=n;clockKind=kind;}
}
static void refreshCountdown(void){resetStretch();resetDepartureClock();clockValue=-1;pollClock(p_GetTickCount64());lastframe=-1;}
static int applyWorkTime(int sh,int sm,int eh,int em){
 int a=selectedTime(sh,sm),b=selectedTime(eh,em);if(!validWork(a,b))return 0;
 startmin=a;endmin=b;clockOn=1;put(S("startmin"),a);put(S("endmin"),b);put(S("clockOn"),1);refreshCountdown();return 1;
}
static void refreshWorkDays(void){resetStretch();resetDepartureClock();resetLunchClock();clockValue=-1;pollClock(p_GetTickCount64());lastframe=-1;}
static void refreshLunch(void){resetStretch();resetLunchClock();clockValue=-1;pollClock(p_GetTickCount64());lastframe=-1;}
static int applyLunchTime(int sh,int sm,int eh,int em){
 int a=selectedTime(sh,sm),b=selectedTime(eh,em);if(!validLunch(a,b))return 0;
 lunchStart=a;lunchEnd=b;lunchOn=1;put(S("lunchStart"),a);put(S("lunchEnd"),b);put(S("lunchOn"),1);refreshLunch();return 1;
}
static void maybeDeparture(void);
static void maybeLunch(UL now);
static void animateDeparture(UL now);
static H departAnim;
static int clockRW=WID,clockRH=TOPPAD;static float clockK=1.f;
static void clockpix(int x,int y,U rgb,U a){if(x<0||x>=clockRW||y<0||y>=clockRH)return;U old=canvas[y*clockRW+x],q=255-a;U oa=old>>24;U r=((rgb>>16)&255),g=((rgb>>8)&255),b=rgb&255;canvas[y*clockRW+x]=((a+(oa*q+127)/255)<<24)|(((r*a+((old>>16)&255)*q+127)/255)<<16)|(((g*a+((old>>8)&255)*q+127)/255)<<8)|((b*a+(old&255)*q+127)/255);}
/* A quiet pill with antialiased, rounded seven-segment strokes. No ghost segments. */
static const unsigned char segments[10]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
static float clockabs(float v){return v<0?-v:v;}
static void clockpill(float cx,float cy,float hw,float hh,float radius,U rgb,U alpha){
 for(int y=0;y<clockRH;y++)for(int x=0;x<clockRW;x++){
  int hits=0;
  for(int sy=0;sy<4;sy++)for(int sx=0;sx<4;sx++){
   float dx=clockabs((x+(sx+.5f)*.25f)/clockK-cx)-(hw-radius),dy=clockabs((y+(sy+.5f)*.25f)/clockK-cy)-(hh-radius);
   if(dx<0)dx=0;if(dy<0)dy=0;
   if(dx*dx+dy*dy<=radius*radius)hits++;
  }
  if(hits)clockpix(x,y,rgb,alpha*hits/16);
 }
}
static void clockstroke(float x1,float y1,float x2,float y2,float rad,U rgb,U alpha){
 float vx=x2-x1,vy=y2-y1,len=vx*vx+vy*vy;
 int l=clamp((int)(((x1<x2?x1:x2)-rad)*clockK)-1,0,clockRW-1),r=clamp((int)(((x1>x2?x1:x2)+rad)*clockK)+1,0,clockRW-1);
 int t=clamp((int)(((y1<y2?y1:y2)-rad)*clockK)-1,0,clockRH-1),b=clamp((int)(((y1>y2?y1:y2)+rad)*clockK)+1,0,clockRH-1);
 for(int y=t;y<=b;y++)for(int x=l;x<=r;x++){
  int hits=0;
  for(int sy=0;sy<4;sy++)for(int sx=0;sx<4;sx++){
   float dx=(x+(sx+.5f)*.25f)/clockK-x1,dy=(y+(sy+.5f)*.25f)/clockK-y1,proj=len?(dx*vx+dy*vy)/len:0;
   if(proj<0)proj=0;if(proj>1)proj=1;dx-=proj*vx;dy-=proj*vy;
   if(dx*dx+dy*dy<=rad*rad)hits++;
  }
  if(hits)clockpix(x,y,rgb,alpha*hits/16);
 }
}
static void numeral(int x,int y,int n,U c){
 unsigned char b=segments[n];
 static const float lines[7][4]={{1.8f,0,6.2f,0},{8,1.8f,8,6.2f},{8,9.8f,8,14.2f},{1.8f,16,6.2f,16},{0,9.8f,0,14.2f},{0,1.8f,0,6.2f},{1.8f,8,6.2f,8}};
 for(int i=0;i<7;i++)if(b&(1<<i))clockstroke(x+lines[i][0],y+lines[i][1],x+lines[i][2],y+lines[i][3],.92f,c,255);
}
/* A solitary crescent centered over the pet, no pill or lettering. */
static void drawRestClock(void){
 U fg=0x9d91d7;
 for(int y=0;y<clockRH;y++)for(int x=0;x<clockRW;x++){
  int hits=0;
  for(int sy=0;sy<4;sy++)for(int sx=0;sx<4;sx++){
   float dx=(x+(sx+.5f)*.25f)/clockK-72,dy=(y+(sy+.5f)*.25f)/clockK-14;
   if(dx*dx+dy*dy<=81&&(dx-5.0f)*(dx-5.0f)+(dy+4.0f)*(dy+4.0f)>76.0f)hits++;
  }
  if(hits)clockpix(x,y,fg,255*hits/16);
 }
}
/* Quiet, localized reminder chip in place of the countdown. Font-free
   monoline glyphs keep the native executable lightweight and DPI crisp. */
#include "stretch_badge.h"
static int headerKind(void){return stretchBadgeActive?4:clockKind;}
static int headerValue(void){return stretchBadgeActive?stretchBadgePhase:clockValue;}
static void drawclock(void){
 if(!clockVisible())return;
 if(stretchBadgeActive){drawStretchBadge();return;}
 if(clockKind==3){drawRestClock();return;}
 float hw=61;
 U edge=clockKind==1?0xd4a168:clockKind==2?0x78caba:0x9fc3ed;
 U bg=clockKind==1?0x38271d:clockKind==2?0x123b38:0x426b9a;
 clockpill(72,15.5f,hw,13.0f,13,0x050a13,42);
 clockpill(72,14.5f,hw-1,12.0f,12,edge,150);
 clockpill(72,14.5f,hw-1.75f,11.25f,11.25f,bg,246);
 if(clockKind){
  U fg=clockKind==1?0xffd39f:0xb8f0dc;
  /* Small bowl + steam icon at left, no text needed at tiny sizes. */
  clockpill(26,16,7,5,5,fg,255);clockstroke(20,12,32,12,.85f,fg,255);
  clockstroke(23,7,23,9,.7f,fg,220);clockstroke(27,6,27,9,.7f,fg,220);
 }else{
  /* Same size/position as the bowl icon: a tiny open laptop. */
  U fg=0xe0eeff;
  clockstroke(20,8,32,8,.82f,fg,255);
  clockstroke(20,8,20,17,.82f,fg,255);
  clockstroke(32,8,32,17,.82f,fg,255);
  clockstroke(20,17,32,17,.82f,fg,255);
  clockstroke(20,17,18,20,.85f,fg,255);
  clockstroke(32,17,34,20,.85f,fg,255);
  clockstroke(18,20,34,20,.99f,fg,255);
 }
 int h=clockValue/3600,m=clockValue/60%60,s=clockValue%60;
 int value[]={h/10,h%10,m/10,m%10,s/10,s%10};
 U c=clockKind==1?0xffe5bf:clockKind==2?0xcaf6e9:clockValue?0xf1f7ff:0xc9f4d9;
 int x=43;
 for(int i=0;i<6;i++){
  numeral(x,6,value[i],c);x+=12;
  if(i==1||i==3){clockstroke(x-.5f,11,x-.5f,11,1.1f,c,210);clockstroke(x-.5f,17,x-.5f,17,1.1f,c,210);x+=6;}
 }
}
static U cachedClock[WID*TOPPAD];static int cachedClockValue=-2,cachedClockKind=-1,cachedClockLang=-1;
static void presentClock(void){
 if(!clockVisible()){for(int i=0;i<WID*TOPPAD;i++)canvas[i]=0;return;}
 if(cachedClockValue!=headerValue()||cachedClockKind!=headerKind()||cachedClockLang!=zh){
  U *saved=canvas;canvas=cachedClock;for(int i=0;i<WID*TOPPAD;i++)canvas[i]=0;
  drawclock();canvas=saved;cachedClockValue=headerValue();cachedClockKind=headerKind();cachedClockLang=zh;
 }
 for(int i=0;i<WID*TOPPAD;i++)canvas[i]=cachedClock[i];
}
/* Draw the digital clock at native monitor pixel density, rather than magnifying its low-DPI raster. */
static U highClock[WID*3*TOPPAD*3];static int highClockW,highClockH,highClockValue=-2,highClockKind=-1,highClockLang=-1;
static void renderNativeClock(U*target,int w,int h,int pct){
 int ch=scaledFor(TOPPAD,pct);if(ch>h)ch=h;
 if(!clockVisible())return;
 if(w==WID&&ch==TOPPAD)return;
 if(highClockW!=w||highClockH!=ch||highClockValue!=headerValue()||highClockKind!=headerKind()||highClockLang!=zh){
  U *save=canvas;canvas=highClock;clockRW=w;clockRH=ch;clockK=(float)w/WID;
  for(int i=0;i<w*ch;i++)highClock[i]=0;
  drawclock();canvas=save;clockRW=WID;clockRH=TOPPAD;clockK=1.f;
  highClockW=w;highClockH=ch;highClockValue=headerValue();highClockKind=headerKind();highClockLang=zh;
 }
 for(int i=0;i<w*ch;i++)target[i]=highClock[i];
}
static B present(void){presentClock();for(int i=0;i<WID*WID;i++)canvas[WID*TOPPAD+i]=pixels[i];if(!mainSurface)return 0;scalePixels(canvas,WID,WINH,mainSurface,mainW,mainH);renderNativeClock(mainSurface,mainW,mainH,petScale);POINT src={0,0};SIZE sz={mainW,mainH};BLEND blend={0,0,255,1};return p_UpdateLayeredWindow(win,0,0,&sz,mem,&src,0,&blend,2);}
static int bodyNativeH(void){return mainH-petPixels(TOPPAD);}
static U *nativeBody(void){return mainSurface+mainW*petPixels(TOPPAD);}
static int headerChanged(void){
 int visible=clockVisible(),ph=petPixels(TOPPAD);
 return presentedClockW!=mainW||presentedClockH!=ph||presentedClockVisible!=visible||
  (visible&&(presentedClockValue!=headerValue()||presentedClockKind!=headerKind()||presentedClockLang!=zh));
}
static B presentNative(void){
 if(!mainSurface)return 0;
 int ph=petPixels(TOPPAD),dirty=headerChanged(),visible=clockVisible();
 /* Main DIB retains the last native header and body, so changing one never
    recomputes the other. No low-DPI header resampling underneath HiDPI glyphs. */
 if(dirty){
  if(!visible){for(int i=0;i<mainW*ph;i++)mainSurface[i]=0;}
  else if(mainW==WID&&ph==TOPPAD){presentClock();for(int i=0;i<mainW*ph;i++)mainSurface[i]=canvas[i];}
  else renderNativeClock(mainSurface,mainW,mainH,petScale);
 }
 POINT src={0,0};SIZE sz={mainW,mainH};BLEND blend={0,0,255,1};
 B ok=p_UpdateLayeredWindow(win,0,0,&sz,mem,&src,0,&blend,2);
 if(ok){mainBodyValid=1;presentedClockW=mainW;presentedClockH=ph;presentedClockVisible=visible;
  presentedClockValue=headerValue();presentedClockKind=headerKind();presentedClockLang=zh;}
 return ok;
}
#include "plush_render.h"
static void drawLunchRest(U *dst,int w,int h,UL now);
static void showframe(int index){
 UL now=p_GetTickCount64();U tint=currenttint(now);if(index==lastframe&&(int)tint==lastTint){if(headerChanged())presentNative();return;}
 if(!decodeOrbitHD(index)||!mainSurface)return;
 orbitAt(nativeBody(),mainW,bodyNativeH(),tint);
 if(plush)furOrbit(nativeBody(),mainW,bodyNativeH(),tint);
 if(lunchActive)drawLunchRest(nativeBody(),mainW,bodyNativeH(),now);
 if(presentNative()){lastframe=index;lastTint=(int)tint;}
}
static float fabsf2(float x){return x<0?-x:x;}
static float mix(float a,float b,float k){return a+(b-a)*k;}
static float smooth01(float x){if(x<0)x=0;if(x>1)x=1;return x*x*(3-2*x);}
static void gesturePose(int kind,int ms,float *sx,float *sy,float *ox,float *oy){
 *sx=1;*sy=1;*ox=0;*oy=0;
 if(kind==1||kind==3){
  float t=ms<85?smooth01(ms/85.f):ms<185?1-smooth01((ms-85)/100.f):0;
  float rebound=ms<185?0:ms<260?smooth01((ms-185)/75.f):1-smooth01((ms-260)/100.f);
  *sx=1+(kind==3?.06f:.11f)*t-.04f*rebound;*sy=1-.12f*t+.06f*rebound;*oy=3*t-2*rebound;
 }else if(kind==STRETCH_GESTURE){
  if(ms<STRETCH_BOUNCE_MS){
   int hop=ms/480,t=ms%480;
   float crouch=smooth01(t/65.f)*(1-smooth01((t-65)/45.f));
   float jump=(t<75||t>380)?0:4.f*((t-75)/305.f)*(1-(t-75)/305.f);
   float land=smooth01((t-375)/45.f)*(1-smooth01((t-420)/60.f));
   *sx=1+.07f*crouch-.045f*jump+.06f*land;*sy=1-.09f*crouch+.07f*jump-.075f*land;
   *oy=3.f*crouch-(hop==0?15.f:18.f)*jump+3.f*land;return;
  }
  ms-=STRETCH_BOUNCE_MS;
  /* Slow inhale, full-body vertical stretch, two side releases, gentle settle. */
  float prep=smooth01(ms/280.f)*(1-smooth01((ms-280)/260.f));
  float tall=smooth01((ms-320)/540.f)*(1-smooth01((ms-1550)/740.f));
  float left=smooth01((ms-900)/340.f)*(1-smooth01((ms-1240)/360.f));
  float right=smooth01((ms-1570)/340.f)*(1-smooth01((ms-1910)/360.f));
  float settle=smooth01((ms-2220)/230.f)*(1-smooth01((ms-2450)/380.f));
  *sx=1+.07f*prep-.105f*tall+.055f*settle;*sy=1-.09f*prep+.235f*tall-.06f*settle;
  *ox=-5.f*left+5.f*right;*oy=3.f*prep-8.f*tall+2.f*settle;
 }else if(kind==4){int phase=ms/70;float q=smooth01((ms%70)/70.f);float a=phase==0?0:(phase%2?3.f:-3.f)*(1-phase/6.f),b=phase>=5?0:(phase%2?-3.f:3.f)*(1-(phase+1)/6.f);*ox=mix(a,b,q);*sy=.97f+.03f*smooth01(ms/420.f);}
}
static int stretchBlink(int ms){
 if(ms<STRETCH_BOUNCE_MS)return 1000;ms-=STRETCH_BOUNCE_MS;
 float closed=smooth01((ms-280)/320.f)*(1-smooth01((ms-1550)/460.f));
 return 1000-(int)(closed*820);
}
static U spriteSample(float x,float y){
 int ix=(int)x,iy=(int)y;if(x<0||y<0||x>=WID-1||y>=WID-1)return 0;
 U a=gesturePixels[iy*WID+ix],b=gesturePixels[iy*WID+ix+1],c=gesturePixels[(iy+1)*WID+ix],d=gesturePixels[(iy+1)*WID+ix+1];int u=(int)((x-ix)*256),v=(int)((y-iy)*256);U out=0;
 for(int sh=0;sh<32;sh+=8){int aa=(a>>sh)&255,bb=(b>>sh)&255,cc=(c>>sh)&255,dd=(d>>sh)&255;int top=aa*(256-u)+bb*u,bot=cc*(256-u)+dd*u;U q=(U)((top*(256-v)+bot*v+32768)>>16);out|=q<<sh;}
 return out;
}
static void applyGesture(int kind,int ms){
 float sx,sy,ox,oy;gesturePose(kind,ms,&sx,&sy,&ox,&oy);
 if(sx==1&&sy==1&&ox==0&&oy==0)return;
 for(int i=0;i<WID*WID;i++)gesturePixels[i]=pixels[i];
 float invx=1.f/sx,invy=1.f/sy;
 for(int y=0;y<WID;y++)for(int x=0;x<WID;x++)pixels[y*WID+x]=spriteSample((x-71.5f-ox)*invx+71.5f,(y-71.5f-oy)*invy+71.5f);
}

/* At rest: centered gaze, short gentle glances, then return to center.
   Only the untracked fraction uses this autonomous look. */
static void ambientGaze(UL elapsed,int *x,int *y){
 static const struct {int start,end,x,y;} glances[]={
  {4200,6600,-288,-46},{11500,13700,272,-35},
  {18600,20900,-35,-220},{26900,29200,230,100},
  {35000,37500,-220,135}
 };
 int t=(int)(elapsed%42000);*x=0;*y=0;
 for(int i=0;i<(int)(sizeof(glances)/sizeof(glances[0]));i++){
  int a=glances[i].start,b=glances[i].end;
  if(t<a||t>=b)continue;
  float k=t<a+520?smooth01((t-a)/520.f):t>b-620?smooth01((b-t)/620.f):1.f;
  *x=(int)(glances[i].x*k);*y=(int)(glances[i].y*k);return;
 }
}
static int displayGaze(int ambient,int mouse,int att){return (ambient*(1024-att)+mouse*att)/1024;}
static float ease(float t){float d=1.f-t;return 1.f-d*d*d*d*d;}
static void matrixsingle(int sh,int mo,int x,int y,int eye,float *o){
 float fx=(float)clamp(x,-768,768)/128.f+6.f,fy=(float)clamp(y,-560,560)/112.f+5.f;
 int ix=(int)fx,iy=(int)fy;if(ix>=12)ix=11;if(iy>=10)iy=9;float u=fx-ix,v=fy-iy;
 int top=iy*13+ix,bot=(iy+1)*13+ix;
 for(int j=0;j<9;j++){const float (*l)[2][9]=moodGrid[sh][mo];o[j]=mix(mix(l[top][eye][j],l[top+1][eye][j],u),mix(l[bot][eye][j],l[bot+1][eye][j],u),v);}
}
static void matrixat(int x,int y,int eye,float *o){
 UL now=p_GetTickCount64();float st=morphing?ease((float)clamp((int)(now-shapeAt),0,450)/450.f):1.f,mt=ease((float)clamp((int)(now-moodAt),0,450)/450.f);
 float a[9],b[9],c[9],d[9];
 matrixsingle(shapeFrom,moodFrom,x,y,eye,a);matrixsingle(shape,moodFrom,x,y,eye,b);matrixsingle(shapeFrom,mood,x,y,eye,c);matrixsingle(shape,mood,x,y,eye,d);
 for(int j=0;j<9;j++)o[j]=mix(mix(a[j],b[j],st),mix(c[j],d[j],st),mt);
}
static int inside(float u,float v,float hw,float hh){float r=hw<hh?hw:hh;float xx=fabsf2(u)-(hw-r),yy=fabsf2(v)-(hh-r);if(xx<0)xx=0;if(yy<0)yy=0;return xx*xx+yy*yy<=r*r;}
static void renderEyeAt(U *dst,int w,int h,const float*e,int blink){
 float k=0.06f+0.94f*(float)blink/1000.f;
 float a=e[0],b=e[1]*k,c=e[2],d=e[3]*k,m=e[4],n=e[5],det=a*d-b*c;
 if(fabsf2(det)<0.001f||e[6]<0.001f)return;
 float inv=1.f/det,scalex=w/316.f,scaley=h/316.f,worldx=316.f/w,worldy=316.f/h;
 float hw=e[7],hh=e[8];float hx=fabsf2(a)*hw+fabsf2(c)*hh,hy=fabsf2(b)*hw+fabsf2(d)*hh;
 /* A soft contact shadow and warmer material distinguish plush eyes
    from the flat vector style, without changing their animated geometry. */
 int shadowStrength=plush?58+eyeContrast/3:eyeContrast;float pad=shadowStrength?5.f:0.f;
 int l=clamp((int)((m-hx-pad+158)*scalex)-1,0,w-1),r=clamp((int)((m+hx+pad+158)*scalex)+2,0,w-1);
 int t=clamp((int)((n-hy-pad+158)*scaley)-1,0,h-1),bot=clamp((int)((n+hy+pad+158)*scaley)+2,0,h-1);
 for(int y=t;y<=bot;y++)for(int x=l;x<=r;x++){
  U base=dst[y*w+x],alpha=base>>24;if(!alpha)continue;int hits=0;U paint=eyeColor;
  if(shadowStrength){
   float dx=(x+.5f)*worldx-158-m,dy=(y+.5f)*worldy-158-n;
   float ux=(d*(dx-.8f)-c*(dy-2.0f))*inv,uy=(-b*(dx-.8f)+a*(dy-2.0f))*inv;
   float rad=hw<hh?hw:hh,px=fabsf2(ux)-(hw-rad),py=fabsf2(uy)-(hh-rad);if(px<0)px=0;if(py<0)py=0;
   float ext=rad+3.0f,dist2=px*px+py*py;
   float shade=(ext*ext-dist2)/(ext*ext-rad*rad);shade=smooth01(shade);
   U keep=256-(U)clamp((int)(shade*e[6]*shadowStrength),0,shadowStrength);
   U rb=base&255,gg=(base>>8)&255,rr=(base>>16)&255;
   if(blackEyes&&eyeContrast)base=lerpPixel(base,tintBody(alpha<<24,0x939db5),(U)clamp((int)(shade*e[6]*eyeContrast),0,eyeContrast));
   else base=(alpha<<24)|(((rr*keep+128)>>8)<<16)|(((gg*keep+128)>>8)<<8)|((rb*keep+128)>>8);
   dst[y*w+x]=base;
   if(plush){
    float localY=(-b*dx+a*dy)*inv;int light=clamp((int)(-localY*7.f/(hh>1?hh:1)), -7,7);
    U eye=blackEyes?0x10151e:blendrgb(0xf3eedc,0xfffcf5,eyeContrast*2);
    paint=((U)clamp((int)((eye>>16)&255)+light,0,255)<<16)|((U)clamp((int)((eye>>8)&255)+light,0,255)<<8)|(U)clamp((int)(eye&255)+light,0,255);
   }
  }
  for(int sy=0;sy<3;sy++)for(int sx=0;sx<3;sx++){
   float dx=(x+(sx+.5f)/3.f)*worldx-158-m,dy=(y+(sy+.5f)/3.f)*worldy-158-n;
   hits+=inside((d*dx-c*dy)*inv,(-b*dx+a*dy)*inv,hw,hh);
  }
  if(hits){U q=(U)(hits*256.f*e[6]/9.f);if(q>256)q=256;U br=base&255,bg=(base>>8)&255,rr=(base>>16)&255;
   br=(br*(256-q)+((paint&255)*alpha/255)*q+128)>>8;bg=(bg*(256-q)+(((paint>>8)&255)*alpha/255)*q+128)>>8;rr=(rr*(256-q)+(((paint>>16)&255)*alpha/255)*q+128)>>8;
   dst[y*w+x]=(alpha<<24)|(rr<<16)|(bg<<8)|br;}
 }
}
static void rendereye(float*e,int blink){renderEyeAt(pixels,WID,WID,e,blink);}
static int renderPoseNative(U *dst,int w,int h,int bi,U tint,const float eyes[2][9],int blink,float sx,float sy,float ox,float oy){
 eyeColor=eyeforrgb(tint);eyeContrast=eyeShadowFor(tint);
 if(!plush||!furBody(dst,w,h,bi,tint,sx,sy,ox,oy)){
  if(!nativeMaskReady(bi,w,h,sx,sy,ox,oy))return 0;
  for(int i=0;i<w*h;i++)dst[i]=tintBody((U)nativeMask[i]<<24,tint);
 }
 for(int i=0;i<2;i++){
  float e[9];for(int k=0;k<9;k++)e[k]=eyes[i][k];
  e[0]*=sx;e[2]*=sx;e[1]*=sy;e[3]*=sy;e[4]=e[4]*sx+ox*316.f/WID;e[5]=e[5]*sy+oy*316.f/WID;
  renderEyeAt(dst,w,h,e,blink);
 }
 return 1;
}
static int renderIdleNative(U *dst,int w,int h,int bi,U tint,const float eyes[2][9],int blink,int g,int ms){
 float sx=1,sy=1,ox=0,oy=0;if(g)gesturePose(g,ms,&sx,&sy,&ox,&oy);
 if(lunchActive){sx*=.94f;sy*=.93f;oy-=7.f;}
 return renderPoseNative(dst,w,h,bi,tint,eyes,blink,sx,sy,ox,oy);
}
static int renderInteractiveNative(U *dst,int w,int h,int bi,U tint,const float eyes[2][9],int blink,int g,int ms){
 float sx=1,sy=1,ox=0,oy=0;if(g)gesturePose(g,ms,&sx,&sy,&ox,&oy);
 if(g!=STRETCH_GESTURE&&softBusy())softCompose(&sx,&sy,&ox,&oy);
 else if(!g&&!morphing&&!lunchActive)lifeCompose(&sx,&sy,&ox,&oy);
 if(lunchActive){sx*=.94f;sy*=.93f;oy-=7.f;}
 return renderPoseNative(dst,w,h,bi,tint,eyes,blink,sx,sy,ox,oy);
}
#include "lunch_render.h"
/* Short motion accents only while hopping, outside the body silhouette. */
static void drawStretchRays(U *dst,int w,int h,int ms){
 if(ms<75||ms>=STRETCH_BOUNCE_MS)return;
 int t=ms%480;if(t<75||t>=380)return;
 float f=(t-75)/305.f,pulse=4*f*(1-f);int a=(int)(220*pulse);
 MealCanvas c={dst,w,h,w/144.f,h/144.f};U gold=0xc6964e;
 for(int side=-1;side<=1;side+=2){
  float x=72+side*56,y=59-12*f;
  mealStroke(c,x,y,x+side*8,y-6,1.12f,gold,a);
  mealStroke(c,x+side*2,y+10,x+side*10,y+8,1.f,gold,a);
  mealStroke(c,x,y+19,x+side*7,y+22,.9f,gold,a*3/4);
 }
}
static void showidle(int x,int y,int blink){
 UL now=p_GetTickCount64();int mstep=clamp((int)(now-moodAt),0,450),sstep=morphing?clamp((int)((now-shapeAt)*60/1000),0,27):27;
 int bi=morphing?(int)transitionStart[shapeFrom][shape]+sstep:(int)shapeStart[shape];U tint=currenttint(now);
 int mc=mood*512+mstep,mealBucket=lunchActive?(int)(now/125):-1;
 if(mealBucket==mealRestBucket&&!gesture&&!softBusy()&&lastLifeStamp==life.stamp&&lastframe==-2&&x==oldx&&y==oldy&&blink==oldblink&&bi==oldBody&&mc==oldMood&&(int)tint==lastTint&&!morphing){
  if(headerChanged())presentNative();return;
 }
 /* Logical decoded body is retained for cursor hit-testing only. The visible
    sprite is rendered once, directly at monitor pixel density. The departure
    snapshot is downsampled on demand, not synthesized every 16 ms. */
 if(bodyReady!=bi){if(!decode(bi,body))return;bodyReady=bi;}
 float e[2][9];for(int i=0;i<2;i++)matrixat(x,y,i,e[i]);
 int ms=gesture?(int)(now-gestureAt):0;
 if(mainSurface&&renderInteractiveNative(nativeBody(),mainW,bodyNativeH(),bi,tint,e,blink,gesture,ms)){
 if(lunchActive)drawLunchRest(nativeBody(),mainW,bodyNativeH(),now);
 if(gesture==STRETCH_GESTURE)drawStretchRays(nativeBody(),mainW,bodyNativeH(),ms);
 if(presentNative()){mealRestBucket=mealBucket;lastframe=-2;oldx=x;oldy=y;oldblink=blink;oldBody=bi;oldMood=mc;oldMix=attention;lastTint=(int)tint;lastLifeStamp=life.stamp;}
 }
}
static int quietTick(UL now);
static void trayPulse(UL now);
static void trayHidePet(void);
static void pollStretch(UL now);
static UL desktopIdle(UL now);
static int stretchBusy(void);
static int tickInterval(UL now,int busy,int near,int phase){
 if(manualHidden||quietHidden)return 250;
 if(busy||near||now-renderMotionAt<1000||phase<200||phase>3600)return 16;
 return 50;
}
static void setPetTimer(int ms){if(ms!=petTimerMs&&p_SetTimer(win,1,(U)ms,0))petTimerMs=ms;}
static void tick(void){
 UL now=p_GetTickCount64(),dt=now-started;if(departAnim){animateDeparture(now);return;}pollClock(now);trayPulse(now);updateStretchBadge(now);
 if(manualHidden||quietTick(now)){lifeReset();lastLifeStamp=-1;if(softBusy()){softReset();lastframe=-1;}departPending=0;lunchPending=0;lunchEnding=0;resetStretch();dismissStretchBadge();if(gesture==STRETCH_GESTURE)gesture=0;setPetTimer(250);return;}
 int wasSoft=softBusy();softAdvance(now);if(wasSoft&&!softBusy())lastframe=-1;
 pollStretch(now);
 int soon=0;int normalBlink=lifeBlink(dt,&soon);
 int interval=tickInterval(now,grabbed||softBusy()||gesture||react>=0||morphing||pendingMulti||lunchAnimating||now-moodAt<500,(nearState||contactState)&&now-renderMotionAt<1000,soon?40:1000);
 if(life.stage==LIFE_ASLEEP&&!grabbed&&!gesture&&react<0&&!morphing&&!lunchAnimating)interval=100;
 int a0,b0,a1,b1;ambientGaze(dt,&a0,&b0);ambientGaze(dt+50,&a1,&b1);
 if(interval==50&&!lifeOwnsMood()&&(a0!=a1||b0!=b1))interval=33;setPetTimer(interval);
 if(departPending)dismissStretchBadge();maybeDeparture();maybeLunch(now);if(lunchAnimating){setPetTimer(16);animateLunch(now);return;}flushMulti(now);
 if(gesture&&now-gestureAt>=(UL)gestureDuration(gesture)){gesture=0;lastframe=-1;}
 restoreFixedMood(now);
 UL localIdle=desktopIdle(now);if(localIdle<1200&&localIdle<now-lastMotion)lastMotion=now-localIdle;
 POINT p;RECT r;int petNear=0;
 if(morphing&&now-shapeAt>=450){morphing=0;shapeFrom=shape;if(shapeQueued>=0){int q=shapeQueued;shapeQueued=-1;chooseShape(q);}}
 if(p_GetCursorPos(&p)&&p_GetWindowRect(win,&r)){p.x=petUnits(p.x);p.y=petUnits(p.y);r.left=petUnits(r.left);r.top=petUnits(r.top)+TOPPAD;
  if((tracking||gazeTarget(0,p.x-(r.left+WID/2),p.y-(r.top+WID/2)))&&(lastCursor.x!=p.x||lastCursor.y!=p.y)){renderMotionAt=now;setPetTimer(16);}
  moodTick(now,p,r);
  int dx=p.x-(r.left+WID/2),dy=p.y-(r.top+WID/2);petNear=gazeTarget(0,dx,dy)>0;
  attention=step(attention,gazeTarget(tracking,dx,dy));
  int denom=absval(dx)>absval(dy)?absval(dx):absval(dy);if(denom<110)denom=110;
  gx=step(gx,dx*768/denom);gy=step(gy,dy*560/denom);
 }else{attention=step(attention,0);gx=step(gx,384);gy=step(gy,-336);}
 int previousLife=life.stage;
 int forced=stretchBusy();
 int fear=mood==8&&now<moodHold;
 lifeUpdate(now,localIdle,autoMoods,forced||fear,dayPhase==3||dayPhase==0,petNear);
 if(autoMoods&&!forced&&!fear&&now>=moodHold){
  int wanted=lifeMood();
  if(wanted>=0&&wanted!=mood)setMood(wanted,0,now);
  else if(life.stage==LIFE_WAKING&&previousLife!=LIFE_WAKING)setMood(petNear?4:(dayPhase==1?1:0),1250,now);
 }
 if(life.stage!=previousLife){lastframe=-1;setPetTimer(16);}
 if(react>=0){UL i=(now-reactStart)*60/1000;if(i<reactions[react].count){showframe(reactions[react].start+(int)i);return;}react=-1;lastframe=-1;}
 int blink=life.stage==LIFE_ASLEEP?life.openness:normalBlink;if(life.openness<blink)blink=life.openness;if(grabbed&&!moved&&now-pressAt>300){int held=clamp(1000-(int)((now-pressAt-300)*850/300),150,1000);if(blink>held)blink=held;}
 if(gesture==STRETCH_GESTURE){int b=stretchBlink((int)(now-gestureAt));if(blink>b)blink=b;}
 int ax,ay;ambientGaze(dt,&ax,&ay);
 if(life.stage==LIFE_ASLEEP){ax=ay=0;gx=gy=attention=0;}
 showidle(displayGaze(ax,gx,attention),displayGaze(ay,gy,attention),blink);
}
/* Native, read-only hour and minute drop-down lists. */
#define CB_ADDSTRING 0x143
#define CB_GETCURSEL 0x147
#define CB_SETCURSEL 0x14e
static L timeProc(H h,U msg,UL w,L l){
 if(msg==0x111){U id=w&0xffff;
  if(id==1){
   int a=(int)p_SendMessageW(timeHour,CB_GETCURSEL,0,0),b=(int)p_SendMessageW(timeMinute,CB_GETCURSEL,0,0);
   int c=(int)p_SendMessageW(timeEndHour,CB_GETCURSEL,0,0),d=(int)p_SendMessageW(timeEndMinute,CB_GETCURSEL,0,0);
   if(timeMode?applyLunchTime(a,b,c,d):applyWorkTime(a,b,c,d))p_DestroyWindow(h);
   else p_MessageBoxW(h,timeMode?tr(S("Lunch end must be later than lunch start."),S("午饭结束时间必须晚于开始时间。")):tr(S("Work end must be later than work start."),S("下班时间必须晚于上班时间。")),timeMode?tr(S("Lunch time"),S("午饭时间")):tr(S("Work hours"),S("工作时间")),0x30);
   return 0;
  }
  if(id==2){p_DestroyWindow(h);return 0;}
 }
 if(msg==0x10){p_DestroyWindow(h);return 0;}
 if(msg==2){timeDialog=0;timeHour=0;timeMinute=0;timeEndHour=0;timeEndMinute=0;timeMode=0;if(timeFont){p_DeleteObject(timeFont);timeFont=0;}return 0;}
 return p_DefWindowProcW(h,msg,w,l);
}
static void fillTimeCombo(H combo,int count,int selected,H font){
 p_SendMessageW(combo,0x30,(UL)font,1);
 for(int i=0;i<count;i++){W b[3];pairtime(b,i);b[2]=0;p_SendMessageW(combo,CB_ADDSTRING,0,(L)b);}
 p_SendMessageW(combo,CB_SETCURSEL,selected,0);
}
/* Both schedules use the same native dropdown layout. */
static void showScheduleDialog(int lunch){
 if(timeDialog){p_SetForegroundWindow(timeDialog);return;}
 timeMode=lunch;
 WC wc={0};wc.size=sizeof(wc);wc.proc=timeProc;wc.inst=inst;wc.cursor=p_LoadCursorW(0,(const W*)32512);wc.brush=(H)16;wc.name=S("BloubClockSettings");p_RegisterClassExW(&wc);
 RECT r;p_GetWindowRect(win,&r);int dp=dpiPct();RECT mr=monitorRect(1);
 int x=clamp(r.left-scaledFor(67,dp),mr.left,mr.right-scaledFor(290,dp)),y=clamp(r.top-scaledFor(95,dp),mr.top,mr.bottom-scaledFor(252,dp));
 timeDialog=p_CreateWindowExW(8,wc.name,(lunch?tr(S("Lunch break"),S("午饭时间")):tr(S("Work hours"),S("设置工作时间"))),0x00c80000,x,y,scaledFor(290,dp),scaledFor(252,dp),win,0,inst,0);
 if(!timeDialog){timeMode=0;return;}
 timeFont=p_CreateFontW(-scaledFor(13,dp),0,0,0,400,0,0,0,1,0,0,5,0,S("Segoe UI"));H font=timeFont?timeFont:p_GetStockObject(17);
 for(int i=0;i<2;i++){
  int row=14+i*68,minutes=lunch?(i?lunchEnd:lunchStart):(i?endmin:startmin);
  H label=p_CreateWindowExW(0,S("STATIC"),lunch?(i?tr(S("Lunch ends"),S("午休结束")):tr(S("Lunch starts"),S("开始吃饭"))):(i?tr(S("Work ends"),S("下班时间")):tr(S("Work starts"),S("上班时间"))),0x50000000,scaledFor(20,dp),scaledFor(row,dp),scaledFor(240,dp),scaledFor(20,dp),timeDialog,0,inst,0);
  H hh=p_CreateWindowExW(0,S("COMBOBOX"),S(""),0x50210003,scaledFor(52,dp),scaledFor(row+24,dp),scaledFor(78,dp),scaledFor(200,dp),timeDialog,(H)(UL)(300+i*2),inst,0);
  H mid=p_CreateWindowExW(0,S("STATIC"),S(":"),0x50000001,scaledFor(132,dp),scaledFor(row+26,dp),scaledFor(12,dp),scaledFor(22,dp),timeDialog,0,inst,0);
  H mm=p_CreateWindowExW(0,S("COMBOBOX"),S(""),0x50210003,scaledFor(146,dp),scaledFor(row+24,dp),scaledFor(78,dp),scaledFor(200,dp),timeDialog,(H)(UL)(301+i*2),inst,0);
  if(!hh||!mm){p_DestroyWindow(timeDialog);return;}
  if(label)p_SendMessageW(label,0x30,(UL)font,1);if(mid)p_SendMessageW(mid,0x30,(UL)font,1);
  fillTimeCombo(hh,24,minutes/60,font);fillTimeCombo(mm,60,minutes%60,font);
  if(i){timeEndHour=hh;timeEndMinute=mm;}else{timeHour=hh;timeMinute=mm;}
 }
 H hint=p_CreateWindowExW(0,S("STATIC"),lunch?tr(S("Daily lunch break, local time."),S("每天午饭时间（本地时间）")):tr(S("Off duty outside work hours."),S("非工作时段显示休息。")),0x50000001,scaledFor(10,dp),scaledFor(151,dp),scaledFor(258,dp),scaledFor(24,dp),timeDialog,0,inst,0);
 H ok=p_CreateWindowExW(0,S("BUTTON"),tr(S("Start"),S("开始倒计时")),0x50010001,scaledFor(34,dp),scaledFor(181,dp),scaledFor(100,dp),scaledFor(27,dp),timeDialog,(H)1,inst,0);
 H cancel=p_CreateWindowExW(0,S("BUTTON"),tr(S("Cancel"),S("取消")),0x50010000,scaledFor(144,dp),scaledFor(181,dp),scaledFor(100,dp),scaledFor(27,dp),timeDialog,(H)2,inst,0);
 if(!ok||!cancel){p_DestroyWindow(timeDialog);return;}
 H labels[]={hint,ok,cancel};for(int i=0;i<3;i++)if(labels[i])p_SendMessageW(labels[i],0x30,(UL)font,1);
 p_ShowWindow(timeDialog,5);p_SetForegroundWindow(timeDialog);p_SetFocus(timeHour);
}
static void showTimeDialog(void){showScheduleDialog(0);}
static void showLunchDialog(void){showScheduleDialog(1);}
/* Updates are checked only on explicit click. No tokens, installation, or background network use. */
#define APP_VERSION "v0.2.6"
#define APP_VERSION_CODE 2006
#define UPDATE_RESULT 0x8014
#define DOWNLOAD_RESULT 0x8015
static H aboutWindow;
static const W *releasesUrl=S("https://github.com/lianzc81/BloubPet/releases");
static int updateBusy=0,updateFound=-1;
static char updateJson[262144];
/* Integer encoding major/minor/patch; only exact numeric version tags are accepted. */
static int versionTag(const char *p,int n){
 if(n&&p[0]=='v'){p++;n--;}
 int v=0,i=0;
 for(int k=0;k<3;k++){
  int part=0,c=0;while(i<n&&p[i]>='0'&&p[i]<='9'){part=part*10+p[i++]-'0';if(++c>3)return -1;}
  if(!c||part>999)return -1;v=v*1000+part;
  if(k<2){if(i>=n||p[i]!='.')return -1;i++;}
 }
 return i==n?v:-1;
}
static int jsonSpace(char c){return c==' '||c=='\n'||c=='\r'||c=='\t';}
static int releaseVersion(const char *p,int n){
 int depth=0,best=-1;
 for(int i=0;i<n;i++){
  if(p[i]=='{'||p[i]=='['){depth++;continue;}
  if(p[i]=='}'||p[i]==']'){depth--;continue;}
  if(p[i]!='"')continue;
  int a=i+1,j=a,escaped=0;
  while(j<n&&p[j]!='"'){if(p[j]=='\\'){escaped=1;j++;}j++;}
  if(j>=n)break;
  if(depth==2&&!escaped&&j-a==8&&p[a]=='t'&&p[a+1]=='a'&&p[a+2]=='g'&&p[a+3]=='_'&&p[a+4]=='n'&&p[a+5]=='a'&&p[a+6]=='m'&&p[a+7]=='e'){
   int k=j+1;while(k<n&&jsonSpace(p[k]))k++;
   if(k<n&&p[k++]==':'){while(k<n&&jsonSpace(p[k]))k++;if(k<n&&p[k]=='"'){int b=++k;while(k<n&&p[k]!='"'&&p[k]!='\\')k++;if(k<n&&p[k]=='"'){int v=versionTag(p+b,k-b);if(v>best)best=v;i=k;continue;}}}
  }
  i=j;
 }
 return best;
}
static void versionText(W *b,int v){*b=0;append(b,S("v"));number(b,v/1000000);append(b,S("."));number(b,v/1000%1000);append(b,S("."));number(b,v%1000);}
static U updateWorker(H unused){
 (void)unused;int found=-1;H session=0,connect=0,request=0;
 session=p_WinHttpOpen(S("BloubPet/" APP_VERSION),4,0,0,0);
 if(!session)session=p_WinHttpOpen(S("BloubPet/" APP_VERSION),0,0,0,0);
 if(session){
  p_WinHttpSetTimeouts(session,4000,4000,4000,7000);
  connect=p_WinHttpConnect(session,S("api.github.com"),443,0);
  if(connect)request=p_WinHttpOpenRequest(connect,S("GET"),S("/repos/lianzc81/BloubPet/releases?per_page=10"),0,0,0,0x00800000);
  if(request&&p_WinHttpSendRequest(request,0,0,0,0,0,0)&&p_WinHttpReceiveResponse(request,0)){
   U status=0,sz=sizeof(status);
   if(p_WinHttpQueryHeaders(request,0x20000013,0,&status,&sz,0)&&status==200){
    U total=0,n=0;int ok=1;
    while(total<sizeof(updateJson)){
     U remain=(U)sizeof(updateJson)-total;
     if(!p_WinHttpReadData(request,updateJson+total,remain<8192?remain:8192,&n)){ok=0;break;}
     if(!n)break;total+=n;
    }
    if(ok)found=releaseVersion(updateJson,(int)total);
   }
  }
 }
 if(request)p_WinHttpCloseHandle(request);if(connect)p_WinHttpCloseHandle(connect);if(session)p_WinHttpCloseHandle(session);
 p_PostMessageW(win,UPDATE_RESULT,0,(L)found);return 0;
}
static void openPage(H parent,const W *url){
 H rc=p_ShellExecuteW(parent,S("open"),url,0,0,1);
 if((UL)rc<=32)p_MessageBoxW(parent,tr(S("Could not open the default browser."),S("无法打开默认浏览器。")),tr(S("BloubPet"),S("桌宠Bloub")),0x30);
}
/* Official release asset metadata: require exact asset name, size and SHA-256. */
static int keyeq(const char*p,int n,const char*k){int i=0;while(k[i]&&i<n&&p[i]==k[i])i++;return i==n&&!k[i];}
static int hexval(char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:-1;}
static int digestValue(const char*p,int n,unsigned char*out){
 if(n!=71||!keyeq(p,7,"sha256:"))return 0;
 for(int i=0;i<32;i++){int a=hexval(p[7+2*i]),b=hexval(p[8+2*i]);if(a<0||b<0)return 0;out[i]=(unsigned char)(a*16+b);}
 return 1;
}
static int assetMetadata(const char*p,int n,U *size,unsigned char *sha){
 int depth=0,assetDepth=0,name=0,digest=0;UL bytes=0;unsigned char local[32];
 for(int i=0;i<n;i++){
  char c=p[i];
  if(c=='{'||c=='['){depth++;if(assetDepth&&depth==assetDepth+1&&c=='{'){name=0;digest=0;bytes=0;}continue;}
  if(c=='}'||c==']'){
   if(assetDepth&&depth==assetDepth+1&&c=='}'&&name&&digest&&bytes>=64&&bytes<=100*1024*1024ULL){*size=(U)bytes;for(int k=0;k<32;k++)sha[k]=local[k];return 1;}
   if(assetDepth&&depth==assetDepth&&c==']')assetDepth=0;depth--;continue;
  }
  if(c!='"')continue;int a=i+1,j=a,escaped=0;
  while(j<n&&p[j]!='"'){if(p[j]=='\\'){escaped=1;j++;}j++;}
  if(j>=n)break;
  int k=j+1;while(k<n&&jsonSpace(p[k]))k++;
  if(!escaped&&k<n&&p[k]==':'){
   k++;while(k<n&&jsonSpace(p[k]))k++;
   if(depth==1&&keyeq(p+a,j-a,"assets")&&k<n&&p[k]=='['){assetDepth=depth+1;i=k-1;continue;}
   if(assetDepth&&depth==assetDepth+1&&k<n){
    if(keyeq(p+a,j-a,"size")){
     UL v=0;int z=k;
     while(z<n&&p[z]>='0'&&p[z]<='9'){v=v*10+(p[z++]-'0');if(v>100*1024*1024ULL){v=0;break;}}
     bytes=v;
    }else if(k<n&&p[k]=='"'){
     int start=++k,end=start;
     while(end<n&&p[end]!='"'&&p[end]!='\\')end++;
     if(end<n&&p[end]=='"'){
      if(keyeq(p+a,j-a,"name"))name=keyeq(p+start,end-start,"BloubPet.exe");
      else if(keyeq(p+a,j-a,"digest"))digest=digestValue(p+start,end-start,local);
      i=end;continue;
     }
    }
   }
  }
  i=j;
 }
 return 0;
}
typedef struct{U a;W b,c;unsigned char d[8];} GUID;
static const GUID downloadsGuid={0x374de290,0x123f,0x4565,{0x91,0x64,0x39,0xc4,0x92,0x5e,0x46,0x7b}};
static int downloadVersion=0;static W downloadFolder[1024],downloadFile[1100],downloadPart[1120];
static unsigned char downloadBuffer[32768],hashObject[4096];
static int copyWide(W*dst,int cap,const W*src){int i=0;while(i<cap-1&&src[i]){dst[i]=src[i];i++;}dst[i]=0;return !src[i];}
static int downloadLocation(int version){
 W *path=0;int hr=p_SHGetKnownFolderPath(&downloadsGuid,0,0,&path);
 if(hr<0||!path){if(path)p_CoTaskMemFree(path);return 0;}
 int ok=copyWide(downloadFolder,1000,path);p_CoTaskMemFree(path);if(!ok)return 0;
 W tag[32];versionText(tag,version);
 for(int n=1;n<=99;n++){
  downloadFile[0]=0;append(downloadFile,downloadFolder);append(downloadFile,S("\\BloubPet-"));append(downloadFile,tag);
  if(n>1){append(downloadFile,S("-"));number(downloadFile,n);}append(downloadFile,S(".exe"));
  downloadPart[0]=0;append(downloadPart,downloadFile);append(downloadPart,S(".part"));
  if(p_GetFileAttributesW(downloadFile)==0xffffffffU&&p_GetFileAttributesW(downloadPart)==0xffffffffU)return 1;
 }
 return 0;
}
static H httpGet(const W*host,const W*path,H *session,H *connect){
 *session=p_WinHttpOpen(S("BloubPet/" APP_VERSION),4,0,0,0);*connect=0;
 if(!*session)*session=p_WinHttpOpen(S("BloubPet/" APP_VERSION),0,0,0,0);
 if(!*session)return 0;
 p_WinHttpSetTimeouts(*session,4000,4000,5000,15000);
 *connect=p_WinHttpConnect(*session,host,443,0);if(!*connect)return 0;
 H req=p_WinHttpOpenRequest(*connect,S("GET"),path,0,0,0,0x00800000);
 if(!req)return 0;
 U status=0,sz=sizeof(status);
 if(!p_WinHttpSendRequest(req,0,0,0,0,0,0)||!p_WinHttpReceiveResponse(req,0)||!p_WinHttpQueryHeaders(req,0x20000013,0,&status,&sz,0)||status!=200){p_WinHttpCloseHandle(req);return 0;}
 return req;
}
static void closeHttp(H req,H connection,H session){if(req)p_WinHttpCloseHandle(req);if(connection)p_WinHttpCloseHandle(connection);if(session)p_WinHttpCloseHandle(session);}
static U downloadWorker(H unused){
 (void)unused;int done=0,created=0;U expected=0,total=0,n=0;unsigned char digest[32],actual[32],prefix[2]={0};
 H session=0,connect=0,req=0,file=(H)(L)-1,alg=0,hash=0;
 W tag[32],apiPath[160]={0},filePath[180]={0};versionText(tag,downloadVersion);
 append(apiPath,S("/repos/lianzc81/BloubPet/releases/tags/"));append(apiPath,tag);
 req=httpGet(S("api.github.com"),apiPath,&session,&connect);
 if(!req)goto cleanup;
 while(total<sizeof(updateJson)){
  U left=(U)sizeof(updateJson)-total;
  if(!p_WinHttpReadData(req,updateJson+total,left<8192?left:8192,&n))goto cleanup;
  if(!n)break;total+=n;
 }
 if(!assetMetadata(updateJson,(int)total,&expected,digest))goto cleanup;
 closeHttp(req,connect,session);req=connect=session=0;
 if(!downloadLocation(downloadVersion))goto cleanup;
 append(filePath,S("/lianzc81/BloubPet/releases/download/"));append(filePath,tag);append(filePath,S("/BloubPet.exe"));
 req=httpGet(S("github.com"),filePath,&session,&connect);if(!req)goto cleanup;
 U objLen=0,got=0;
 if(p_BCryptOpenAlgorithmProvider(&alg,S("SHA256"),0,0)<0||p_BCryptGetProperty(alg,S("ObjectLength"),(unsigned char*)&objLen,4,&got,0)<0||!objLen||objLen>sizeof(hashObject))goto cleanup;
 if(p_BCryptCreateHash(alg,&hash,hashObject,objLen,0,0,0)<0)goto cleanup;
 file=p_CreateFileW(downloadPart,0x40000000,0,0,1,0x80,0);
 if(file==(H)(L)-1)goto cleanup;created=1;total=0;
 for(;;){
  if(!p_WinHttpReadData(req,downloadBuffer,sizeof(downloadBuffer),&n))goto cleanup;
  if(!n)break;
  if((UL)total+n>expected)goto cleanup;
  for(U j=0;j<n&&total+j<2;j++)prefix[total+j]=downloadBuffer[j];
  U wrote=0;if(p_BCryptHashData(hash,downloadBuffer,n,0)<0||!p_WriteFile(file,downloadBuffer,n,&wrote,0)||wrote!=n)goto cleanup;
  total+=n;
 }
 if(total!=expected||prefix[0]!='M'||prefix[1]!='Z'||p_BCryptFinishHash(hash,actual,32,0)<0)goto cleanup;
 for(int i=0;i<32;i++)if(actual[i]!=digest[i])goto cleanup;
 p_CloseHandle(file);file=(H)(L)-1;
 if(!p_MoveFileW(downloadPart,downloadFile))goto cleanup;
 created=0;done=1;
 cleanup:
 if(file!=(H)(L)-1)p_CloseHandle(file);
 if(created)p_DeleteFileW(downloadPart);
 if(hash)p_BCryptDestroyHash(hash);if(alg)p_BCryptCloseAlgorithmProvider(alg,0);
 closeHttp(req,connect,session);
 p_PostMessageW(win,DOWNLOAD_RESULT,0,done);return 0;
}
static void beginDownload(int version){
 if(updateBusy)return;updateBusy=1;downloadVersion=version;
 if(aboutWindow)p_SendMessageW(aboutWindow,0x46f,403,0);
 H t=p_CreateThread(0,0,downloadWorker,0,0,0);
 if(t)p_CloseHandle(t);else p_PostMessageW(win,DOWNLOAD_RESULT,0,0);
}
static void finishDownload(int success){
 H parent=aboutWindow?aboutWindow:win;updateBusy=0;
 if(aboutWindow)p_SendMessageW(aboutWindow,0x46f,403,1);
 if(!success){p_MessageBoxW(parent,tr(S("Download unavailable or verification failed. No executable was saved."),S("下载失败或校验未通过，未保存新的 EXE。")),tr(S("Update"),S("下载更新")),0x30);return;}
 W b[1400]={0};append(b,tr(S("Download complete and SHA-256 verified.\n\n"),S("下载完成，SHA-256 校验通过。\n\n")));append(b,downloadFile);
 append(b,tr(S("\n\nExit the old version before running the new one. Open Downloads?"),S("\n\n退出旧版后运行新 EXE。是否打开下载文件夹？")));
 if(p_MessageBoxW(parent,b,tr(S("Update downloaded"),S("更新下载完成")),0x24)==6)openPage(parent,downloadFolder);
}
static void beginUpdate(H parent){
 if(updateBusy)return;updateBusy=1;
 if(aboutWindow)p_SendMessageW(aboutWindow,0x46f,403,0);
 H t=p_CreateThread(0,0,updateWorker,0,0,0);
 if(t)p_CloseHandle(t);else p_PostMessageW(win,UPDATE_RESULT,0,-1);
}
static void finishUpdate(int found){
 H parent=aboutWindow?aboutWindow:win;updateBusy=0;updateFound=found;
 if(aboutWindow)p_SendMessageW(aboutWindow,0x46f,403,1);
 if(found<0){
  int a=p_MessageBoxW(parent,tr(S("Could not check GitHub releases. Open the releases page?"),S("暂时无法检查 GitHub 版本，是否打开发布页？")),tr(S("Check updates"),S("检查更新")),0x24);
  if(a==6)openPage(parent,releasesUrl);return;
 }
 if(found<=APP_VERSION_CODE){p_MessageBoxW(parent,tr(S("You have the latest version: " APP_VERSION),S("当前已是最新版本：" APP_VERSION)),tr(S("Check updates"),S("检查更新")),0x40);return;}
 W b[180]={0},v[30];versionText(v,found);
 append(b,tr(S("A new version is available: "),S("发现新版本：")));append(b,v);
 append(b,tr(S("\n\nDownload the verified EXE directly?"),S("\n\n是否直接下载并校验 EXE？")));
 if(p_MessageBoxW(parent,b,tr(S("Update available"),S("发现更新")),0x24)==6)beginDownload(found);
}
/* Native Windows TaskDialog keeps the original system-dialog appearance,
   with a standard Check updates button. */
typedef struct __attribute__((packed)){int id;const W *text;} TDB;
typedef int (*TDCB)(H,U,UL,L,L);
typedef struct __attribute__((packed)){
 U size;H owner,instance;U flags,common;const W *title,*icon,*instruction,*content;
 U buttons;const TDB *buttonList;int defButton;U radios;const TDB *radioList;int defRadio;
 const W *verify,*expanded,*expandText,*collapseText,*footerIcon,*footer;
 TDCB callback;L data;U width;
} TDC;
_Static_assert(sizeof(TDC)==160,"Win64 TASKDIALOGCONFIG is byte-packed");
_Static_assert(sizeof(TDB)==12,"Win64 TASKDIALOG_BUTTON is byte-packed");
static const W plushLicense[] __attribute__((used))=L"MIT License\n\nCopyright (c) 2026 Jérémy Perret\nCopyright (c) 2026 MeowSora\n\nPermission is hereby granted, free of charge, to any person obtaining a copy\nof this software and associated documentation files (the \"Software\"), to deal\nin the Software without restriction, including without limitation the rights\nto use, copy, modify, merge, publish, distribute, sublicense, and/or sell\ncopies of the Software, and to permit persons to whom the Software is\nfurnished to do so, subject to the following conditions:\n\nThe above copyright notice and this permission notice shall be included in all\ncopies or substantial portions of the Software.\n\nTHE SOFTWARE IS PROVIDED \"AS IS\", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR\nIMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,\nFITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE\nAUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER\nLIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,\nOUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE\nSOFTWARE.\n";
static int aboutCallback(H h,U msg,UL w,L l,L data){
 (void)l;(void)data;
 if(msg==0){aboutWindow=h;if(updateBusy)p_SendMessageW(h,0x46f,403,0);}
 else if(msg==2&&w==403){beginUpdate(h);return 1;}
 else if(msg==5){aboutWindow=0;}
 return 0;
}
static const W *aboutText(int chinese){
 const W *en=S("BloubPet " APP_VERSION "\n"
 "Author: lianzc81\n"
 "Original author: Jérémy Perret (MIT)\nPlush textures: MeowSora / Synthetify Labs (MIT)\nSpecial thanks: Miaodan\n\n"
 "Mouse interaction\n"
 "Click: excited\nDouble-click: confused\nTriple-click: orbit\nFour clicks: annoyed\nHold: shy\nDrag: move\nFast approach: scared");
 const W *cn=S("桌宠Bloub " APP_VERSION "\n"
 "作者：lianzc81\n"
 "原作者：Jérémy Perret（MIT）\n毛绒纹理：MeowSora / Synthetify Labs（MIT）\n特别鸣谢：Miaodan\n\n"
 "鼠标互动\n"
 "单击：兴奋\n双击：疑惑\n三击：星环\n四击：生气\n长按：害羞\n拖动：移动\n快速接近：害怕");
 return chinese?cn:en;
}
static void about(H h){
 if(aboutWindow){p_SetForegroundWindow(aboutWindow);return;}
 H library=p_LoadLibraryW(S("comctl32.dll"));
 if(library){
  typedef int(*TaskDialogFn)(const TDC*,int*,int*,B*);
  TaskDialogFn td=(TaskDialogFn)p_GetProcAddress(library,"TaskDialogIndirect");
  if(td){
   TDB button={403,tr(S("Check updates"),S("检查更新"))};
   TDC cfg={0};cfg.size=sizeof(cfg);cfg.owner=h;cfg.flags=8;cfg.common=1;
   cfg.title=tr(S("About BloubPet"),S("关于桌宠Bloub"));cfg.icon=(const W*)(UL)(W)-3;
   cfg.content=aboutText(zh);cfg.buttons=1;cfg.buttonList=&button;cfg.defButton=1;cfg.callback=aboutCallback;
   int clicked=0,hr=td(&cfg,&clicked,0,0);p_FreeLibrary(library);aboutWindow=0;
   if(hr>=0)return;
  }else p_FreeLibrary(library);
 }
 /* Safe fallback for systems without the native task dialog. */
 W plain[1024]={0};append(plain,aboutText(zh));append(plain,tr(S("\n\nCheck for updates?"),S("\n\n是否检查更新？")));
 if(p_MessageBoxW(h,plain,tr(S("About BloubPet"),S("关于桌宠Bloub")),0x24)==6)beginUpdate(h);
}
#include "departure.h"
static void maybeLunch(UL now){
 if(lunchAnimating&&lunchMode!=MEAL_PREVIEW&&(departPending||!lunchOn||(!lunchActive&&lunchMode!=MEAL_OUTRO)))stopLunch();
 int busy=departPending||departDialog||departAnim||menuBusy||grabbed||timeDialog||aboutWindow||updateBusy||softBusy()||gesture||react>=0||pendingMulti||morphing;
 if(busy){if(lunchEnding&&!lunchActive)lunchEnding=0;return;}
 int action=mealAction(now,0);
 if(action){lunchPending=0;lunchEnding=0;startMeal(now,action);}
}
/* Fullscreen suppression is monitor-local and never hides our own UI. */
I(H,GetForegroundWindow,(void));I(U,GetWindowThreadProcessId,(H,U*));I(U,GetCurrentProcessId,(void));
I(int,GetClassNameW,(H,W*,int));I(B,IsIconic,(H));I(int,GetWindowLongW,(H,int));
static int sameText(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static int fullscreenRect(RECT r,RECT m,int style){
 if((style&0x00c00000)==0x00c00000&&(style&0x01000000))return 0; /* ordinary maximized framed window */
 return r.left<=m.left+2&&r.top<=m.top+2&&r.right>=m.right-2&&r.bottom>=m.bottom-2;
}
static int foregroundFullscreen(void){
 H h=p_GetForegroundWindow();if(!h||h==win||p_IsIconic(h))return 0;
 U owner=0;p_GetWindowThreadProcessId(h,&owner);if(!owner||owner==p_GetCurrentProcessId())return 0;
 W cls[80]={0};p_GetClassNameW(h,cls,80);
 if(sameText(cls,S("Progman"))||sameText(cls,S("WorkerW"))||sameText(cls,S("Shell_TrayWnd"))||sameText(cls,S("Shell_SecondaryTrayWnd")))return 0;
 H screen=p_MonitorFromWindow(h,2);if(!screen||screen!=p_MonitorFromWindow(win,2))return 0;
 MONINFO info={0};info.size=sizeof(info);RECT r;
 return p_GetMonitorInfoW(screen,&info)&&p_GetWindowRect(h,&r)&&fullscreenRect(r,info.monitor,p_GetWindowLongW(h,-16));
}
static void quietShow(void){
 if(!quietHidden||manualHidden)return;quietHidden=0;lastCursor.x=-99999;nearState=hoverState=contactState=0;lastframe=-1;
 p_ShowWindow(win,4);setPetTimer(16);
}
static int quietTick(UL now){
 if(manualHidden)return 1;
 if(!quietMode||now<quietOverride){quietShow();return 0;}
 if(now-quietPoll<400)return quietHidden;
 quietPoll=now;
 if(departDialog||departAnim||menuBusy||timeDialog||aboutWindow||updateBusy||grabbed){quietShow();return 0;}
 int hide=foregroundFullscreen();
 if(hide&&!quietHidden){
  if(lunchAnimating)stopLunch();quietHidden=1;p_ShowWindow(win,0);
 }else if(!hide)quietShow();
 return quietHidden;
}
typedef struct{U size,time;} LASTINPUT;
I(B,GetLastInputInfo,(LASTINPUT*));
static UL desktopPollAt=0;static U desktopInput=0;static int desktopKnown=0;
static UL desktopIdle(UL now){
 if(!desktopPollAt||now-desktopPollAt>=250){
  LASTINPUT input={sizeof(input),0};desktopPollAt=now;
  desktopKnown=p_GetLastInputInfo(&input)!=0;if(desktopKnown)desktopInput=input.time;
 }
 return desktopKnown?(U)now-desktopInput:now-lastMotion;
}
static int stretchWorkTime(ST t){
 int sec=t.h*3600+t.m*60+t.s;
 return isWorkDay(t.dow)&&workInside(sec)&&(!lunchOn||!lunchInside(sec));
}
static U idleAge(UL now,U last){return (U)now-last;}
static int stretchBusy(void){
 return departPending||departDialog||departAnim||menuBusy||grabbed||timeDialog||aboutWindow||updateBusy||softBusy()||gesture||react>=0||pendingMulti||morphing||lunchAnimating||lunchActive;
}
static void pollStretch(UL now){
 if(!stretchOn){if(stretchLast||stretchPending)resetStretch();return;}
 if(stretchPoll&&now-stretchPoll<1000)return;
 ST t;p_GetLocalTime(&t);LASTINPUT input={sizeof(input),0};
 int sec=t.h*3600+t.m*60+t.s;
 int status=STRETCH_COUNTING;
 if(!isWorkDay(t.dow)||!workInside(sec))status=STRETCH_OUTSIDE;
 else if(lunchOn&&lunchInside(sec))status=STRETCH_MEAL;
 else if(quietHidden||manualHidden)status=STRETCH_REST;
 else if(!p_GetLastInputInfo(&input))status=STRETCH_UNAVAILABLE;
 U idle=status==STRETCH_COUNTING?idleAge(now,input.time):STRETCH_BREAK_MS;
 if(status==STRETCH_COUNTING&&idle>=STRETCH_BREAK_MS)status=STRETCH_REST;
 /* Same timer criteria as before; record the reason for each reset. */
 advanceStretch(now,idle,status==STRETCH_COUNTING);stretchPoll=now;stretchStatus=status;
 if(takeStretch(idle,stretchBusy())){beginStretch(now);setPetTimer(16);}
}
static void applyStretchSetting(int minutes,int enabled){
 stretchMinutes=validStretchMinutes(minutes);stretchOn=enabled!=0;put(S("stretchMinutes"),stretchMinutes);put(S("stretchOn"),stretchOn);resetStretch();if(!stretchOn){dismissStretchBadge();if(gesture==STRETCH_GESTURE){gesture=0;lastframe=-1;}}
}
#include "click_through.h"
I(B,ModifyMenuW,(H,U,U,UL,const W*)); /* update status when submenu actually opens */
static H stretchStatusMenu=0;
static void stretchStatusText(W *s){
 s[0]=0;
 if(!stretchOn){append(s,tr(S("Reminder off"),S("提醒已关闭")));return;}
 if(stretchPending){append(s,tr(S("Due: waiting for a suitable moment"),S("已到时间，等待提醒")));return;}
 if(stretchStatus==STRETCH_OUTSIDE){append(s,tr(S("Paused: outside work hours"),S("暂停：非工作时段")));return;}
 if(stretchStatus==STRETCH_MEAL){append(s,tr(S("Paused: lunch break"),S("暂停：午饭时间")));return;}
 if(stretchStatus==STRETCH_REST){append(s,tr(S("Paused: resting"),S("暂停：休息中")));return;}
 if(stretchStatus==STRETCH_UNAVAILABLE){append(s,tr(S("Paused: activity unavailable"),S("暂停：无法读取电脑活动")));return;}
 if(stretchStatus==STRETCH_WAIT){append(s,tr(S("Starting timer…"),S("准备计时…")));return;}
 int seconds=stretchRemainingSeconds();
 append(s,tr(S("Next reminder: "),S("下次提醒：")));number(s,seconds/60);append(s,S(":"));if(seconds%60<10)append(s,S("0"));number(s,seconds%60);
}
static void refreshStretchMenuStatus(H menu){
 if(!menu||menu!=stretchStatusMenu)return;
 W status[96];pollStretch(p_GetTickCount64());stretchStatusText(status);
 p_ModifyMenuW(menu,0,0x401,0,status); /* MF_BYPOSITION | MF_GRAYED | MF_STRING */
}
/* Keep list-style settings together, then actions, then independent toggles. */
static H buildContextMenu(void){
 H m=p_CreatePopupMenu(),cs=p_CreatePopupMenu(),ss=p_CreatePopupMenu(),ls=p_CreatePopupMenu(),ts=p_CreatePopupMenu(),gs=p_CreatePopupMenu(),zs=p_CreatePopupMenu(),lunchMenu=p_CreatePopupMenu(),daysMenu=p_CreatePopupMenu(),stretchMenu=p_CreatePopupMenu(),moodsMenu=p_CreatePopupMenu();
 W personality[64]={0},end[80]={0},time[6];W lunchLabel[80]={0};
 append(personality,zh?zhMoods[mood]:moodNames[mood]);append(personality,S("  |  "));append(personality,zh?zhShapes[shape]:shapeNames[shape]);
 p_AppendMenuW(m,1,0,personality);p_AppendMenuW(m,0x800,0,0);
 /* Submenus, in one continuous block. */
 for(int i=0;i<4;i++){static const W *sizes[]={S("75%"),S("100%"),S("125%"),S("150%")};p_AppendMenuW(zs,petSize==75+i*25?8:0,501+i,sizes[i]);}
 for(int i=0;i<8;i++)p_AppendMenuW(ss,shape==i?8:0,200+i,zh?zhShapes[i]:shapeNames[i]);
 for(int i=0;i<12;i++)p_AppendMenuW(cs,color==i?8:0,100+i,zh?zhColors[i]:colorNames[i]);
 p_AppendMenuW(cs,0x800,0,0);
 p_AppendMenuW(cs,blackEyes?0:8,EYE_WHITE_CMD,tr(S("White eyes"),S("白色眼睛")));
 p_AppendMenuW(cs,blackEyes?8:0,EYE_BLACK_CMD,tr(S("Black eyes"),S("黑色眼睛")));
 p_AppendMenuW(ls,zh?0:8,8,S("EN - English"));p_AppendMenuW(ls,zh?8:0,9,S("ZH - 简体中文"));
 p_AppendMenuW(gs,tracking?8:0,1,tr(S("Full screen"),S("全屏追踪")));
 p_AppendMenuW(gs,tracking?0:8,12,tr(S("Nearby only"),S("近距离追踪")));
 append(end,tr(S("Work hours: "),S("设置工作时间：")));timeText(time,startmin);append(end,time);append(end,S(" - "));timeText(time,endmin);append(end,time);p_AppendMenuW(ts,0,11,end);
 p_AppendMenuW(ts,0x10,(UL)daysMenu,tr(S("Workdays"),S("工作日")));
 const W *enDays[]={S("Sunday"),S("Monday"),S("Tuesday"),S("Wednesday"),S("Thursday"),S("Friday"),S("Saturday")};
 const W *cnDays[]={S("星期日"),S("星期一"),S("星期二"),S("星期三"),S("星期四"),S("星期五"),S("星期六")};
 for(int i=0;i<7;i++){int dow=(i+1)%7;p_AppendMenuW(daysMenu,isWorkDay(dow)?8:0,600+dow,zh?cnDays[dow]:enDays[dow]);}
 p_AppendMenuW(ts,0,14,tr(S("Preview departure"),S("预览离场动画")));
 p_AppendMenuW(ts,0x800,0,0);p_AppendMenuW(ts,clockOn?8:0,10,tr(S("Enable"),S("开启")));
 append(lunchLabel,tr(S("Lunch time: "),S("设置午饭时间：")));timeText(time,lunchStart);append(lunchLabel,time);append(lunchLabel,S(" - "));timeText(time,lunchEnd);append(lunchLabel,time);
 p_AppendMenuW(lunchMenu,0,16,lunchLabel);
 p_AppendMenuW(lunchMenu,0,17,tr(S("Preview lunch animation"),S("预览吃饭动画")));
 p_AppendMenuW(lunchMenu,0x800,0,0);p_AppendMenuW(lunchMenu,lunchOn?8:0,18,tr(S("Enable"),S("开启")));
 p_AppendMenuW(m,0x10,(UL)zs,tr(S("Size"),S("大小")));
 p_AppendMenuW(m,0x10,(UL)ss,tr(S("Shape"),S("形状")));
 p_AppendMenuW(m,0x10,(UL)cs,tr(S("Color"),S("颜色")));
 p_AppendMenuW(moodsMenu,autoMoods?8:0,MOOD_AUTO_CMD,tr(S("Auto moods"),S("自动情绪")));
 p_AppendMenuW(moodsMenu,0x800,0,0);
 for(int i=0;i<MOOD_COUNT;i++)p_AppendMenuW(moodsMenu,!autoMoods&&fixedMood==i?8:0,MOOD_FIXED_CMD+i,zh?zhMoods[i]:moodNames[i]);
 p_AppendMenuW(m,0x10,(UL)moodsMenu,tr(S("Expression"),S("表情")));
 p_AppendMenuW(m,0x10,(UL)ls,tr(S("Language"),S("语言")));
 p_AppendMenuW(m,0x10,(UL)gs,tr(S("Eye tracking"),S("视线追踪")));
 p_AppendMenuW(m,0x10,(UL)lunchMenu,tr(S("Lunch countdown"),S("午饭倒计时")));
 p_AppendMenuW(m,0x10,(UL)ts,tr(S("Work countdown"),S("下班倒计时")));
 stretchStatusMenu=stretchMenu;W stretchLabel[96];stretchStatusText(stretchLabel);
 p_AppendMenuW(stretchMenu,1,0,stretchLabel);p_AppendMenuW(stretchMenu,0x800,0,0);
 for(int i=0;i<4;i++){W name[32]={0};number(name,stretchChoices[i]);append(name,tr(S(" minutes"),S(" 分钟")));p_AppendMenuW(stretchMenu,stretchMinutes==stretchChoices[i]?8:0,700+i,name);}
 p_AppendMenuW(stretchMenu,0,741,tr(S("Preview stretch"),S("预览伸懒腰")));
 p_AppendMenuW(stretchMenu,0x800,0,0);p_AppendMenuW(stretchMenu,stretchOn?8:0,740,tr(S("Enable reminder"),S("开启久坐提醒")));
 p_AppendMenuW(m,0x10,(UL)stretchMenu,tr(S("Stretch reminder"),S("久坐提醒")));
 /* Independent checkboxes, below the submenu block. */
 p_AppendMenuW(m,0x800,0,0);
 p_AppendMenuW(m,plush?8:0,15,tr(S("Plush effect"),S("毛绒效果")));
 p_AppendMenuW(m,top?8:0,2,tr(S("Always on top"),S("始终置顶")));
 p_AppendMenuW(m,quietMode?8:0,19,tr(S("Hide in fullscreen"),S("全屏时自动隐藏")));
 p_AppendMenuW(m,(clickThrough?8:0)|(!clickThrough&&!canEnableClickThrough()?1:0),CLICK_THROUGH_CMD,tr(S("Mouse pass-through"),S("鼠标穿透")));
 p_AppendMenuW(m,0x800,0,0);p_AppendMenuW(m,trayRegistered?0:1,20,tr(S("Hide to tray"),S("隐藏到托盘")));p_AppendMenuW(m,0,13,tr(S("About"),S("关于")));p_AppendMenuW(m,0,4,tr(S("Exit"),S("退出")));
 return m;
}
static void menu(H h){
 resetClicks();H m=buildContextMenu();POINT p;p_GetCursorPos(&p);p_SetForegroundWindow(h);
 menuBusy=1;U cmd=p_TrackPopupMenu(m,0x102,p.x,p.y,0,h,0);menuBusy=0;stretchStatusMenu=0;p_DestroyMenu(m);if(cmd>=501&&cmd<=504){mainScaleAt(h,petDpi,75+(cmd-501)*25,0);put(S("petSize"),petSize);persist();return;}if(cmd>=100&&cmd<112){chooseColor(cmd-100);return;}if(cmd>=200&&cmd<208){react=-1;chooseShape(cmd-200);return;}
 if(cmd==EYE_WHITE_CMD||cmd==EYE_BLACK_CMD){chooseEyeColor(cmd==EYE_BLACK_CMD);setPetTimer(16);return;}
 if(cmd==MOOD_AUTO_CMD||(cmd>=MOOD_FIXED_CMD&&cmd<MOOD_FIXED_CMD+MOOD_COUNT)){
  UL now=p_GetTickCount64();resetClicks();gesture=0;react=-1;lastframe=-1;chooseMoodMode(cmd==MOOD_AUTO_CMD?-1:(int)(cmd-MOOD_FIXED_CMD),now);setPetTimer(16);return;
 }
 if(cmd>=700&&cmd<704){applyStretchSetting(stretchChoices[cmd-700],1);return;}
 if(cmd==740){applyStretchSetting(stretchMinutes,!stretchOn);return;}
 if(cmd==741){if(!departDialog&&!departAnim&&!timeDialog&&!aboutWindow&&!updateBusy&&!lunchAnimating){beginStretch(p_GetTickCount64());setPetTimer(16);}return;}
 if(cmd>=600&&cmd<607){workDays^=1<<(cmd-600);put(S("workDays"),workDays);refreshWorkDays();return;}
 if(cmd==20){trayHidePet();return;}
 if(cmd==CLICK_THROUGH_CMD){toggleClickThrough();return;}
 if(cmd==19){quietMode=!quietMode;put(S("quietMode"),quietMode);quietPoll=0;if(!quietMode)quietShow();return;}
 if(cmd==16){showLunchDialog();return;}if(cmd==17){if(!departDialog&&!departAnim&&!timeDialog&&!aboutWindow&&!updateBusy)beginLunch(p_GetTickCount64());return;}if(cmd==18){lunchOn=!lunchOn;put(S("lunchOn"),lunchOn);refreshLunch();return;}
 if(cmd==15){plush=!plush;put(S("plush"),plush);lastframe=-1;return;}if(cmd==8||cmd==9){zh=cmd==9;put(S("zh"),zh);lastframe=-1;return;}if(cmd==10){clockOn=!clockOn;put(S("clockOn"),clockOn);refreshCountdown();return;}if(cmd==11){showTimeDialog();return;}if(cmd==14){if(!updateBusy)showDepartureDialog(1);return;}if(cmd==13){about(h);return;}
 if(cmd==1||cmd==12){tracking=cmd==1;lastCursor.x=-99999;nearState=hoverState=contactState=0;lastMotion=p_GetTickCount64();candidate=-1;persist();}if(cmd==2){top=!top;p_SetWindowPos(h,(H)(L)(top?-1:-2),0,0,0,0,0x13);persist();}if(cmd==4)p_DestroyWindow(h);
}
/* A second launch restores an existing pet, including a hidden or misplaced window. */
static void revealPet(void){
 if(departAnim){departPreview=1;finishDeparture();}
 if(departDialog)closeDepartureDialog();
 manualHidden=0;quietOverride=p_GetTickCount64()+5000;quietShow();
 lastCursor.x=-99999;nearState=hoverState=contactState=0;
 setPetTimer(16);
 RECT r,m=monitorRect(1);
 if(p_GetWindowRect(win,&r)){
  int x=clamp(r.left,m.left,m.right-mainW),y=clamp(r.top,m.top,m.bottom-mainH);
  p_SetWindowPos(win,(H)(L)(top?-1:-2),x,y,0,0,0x11);
 }
 lastframe=-1;p_ShowWindow(win,4);p_SetForegroundWindow(win);
}
#include "tray.h"
static L wnd(H h,U m,UL w,L l){
 if(taskbarCreated&&m==taskbarCreated){trayExplorerRestart();return 0;}
 switch(m){
 case TRAY_CALLBACK:trayEvent(w,l);return 0;
 case RESTORE_PET:if(clickThrough)setClickThrough(0);revealPet();return 0;
 case UPDATE_RESULT:finishUpdate((int)l);return 0;
 case DOWNLOAD_RESULT:finishDownload((int)l);return 0;
 case 0x02e0:{RECT *r=(RECT*)l;int dpi=(int)(w&0xffff);if(dpi>=72&&dpi<=768)mainScaleAt(h,dpi,petSize,r);return 0;}
 case 0x007e:{if(win){RECT r,m=monitorRect(1);if(p_GetWindowRect(h,&r)){int x=clamp(r.left,m.left,m.right-mainW),y=clamp(r.top,m.top,m.bottom-mainH);p_SetWindowPos(h,0,x,y,0,0,0x15);lastframe=-1;}}return 0;}
 case 0x0117:if((H)w==stretchStatusMenu&&stretchStatusMenu)refreshStretchMenuStatus((H)w);break; /* WM_INITMENUPOPUP */
 case 0x0113:if(!departAnim)tick();return 0;
 case 0x0201:{
  if(clickThrough)return 0;
  if(lunchAnimating)stopLunch();grabbed=1;moved=0;pressAt=p_GetTickCount64();p_GetCursorPos(&grab);p_GetWindowRect(h,&base);
  int bodyPress=petUnits((short)((l>>16)&0xffff))>=TOPPAD;
  softDown(pressAt,grab.x,grab.y,bodyPress);if(bodyPress){lifeReset();lastLifeStamp=-1;}if(bodyPress){react=-1;if(gesture==STRETCH_GESTURE)gesture=0;lastframe=-1;}
  setPetTimer(16);p_SetCapture(h);return 0;}
 case 0x0200:if(grabbed){
  POINT pt;if(!p_GetCursorPos(&pt))return 0;int dx=pt.x-grab.x,dy=pt.y-grab.y;
  if(absval(dx)>petPixels(3)||absval(dy)>petPixels(3)){if(!moved){resetClicks();react=-1;gesture=0;lastframe=-1;}moved=1;}
  if(moved){softDrag(p_GetTickCount64(),pt.x,pt.y,petScale);p_SetWindowPos(h,0,base.left+dx,base.top+dy,0,0,0x15);setPetTimer(16);}
 }return 0;
 case 0x0202:if(grabbed){
  UL now=p_GetTickCount64();softUp(now,!moved);grabbed=0;p_ReleaseCapture();lastframe=-1;setPetTimer(16);
  if(moved){RECT r,m=monitorRect(1);if(p_GetWindowRect(h,&r))p_SetWindowPos(h,0,clamp(r.left,m.left,m.right-mainW),clamp(r.top,m.top,m.bottom-mainH),0,0,0x15);persist();}
  else if(stretchBadgeActive&&petUnits((short)((l>>16)&0xffff))<TOPPAD){dismissStretchBadge();}
  else if(petUnits((short)((l>>16)&0xffff))>=TOPPAD){interact(now,now-pressAt);}
 }return 0;
 case 0x001f:if(grabbed){resetClicks();softUp(p_GetTickCount64(),0);grabbed=0;p_ReleaseCapture();lastframe=-1;}break;
 case 0x0215:if(grabbed){resetClicks();softUp(p_GetTickCount64(),0);lastframe=-1;}grabbed=0;return 0;
 case 0x007b:if(clickThrough)return 0;if(lunchAnimating)stopLunch();menu(h);return 0;
 case 0x0010:p_DestroyWindow(h);return 0;
 case 2:trayRemove();p_KillTimer(h,1);if(departAnim){H a=departAnim;departAnim=0;p_KillTimer(a,2);p_DestroyWindow(a);depRelease();}persist();p_PostQuitMessage(0);return 0;
 }
 return p_DefWindowProcW(h,m,w,l);
}
/* Retain a named mutex throughout the process lifetime. On a duplicate launch,
   recover a responsive hidden pet; retry a lock with no window briefly in case
   the previous instance is starting up or shutting down. Never exit silently
   with an orphaned lock or an unresponsive window. */
static int singletonConflict(H lease,U error,H previous){return !lease||error==183||previous!=0;}
enum {INSTANCE_READY=0,INSTANCE_RESTORED=1,INSTANCE_LOCKED=2,INSTANCE_FAILED=3};
static int openSingleton(void){
 for(int attempt=0;attempt<20;attempt++){
  p_SetLastError(0);
  H lease=p_CreateMutexW(0,0,S("Local\\BloubPet.Singleton"));U error=p_GetLastError();
  H previous=p_FindWindowW(S("BloubDeskWindow"),0);
  if(!singletonConflict(lease,error,previous)){singleInstance=lease;return INSTANCE_READY;}
  if(lease)p_CloseHandle(lease);
  if(previous){
   UL result=0;
   if(!p_SendMessageTimeoutW(previous,0,0,0,2,1200,&result))return INSTANCE_LOCKED;
   p_PostMessageW(previous,RESTORE_PET,0,0);
   p_ShowWindowAsync(previous,4);p_SetForegroundWindow(previous);
   return INSTANCE_RESTORED;
  }
  if(!lease)return INSTANCE_FAILED;
  if(attempt<19)p_Sleep(100);
 }
 return INSTANCE_LOCKED;
}
static void startupProblem(const W *msg,U code){p_MessageBoxW(0,msg,S("BloubPet"),0x30);p_ExitProcess(code);}
static void acquireSingleInstance(void){
 int result=openSingleton();
 if(result==INSTANCE_READY)return;
 if(result==INSTANCE_LOCKED)startupProblem(S("BloubPet is still running or not responding. End the old BloubPet process in Task Manager > Details, then try again.\n桌宠仍在运行或没有响应，请在任务管理器的详细信息中结束旧 BloubPet 进程后重试。"),3);
 if(result==INSTANCE_FAILED)startupProblem(S("BloubPet could not establish its single-instance lock.\n无法建立单实例锁。"),4);
 p_ExitProcess(0);
}
void entry(void){
 acquireSingleInstance();
 inst=p_GetModuleHandleW(0);U n=p_GetEnvironmentVariableW(S("APPDATA"),ini,480);if(n&&n<480){append(ini,S("\\BloubDesk"));p_CreateDirectoryW(ini,0);append(ini,S("\\settings.ini"));top=p_GetPrivateProfileIntW(S("desk"),S("top"),1,ini)!=0;shape=clamp((int)p_GetPrivateProfileIntW(S("desk"),S("shape"),0,ini),0,7);shapeFrom=shape;color=clamp((int)p_GetPrivateProfileIntW(S("desk"),S("color"),0,ini),0,11);colorPrev=color;zh=p_GetPrivateProfileIntW(S("desk"),S("zh"),0,ini)!=0;clockOn=p_GetPrivateProfileIntW(S("desk"),S("clockOn"),0,ini)!=0;endmin=clamp((int)p_GetPrivateProfileIntW(S("desk"),S("endmin"),1080,ini),0,1439);if(endmin==0)endmin=1080;startmin=(int)p_GetPrivateProfileIntW(S("desk"),S("startmin"),endmin>540?540:0,ini);if(!validWork(startmin,endmin))startmin=endmin>540?540:0;workDays=clamp((int)p_GetPrivateProfileIntW(S("desk"),S("workDays"),62,ini),0,127);quietMode=p_GetPrivateProfileIntW(S("desk"),S("quietMode"),1,ini)!=0;stretchMinutes=validStretchMinutes((int)p_GetPrivateProfileIntW(S("desk"),S("stretchMinutes"),60,ini));stretchOn=p_GetPrivateProfileIntW(S("desk"),S("stretchOn"),0,ini)!=0;lunchOn=p_GetPrivateProfileIntW(S("desk"),S("lunchOn"),0,ini)!=0;lunchStart=(int)p_GetPrivateProfileIntW(S("desk"),S("lunchStart"),690,ini);lunchEnd=(int)p_GetPrivateProfileIntW(S("desk"),S("lunchEnd"),720,ini);if(!validLunch(lunchStart,lunchEnd)){lunchStart=690;lunchEnd=720;}plush=p_GetPrivateProfileIntW(S("desk"),S("plush"),0,ini)!=0;petSize=(int)p_GetPrivateProfileIntW(S("desk"),S("petSize"),100,ini);if(petSize!=75&&petSize!=100&&petSize!=125&&petSize!=150)petSize=100;}else ini[0]=0;
 loadMoodPreference();loadEyePreference();tracking=loadTracking();attention=tracking?1024:0;
 H dc=p_GetDC(0);mem=p_CreateCompatibleDC(dc);p_ReleaseDC(0,dc);petDpi=windowDpi(0);if(!mem||!createMainSurface(effectiveScale(petDpi,petSize)))startupProblem(S("Could not initialize the desktop renderer.\n无法初始化桌宠渲染。"),1);
 WC wc={0};wc.size=sizeof(wc);wc.proc=wnd;wc.inst=inst;wc.cursor=p_LoadCursorW(0,(const W*)32512);wc.name=S("BloubDeskWindow");wc.icon=p_LoadIconW(inst,(const W*)101);wc.small=wc.icon;trayIcon=wc.icon;taskbarCreated=p_RegisterWindowMessageW(S("TaskbarCreated"));p_RegisterClassExW(&wc);
 int sw=p_GetSystemMetrics(0),sh=p_GetSystemMetrics(1),vx=p_GetSystemMetrics(76),vy=p_GetSystemMetrics(77),vw=p_GetSystemMetrics(78),vh=p_GetSystemMetrics(79);int x=sw-mainW-petPixels(48),y=sh-mainH-petPixels(66);
 if(ini[0]){U xx=p_GetPrivateProfileIntW(S("desk"),S("x"),-1,ini),yy=p_GetPrivateProfileIntW(S("desk"),S("y"),-1,ini);if(xx<(U)vw&&yy<(U)vh&&xx+(U)mainW<=(U)vw&&yy+(U)petPixels(WID)<=(U)vh){x=vx+(int)xx;y=vy+(int)yy-petPixels(TOPPAD);}}
 win=p_CreateWindowExW(0x80080|(top?8:0),wc.name,tr(S("BloubPet"),S("桌宠Bloub")),0x80000000,x,y,mainW,mainH,0,0,inst,0);if(!win)startupProblem(S("Could not create the pet window.\n无法创建桌宠窗口。"),2);int actualDpi=windowDpi(win);if(actualDpi!=petDpi)mainScaleAt(win,actualDpi,petSize,0);
 /* The saved virtual-desktop rectangle can contain gaps between screens. */
 {RECT r,m=monitorRect(1);if(p_GetWindowRect(win,&r))p_SetWindowPos(win,0,clamp(r.left,m.left,m.right-mainW),clamp(r.top,m.top,m.bottom-mainH),0,0,0x15);}
 U sysGap=p_GetDoubleClickTime();if(sysGap>=100&&sysGap<=1000)clickGap=sysGap;
 started=p_GetTickCount64();lastMotion=renderMotionAt=started;moodAt=started>=450?started-450:0;nextMood=started+6000;rng^=(U)started;pollClock(started);showidle(0,0,1000);if(lastframe!=-2)startupProblem(S("Could not draw the pet window.\n无法绘制桌宠窗口。"),5);
 if(!p_SetTimer(win,1,16,0))startupProblem(S("Could not start the animation timer.\n无法启动动画计时器。"),6);p_ShowWindow(win,4);trayLastTry=p_GetTickCount64();trayAdd();
 MSG msg;while(p_GetMessageW(&msg,0,0,0)>0){if(timeDialog&&p_IsDialogMessageW(timeDialog,&msg))continue;p_TranslateMessage(&msg);p_DispatchMessageW(&msg);}
 trayRemove();p_SelectObject(mem,oldbmp);p_DeleteObject(bmp);p_DeleteDC(mem);if(singleInstance)p_CloseHandle(singleInstance);p_ExitProcess(0);
}
#ifdef TEST
int main(void){
U assetSize=0;unsigned char sha[32];const char assetJson[]="{\"assets\": [{\"name\": \"other.exe\", \"digest\": \"sha256:ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff\", \"size\": 123}, {\"size\": 400, \"digest\": \"sha256:0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef\", \"name\": \"BloubPet.exe\"}]}";
if(!assetMetadata(assetJson,sizeof(assetJson)-1,&assetSize,sha)||assetSize!=400||sha[0]!=1||sha[31]!=239||assetMetadata("{}",2,&assetSize,sha))return 32;
if(singletonConflict((H)1,0,0)||!singletonConflict((H)1,183,0)||!singletonConflict((H)1,0,(H)1)||!singletonConflict(0,5,0))return 31;
const char sampleJson[]="[{\"tag_name\":\"v0.1.4\",\"body\":\"fake tag_name: v9.9.9\",\"assets\":[{\"tag_name\":\"v6.0.0\"}]},{\"tag_name\":\"v0.1.2\"}]";
if(versionTag("v0.1.1",6)!=1001||versionTag("bad",3)!=-1||versionTag("v1.2.3",6)!=1002003||versionTag("v1.2.3-beta",11)!=-1||releaseVersion(sampleJson,sizeof(sampleJson)-1)!=1004||releaseVersion("[]",2)!=-1)return 30;
float a[9],b[9],m[9];attention=1024;matrixsingle(0,0,0,0,0,a);matrixsingle(0,0,128,0,0,b);matrixsingle(0,0,64,0,0,m);for(int i=0;i<9;i++)if(fabsf2(m[i]-(a[i]+b[i])*.5f)>0.001f)return 2;if((recolor(0xff111a27,0x3b93f0)&0xffffff)!=0x3b93f0||tintBody(0x80000000,0x3b93f0)!=0x801e4a78||tintBody(0,0xffffff)!=0)return 3;if(eyeforrgb(0xf1efe9)!=0xffffff||eyeforrgb(0x111a27)!=0xffffff||eyeShadowFor(0xf1efe9)<80||eyeShadowFor(0x111a27))return 4;autoMoods=1;mood=0;moodAt=0;moodHold=0;eventAt=0;lastMotion=1000;lastCursor.x=-99999;RECT r={0,0,144,144};POINT far={300,72},rush={72,72};moodTick(10000,far,r);moodTick(10016,rush,r);if(mood!=8)return 6;
if(!fastApproach(250LL*250,120LL*120,2300)||fastApproach(250LL*250,120LL*120,300)||fastApproach(120LL*120,160LL*160,2300))return 33;
tapAt=0;taps=0;clickAt=0;
if(clickKind(20000,50)!=1||clickKind(20200,50)!=2||clickKind(20400,50)!=5||clickKind(20600,50)!=4||clickKind(22000,600)!=3)return 7;
float sx,sy,ox,oy;gesturePose(1,85,&sx,&sy,&ox,&oy);if(sx<1.05f||sy>.95f)return 8;gesturePose(4,85,&sx,&sy,&ox,&oy);if(ox<1.f)return 9;
resetClicks();interact(30000,50);if(mood!=3||gesture!=1)return 21;interact(30200,50);
if(react!=-1||pendingMulti!=30530)return 22;flushMulti(30529);if(react!=-1)return 23;
interact(30400,50);if(react!=-1||gesture!=0||pendingMulti!=30730)return 12;
flushMulti(30729);if(react!=-1)return 24;
flushMulti(30730);if(react!=ORBIT_REACTION||reactStart!=30730||pendingMulti||reactions[react].start!=1575)return 52;
resetClicks();interact(32000,50);interact(32100,50);interact(32200,50);flushMulti(32400);
if(react!=-1)return 53;interact(32450,50);if(react!=-1||mood!=6||gesture!=4||pendingMulti)return 54;
flushMulti(33000);if(react!=-1||mood!=6)return 55;
resetClicks();interact(40000,50);interact(40200,50);flushMulti(40530);
if(react!=-1||pendingMulti||mood!=10||moodHold!=42930)return 25;
if(gazeTarget(1,4000,4000)!=1024||gazeTarget(0,0,0)!=1024||gazeTarget(0,175,0)!=1024||gazeTarget(0,215,0)!=0||gazeTarget(0,900,900)!=0||gazeTarget(0,195,0)<=0||gazeTarget(0,195,0)>=1024)return 13;
int ax,ay;ambientGaze(0,&ax,&ay);if(ax||ay)return 15;
ambientGaze(5000,&ax,&ay);if(ax>=-200)return 16;
ambientGaze(12200,&ax,&ay);if(ax<=200)return 17;
ambientGaze(19400,&ax,&ay);if(ay>=-150)return 18;
ambientGaze(24000,&ax,&ay);if(ax||ay)return 19;
if(displayGaze(-288,768,0)!=-288||displayGaze(-288,768,1024)!=768||displayGaze(-288,768,512)!=240)return 20;
bodyReady=0;body[72*WID+72]=0xff111a27;if(!contactPixel(72,72)||contactPixel(0,0)||contactPixel(-1,72))return 11;
tracking=0;mood=0;moodAt=0;moodHold=0;eventAt=0;lastMotion=30000;lastCursor=far;sampleAt=30000;contactState=0;
moodTick(31000,rush,r);if(mood!=11||!contactState)return 14;
mood=0;moodAt=0;moodHold=0;eventAt=0;lastMotion=31000;lastCursor=far;sampleAt=32000;contactState=0;
POINT approach={200,72};moodTick(32016,approach,r);if(mood!=8||contactState)return 34;
if(remain(17,59,59,1080)!=1||remain(18,0,0,1080)!=0||remain(20,0,0,1080)!=79200||remain(23,59,59,0)!=1||remain(0,0,1,0)!=86399||selectedTime(18,30)!=1110||selectedTime(24,0)!=-1||selectedTime(18,60)!=-1||selectedTime(-1,0)!=-1)return 10;
int d=clockDay(2026,12,31);if(clockDay(2027,1,1)!=d+1||clockDay(2028,3,1)!=clockDay(2028,2,29)+1)return 44;
resetDepartureClock();if(departCross(d,18*3600+1,64800)||departCross(d,18*3600+2,64800)||departCross(d+1,64790,64800)||!departCross(d+1,64801,64800)||departCross(d+1,64802,64800))return 35;
resetDepartureClock();if(departCross(d,64798,64800)||!departCross(d,64800,64800)||departCross(d,64798,64800)||departCross(d,64801,64800))return 36;
resetDepartureClock();if(departCross(d,64799,64800)||departCross(d+1,1,64800)||departCross(d+1,64801,64800))return 45;
resetDepartureClock();if(departCross(d,64799,64800)||departCross(d+2,64802,64800))return 46;
if(departHit(30,80)!=0||departHit(230,80)!=1||departHit(30,180)!=2||departHit(230,180)!=3||departHit(160,278)!=4||departHit(290,30)!=4||departHit(160,160)!=-1)return 37;
DepPlacement aPlace=depPlaceDialog((RECT){1700,850,1844,1024},(RECT){0,0,1920,1040},100);
if(aPlace.side!=0||aPlace.y+scaledFor(DPH,aPlace.scale)>850||aPlace.x+scaledFor(DPW,aPlace.scale)>1920||aPlace.tip<31||aPlace.tip>DPW-32)return 48;
DepPlacement bPlace=depPlaceDialog((RECT){-1800,9,-1656,153},(RECT){-1920,0,0,1040},100);
if(bPlace.side!=1||bPlace.y<153||bPlace.x< -1920)return 49;
DepPlacement cPlace=depPlaceDialog((RECT){540,315,756,576},(RECT){0,0,1280,680},150);
if(cPlace.side!=2&&cPlace.side!=3)return 50;
static U departTestPicture[DPW*DPH];if(!DEP_DECODE(departDialog0,departTestPicture,DPW*DPH)||!DEP_DECODE(departDialog1,departTestPicture,DPW*DPH)||!DEP_DECODE(departVehicle0,departSprite,240*160)||!DEP_DECODE(departVehicle1,departSprite,240*160)||!DEP_DECODE(departVehicle2,departSprite,240*160)||!DEP_DECODE(departVehicle3,departSprite,240*160))return 38;
for(int mode=0;mode<4;mode++)if(!loadDepartureVehicle(mode))return 47;
if(depFitScale(200,440,500,(RECT){0,0,1280,720})!=140||depFitScale(150,440,500,(RECT){0,0,1920,1080})!=150)return 41;
if(effectiveScale(144,100)!=150||scaledFor(144,150)!=216||unscaledFor(216,150)!=144||effectiveScale(192,125)!=250||petUnits(petPixels(72))!=72)return 39;
U aScale[]={0xff102030,0x00000000,0xff102030,0x00000000},bScale[16];scalePixels(aScale,2,2,bScale,4,4);if(bScale[0]!=aScale[0]||bScale[3]||bScale[1]>>24==0||bScale[1]>>24==255)return 40;
if(!vectorMask(shapeStart[0],288,288,1,1,0,0,nativeMask)||nativeMask[144*288+144]!=255||nativeMask[0]!=0)return 42;
const unsigned char lzgood[]={0x40,'t','e','s','t'};unsigned char lzout[4];
if(!lz4Block(lzgood,sizeof(lzgood),lzout,4)||lzout[3]!='t'||lz4Block(lzgood,sizeof(lzgood),lzout,3))return 43;
return !(step(0,90)==18&&step(30,30)==30&&inside(0,20.5f,9.3f,20.6f)&&!inside(0,21.f,9.3f,20.6f)&&baselineMood(100000,0,0,0)==15&&baselineMood(35000,0,0,0)==14&&baselineMood(1,1,0,0)==11&&baselineMood(100,0,0,0)==1&&baselineMood(6000,0,0,0)==0&&baselineMood(2200,1,1,2200)==4&&baselineMood(5000,1,1,5000)==13);}
#endif
