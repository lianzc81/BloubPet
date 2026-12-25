/* Short, bounded soft-body response in 144px logical coordinates.
   The actual Win32 window stays attached to the mouse during dragging.
   Only the native body/eyes lag and rebound; no wandering or fling. */
typedef struct {float p,v;} SoftSpring;
typedef struct {
 SoftSpring press,x,y;
 UL lastTick,lastMotion;
 int lastX,lastY,held,dragging,bodyPress;
 float vx,vy;
} SoftMotion;
static SoftMotion soft;
static float softAbs(float a){return a<0?-a:a;}
static float softClamp(float a,float lo,float hi){return a<lo?lo:a>hi?hi:a;}
static int softSpringBusy(const SoftSpring *s,float eps){return softAbs(s->p)>eps||softAbs(s->v)>eps*8.f;}
static int softBusy(void){
 return (soft.held&&(soft.bodyPress||soft.dragging))||
  softSpringBusy(&soft.press,.001f)||softSpringBusy(&soft.x,.035f)||softSpringBusy(&soft.y,.035f);
}
static void softReset(void){soft=(SoftMotion){0};}
static void softStep(SoftSpring *s,float target,float dt,float max,float eps){
 /* Underdamped spring, fixed small integration steps, monotonic damping.
    Bounded even when the UI stalls or a cursor jumps across monitors. */
 s->v+=(320.f*(target-s->p)-25.f*s->v)*dt;
 s->p=softClamp(s->p+s->v*dt,-max,max);
 if((s->p>=max&&s->v>0)||(s->p<=-max&&s->v<0))s->v=0;
 if(target==0&&!softSpringBusy(s,eps))*s=(SoftSpring){0};
}
static void softAdvance(UL now){
 if(!soft.lastTick){soft.lastTick=now;return;}
 if(now<=soft.lastTick)return;
 UL elapsed=now-soft.lastTick;soft.lastTick=now;
 /* Do not replay stale input after suspension, menu or hidden window. */
 if(elapsed>400&&!soft.held){softReset();soft.lastTick=now;return;}
 if(elapsed>80)elapsed=80;
 float press=soft.held&&!soft.dragging&&soft.bodyPress?.075f:0.f;
 float x=0,y=0;
 if(soft.held&&soft.dragging&&now-soft.lastMotion<90){
  float f=1.f-(float)(now-soft.lastMotion)/90.f;
  x=softClamp(-soft.vx*.006f*f,-6.f,6.f);
  y=softClamp(-soft.vy*.006f*f,-6.f,6.f);
 }
 while(elapsed){
  UL ms=elapsed>8?8:elapsed;float dt=(float)ms*.001f;
  softStep(&soft.press,press,dt,.095f,.001f);
  softStep(&soft.x,x,dt,7.f,.035f);
  softStep(&soft.y,y,dt,7.f,.035f);
  elapsed-=ms;
 }
}
static void softDown(UL now,int x,int y,int bodyPress){
 softAdvance(now);soft.held=1;soft.dragging=0;soft.bodyPress=bodyPress;
 soft.lastX=x;soft.lastY=y;soft.lastMotion=now;soft.vx=soft.vy=0;
}
static void softRebase(UL now,int x,int y){
 soft.lastX=x;soft.lastY=y;soft.lastMotion=now;soft.vx=soft.vy=0;
}
static void softDrag(UL now,int x,int y,int scale){
 softAdvance(now);if(!soft.held)return;soft.dragging=1;
 UL dt=now-soft.lastMotion;if(!dt)return;
 if(dt>100)dt=100;
 float k=100000.f/((float)dt*(float)(scale>0?scale:100));
 float vx=softClamp((x-soft.lastX)*k,-1600.f,1600.f);
 float vy=softClamp((y-soft.lastY)*k,-1600.f,1600.f);
 soft.vx=.38f*soft.vx+.62f*vx;soft.vy=.38f*soft.vy+.62f*vy;
 soft.lastX=x;soft.lastY=y;soft.lastMotion=now;
}
static void softUp(UL now,int click){
 softAdvance(now);
 /* A click shorter than a display frame is still visibly tactile. */
 if(click&&soft.bodyPress&&!soft.dragging&&soft.press.p<.018f)soft.press.v+=1.3f;
 soft.held=soft.dragging=soft.bodyPress=0;soft.vx=soft.vy=0;
}
static void softCompose(float *sx,float *sy,float *ox,float *oy){
 float p=soft.press.p,x=soft.x.p,y=soft.y.p;
 float skew=(softAbs(x)-softAbs(y))*.009f;
 /* Area-preserving feel: moving horizontally lengthens x, compresses y.
    The eyes follow the same affine transform as the original silhouette. */
 *sx=softClamp(*sx*(1.f+p+skew),.82f,1.17f);
 *sy=softClamp(*sy*(1.f-p-skew),.83f,1.18f);
 *ox=softClamp(*ox+x,-8.f,8.f);
 *oy=softClamp(*oy+y+p*26.f,-8.f,8.f);
}
