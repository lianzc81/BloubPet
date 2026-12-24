/* Short, click-through-the-normal-pet lunch animation. All food artwork is
   drawn at the current monitor pixel density in premultiplied BGRA. */
#define LUNCH_DURATION 10400 /* compressed preview */
#define LUNCH_INTRO_MS 3800
#define LUNCH_BITE_MS 2600
#define LUNCH_OUTRO_MS 1250
typedef struct{U *p;int w,h;float kx,ky;} MealCanvas;
static void mealPut(MealCanvas a,int x,int y,U rgb,int alpha){
 if(x<0||x>=a.w||y<0||y>=a.h||alpha<=0)return;
 U k=(U)clamp(alpha,0,255),src=tintBody(k<<24,rgb),dst=a.p[y*a.w+x],q=255-k;
 a.p[y*a.w+x]=((k+((dst>>24)*q+127)/255)<<24)|((((src>>16)&255)+(((dst>>16)&255)*q+127)/255)<<16)|((((src>>8)&255)+(((dst>>8)&255)*q+127)/255)<<8)|((src&255)+((dst&255)*q+127)/255);
}
static void mealEllipse(MealCanvas a,float cx,float cy,float rx,float ry,U rgb,int opacity){
 if(rx<.2f||ry<.2f||opacity<=0)return;
 int l=clamp((int)((cx-rx)*a.kx)-1,0,a.w-1),r=clamp((int)((cx+rx)*a.kx)+2,0,a.w);
 int t=clamp((int)((cy-ry)*a.ky)-1,0,a.h-1),b=clamp((int)((cy+ry)*a.ky)+2,0,a.h);
 for(int y=t;y<b;y++)for(int x=l;x<r;x++){
  int hits=0;for(int j=0;j<2;j++)for(int i=0;i<2;i++){float dx=((x+(i+.5f)*.5f)/a.kx-cx)/rx,dy=((y+(j+.5f)*.5f)/a.ky-cy)/ry;hits+=dx*dx+dy*dy<=1;}
  if(hits)mealPut(a,x,y,rgb,opacity*hits/4);
 }
}
static void mealStroke(MealCanvas a,float x1,float y1,float x2,float y2,float rad,U rgb,int opacity){
 if(rad<=0||opacity<=0)return;
 int l=clamp((int)(((x1<x2?x1:x2)-rad)*a.kx)-1,0,a.w-1),r=clamp((int)(((x1>x2?x1:x2)+rad)*a.kx)+2,0,a.w);
 int t=clamp((int)(((y1<y2?y1:y2)-rad)*a.ky)-1,0,a.h-1),b=clamp((int)(((y1>y2?y1:y2)+rad)*a.ky)+2,0,a.h);
 float vx=x2-x1,vy=y2-y1,len=vx*vx+vy*vy;
 for(int y=t;y<b;y++)for(int x=l;x<r;x++){
  int hits=0;for(int j=0;j<2;j++)for(int i=0;i<2;i++){
   float dx=(x+(i+.5f)*.5f)/a.kx-x1,dy=(y+(j+.5f)*.5f)/a.ky-y1,u=len?(dx*vx+dy*vy)/len:0;
   if(u<0)u=0;if(u>1)u=1;dx-=u*vx;dy-=u*vy;hits+=dx*dx+dy*dy<=rad*rad;
  }
  if(hits)mealPut(a,x,y,rgb,opacity*hits/4);
 }
}
static void mealCurve(MealCanvas a,float ax,float ay,float bx,float by,float cx,float cy,float rad,U rgb,int alpha){
 float px=ax,py=ay;
 for(int i=1;i<=10;i++){float t=i*.1f,v=1-t,x=v*v*ax+2*v*t*bx+t*t*cx,y=v*v*ay+2*v*t*by+t*t*cy;mealStroke(a,px,py,x,y,rad,rgb,alpha);px=x;py=y;}
}
static void mealCeramic(MealCanvas a,float cx,float cy,float s,int alpha){
 float rx=31*s,ry=23*s;
 int l=clamp((int)((cx-rx)*a.kx)-1,0,a.w-1),r=clamp((int)((cx+rx)*a.kx)+2,0,a.w);
 int t=clamp((int)(cy*a.ky)-1,0,a.h-1),b=clamp((int)((cy+ry)*a.ky)+2,0,a.h);
 for(int y=t;y<b;y++)for(int x=l;x<r;x++){
  int hits=0;for(int j=0;j<2;j++)for(int i=0;i<2;i++){float dx=((x+(i+.5f)*.5f)/a.kx-cx)/rx,dy=((y+(j+.5f)*.5f)/a.ky-cy)/ry;hits+=dy>=0&&dx*dx+dy*dy<=1;}
  float u=((y+.5f)/a.ky-cy)/ry;
  U c=blendrgb(0x7cd2cf,0x307d88,clamp((int)(u*256),0,256));
  if(hits)mealPut(a,x,y,c,alpha*hits/4);
 }
}
static void mealBowl(MealCanvas a,float cx,float cy,float s,int alpha,int ms,int sticks,float lift,float chew,float mouthX,float mouthY){
 if(s<.02f||alpha<=0)return;
 mealEllipse(a,cx,cy+25*s,25*s,3.4f*s,0x334959,alpha*30/255);
 mealEllipse(a,cx,cy+21*s,18*s,4.5f*s,0x286c76,alpha);
 mealCeramic(a,cx,cy,s,alpha);
 mealCurve(a,cx-23*s,cy+7*s,cx-16*s,cy+19*s,cx+13*s,cy+19*s,.7f*s,0xb9ece2,alpha*135/255);
 mealEllipse(a,cx,cy,32*s,9*s,0xf5fbf9,alpha);
 mealEllipse(a,cx,cy,29*s,6.8f*s,0xbf8c47,alpha);
 mealEllipse(a,cx,cy-.5f*s,26*s,5.5f*s,0xf0bc67,alpha);
 for(int row=0;row<3;row++)mealCurve(a,cx-20*s,cy+(row-1)*2*s,cx+1*s,cy+(-5+row*2)*s,cx+19*s,cy+(row-2)*2*s,.85f*s,0xffe7a4,alpha);
 mealEllipse(a,cx-14*s,cy-1*s,6*s,3.5f*s,0xfff8e9,alpha);
 mealEllipse(a,cx-13*s,cy-1*s,2.9f*s,1.9f*s,0xf2aa43,alpha);
 for(int j=0;j<4;j++)mealEllipse(a,cx+(9+j*4)*s,cy+((j*7)%5-2)*.8f*s,1.2f*s,.8f*s,0x418456,alpha);
 /* Two little steam ribbons lift from the bowl, staggered and fading. */
 for(int j=0;j<2;j++){
  float phase=((ms+540*j)%1250)/1250.f;
  int steam=(int)(alpha*.55f*4*phase*(1-phase));float y=cy-7*s-13*s*phase,x=cx+(-9+18*j)*s;
  mealCurve(a,x,y,x+4*s,y-5*s,x-s,y-10*s,.63f*s,0xe9c18e,steam);
 }
 if(!sticks)return;
 /* Chopsticks move from the broth to the pet's mouth, not the eyes. */
 float tipX=mix(cx+9*s,mouthX+2*s,lift),tipY=mix(cy-2*s,mouthY,lift);
 float endX=tipX+37*s,endY=tipY-mix(25.f,11.f,lift)*s;
 int noodleAlpha=(int)(alpha*(1.f-.76f*chew));
 for(int i=0;i<2;i++){
  float nx=tipX+(i-0.5f)*3*s;
  float tailX=mix(cx+10*s,nx+4*s,lift),tailY=mix(cy-1*s,tipY+7*s,lift);
  mealCurve(a,nx,tipY,nx+4*s,tailY+3*s,tailX,tailY,.8f*s,0xffda88,noodleAlpha);
 }
 mealStroke(a,tipX,tipY,endX,endY,1.45f*s,0x9c603b,alpha);
 mealStroke(a,tipX+3.2f*s,tipY+1.8f*s,endX+4*s,endY+4*s,1.45f*s,0xb67447,alpha);
 float sheen= (tipY-endY)*10.f/37.f;
 mealStroke(a,endX-10*s,endY+sheen,endX,endY,.52f*s,0xffd49c,alpha);
 mealStroke(a,endX-6*s,endY+4*s+sheen,endX+4*s,endY+4*s,.52f*s,0xffd49c,alpha);
}
static int mealDuration(int mode){return mode==MEAL_INTRO?LUNCH_INTRO_MS:mode==MEAL_BITE?LUNCH_BITE_MS:mode==MEAL_OUTRO?LUNCH_OUTRO_MS:LUNCH_DURATION;}
/* Live rest frames retain tracking, natural mood and gestures. Only the bowl
   is layered on the ordinary body, so a 30-minute break is not a busy loop. */
static void drawLunchRest(U *dst,int w,int h,UL now){
 MealCanvas a={dst,w,h,w/(float)WID,h/(float)WID};
 mealBowl(a,72,109,1,255,(int)(now%1250),0,0,0,72,85);
}
static int renderMealScene(U *dst,int w,int h,int sh,U tint,int mode,int ms){
 if(w<1||h<1||sh<0||sh>=8)return 0;
 int steam=ms;
 if(mode==MEAL_PREVIEW){
  if(ms<3800)mode=MEAL_INTRO;
  else if(ms<5700){mode=MEAL_REST;ms-=3800;}
  else if(ms<8300){mode=MEAL_BITE;ms-=5700;}
  else if(ms<9150){mode=MEAL_REST;ms-=8300;}
  else{mode=MEAL_OUTRO;ms-=9150;}
 }
 float vis=mode==MEAL_INTRO?smooth01(ms/600.f):mode==MEAL_OUTRO?1-smooth01(ms/1050.f):1;
 int biteTime=mode==MEAL_INTRO?ms-700:mode==MEAL_BITE?ms-180:-1;
 int sticks=biteTime>=0&&biteTime<(mode==MEAL_INTRO?2900:2200);
 int cycle=sticks?biteTime%1000:0;
 float lift=sticks?smooth01(cycle/420.f)*(1-smooth01((cycle-700)/270.f)):0;
 float chew=sticks?smooth01((cycle-415)/100.f)*(1-smooth01((cycle-685)/130.f)):0;
 float squish=vis*(.026f*lift+.028f*chew);
 float sx=1-.06f*vis+squish,sy=1-.07f*vis-squish,oy=-7*vis+1.5f*chew,ox=0;
 float e[2][9];int expression=mode==MEAL_OUTRO||(!sticks&&mode!=MEAL_INTRO)?4:3;
 for(int j=0;j<2;j++){
  float neutral[9],happy[9];matrixsingle(sh,0,0,0,j,neutral);matrixsingle(sh,expression,0,sticks?220:70,j,happy);
  for(int k=0;k<9;k++)e[j][k]=mix(neutral[k],happy[k],vis);
 }
 if(!renderPoseNative(dst,w,h,shapeStart[sh],tint,e,(int)(1000-530*chew),sx,sy,ox,oy))return 0;
 MealCanvas a={dst,w,h,w/(float)WID,h/(float)WID};
 float mx=72,my=72+((e[0][5]+e[1][5])*.5f*sy)*WID/316.f+oy+13;
 my=clamp((int)my,75,93);
 if(lift>.55f&&vis>.5f){
  float r=1.7f+chew*1.0f;int px=clamp((int)(mx*a.kx),0,w-1),py=clamp((int)(my*a.ky),0,h-1);
  if((dst[py*w+px]>>24)>230)mealEllipse(a,mx,my,3.1f,r,eyeColor,(int)(200*vis*lift));
 }
 mealBowl(a,72,109+8*(1-vis),.72f+.28f*vis,(int)(255*vis),steam,sticks,lift,chew,mx,my);
 if(mode==MEAL_OUTRO&&ms<650){
  float u=smooth01(ms/180.f)*(1-smooth01((ms-400)/250.f));int alpha=(int)(220*u);
  mealStroke(a,111,53,111,61,1.0f,0xf2bb6c,alpha);mealStroke(a,107,57,115,57,1.0f,0xf2bb6c,alpha);
 }
 return 1;
}
static int renderLunchFrame(U *dst,int w,int h,int sh,U tint,int ms){return renderMealScene(dst,w,h,sh,tint,MEAL_PREVIEW,ms);}
static int lunchFrame=-1;
static void startMeal(UL now,int mode){lunchPending=0;resetClicks();react=-1;gesture=0;morphing=0;shapeFrom=shape;shapeQueued=-1;lunchAt=now;lunchFrame=-1;lunchMode=mode;lunchAnimating=1;lastframe=-1;}
static void beginLunch(UL now){startMeal(now,MEAL_PREVIEW);}
static void stopLunch(void){
 lunchAnimating=0;lunchMode=MEAL_NONE;lunchFrame=-1;lastframe=-1;mealRestBucket=-1;
 if(lunchActive)lunchNextBite=p_GetTickCount64()+9000+randomnext()%5000;
}
static void animateLunch(UL now){
 int ms=(int)(now-lunchAt);
 if(ms>=mealDuration(lunchMode)){stopLunch();return;}
 int frame=ms/33;if(frame==lunchFrame&&lastframe!=-1)return;
 if(!mainSurface)return;U tint=currenttint(now);
 if(!renderMealScene(pixels,WID,WID,shape,tint,lunchMode,ms)){stopLunch();return;}
 int h=bodyNativeH();
 if(mainW==WID&&h==WID){for(int i=0;i<WID*WID;i++)nativeBody()[i]=pixels[i];}
 else if(!renderMealScene(nativeBody(),mainW,h,shape,tint,lunchMode,ms)){stopLunch();return;}
 if(presentNative()){lunchFrame=frame;lastframe=-3;}
}
