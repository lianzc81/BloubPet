/* Quiet, causal idle life. No key content or telemetry is captured; Windows idle
   age comes from GetLastInputInfo and local fallback is cursor activity only.
   Motion is quantized at small levels to preserve native texture/cache efficiency. */
enum {LIFE_AWAKE,LIFE_DROWSY,LIFE_ASLEEP,LIFE_WAKING};
typedef struct{
 int stage,openness,fromOpen,stamp;
 UL changed,relaxAt,lastRelax;
 int sx,sy,ox,oy; /* fixed point: scales are delta / 1024, offsets / 16 */
} Life;
static Life life={.openness=1000,.fromOpen=1000};
static float lifeSmooth(float t){if(t<0)t=0;if(t>1)t=1;return t*t*(3.f-2.f*t);}
static float lifeWave(UL t,UL period){float q=(float)(t%period)/(float)period;return lifeSmooth(q<.5f?2.f*q:2.f-2.f*q);}
static int lifeRound(float v){return (int)(v+(v>=0?.5f:-.5f));}
static void lifeChange(int stage,UL now){
 if(life.stage==stage)return;
 life.fromOpen=life.openness;life.stage=stage;life.changed=now;
}
static void lifeReset(void){life=(Life){.openness=1000,.fromOpen=1000};}
static void lifeUpdate(UL now,UL idle,int automatic,int interrupted,int rest,int near){
 /* The selected fixed expression keeps its face. Any real gesture, meal,
    morph or orbit takes precedence over autonomous sleep/stretch. */
 if(!automatic||interrupted){
  lifeChange(LIFE_AWAKE,now);life.openness=1000;life.fromOpen=1000;life.relaxAt=0;
 }else{
  UL drowsy=rest?30000:45000,sleep=rest?60000:90000;
  if(idle>=sleep){lifeChange(LIFE_ASLEEP,now);life.relaxAt=0;}
  else if(idle>=drowsy){lifeChange(LIFE_DROWSY,now);life.relaxAt=0;}
  else if(life.stage==LIFE_ASLEEP||life.stage==LIFE_DROWSY){lifeChange(LIFE_WAKING,now);}
  else if(life.stage==LIFE_WAKING&&now-life.changed>=1050)lifeChange(LIFE_AWAKE,now);
  if(life.stage==LIFE_AWAKE&&rest&&!near&&idle>=8500&&idle<20000&&!life.relaxAt&&(!life.lastRelax||now-life.lastRelax>=120000)){
   life.relaxAt=life.lastRelax=now;
  }
  if(life.relaxAt&&(now-life.relaxAt>=1500||idle<1500||near))life.relaxAt=0;
 }
 float age=(float)(now-life.changed),open=1000.f,nod=0,stretch=0;
 if(life.stage==LIFE_DROWSY){
  /* A single slow yawn-like stretch and drooping eyelids, not a random face. */
  float yawn=lifeSmooth(age/520.f)*(1.f-lifeSmooth((age-1050.f)/750.f));
  open=life.fromOpen+(660.f-life.fromOpen)*lifeSmooth(age/900.f)-470.f*yawn;
  nod=yawn;
 }else if(life.stage==LIFE_ASLEEP){
  open=life.fromOpen+(45.f-life.fromOpen)*lifeSmooth(age/1000.f);
 }else if(life.stage==LIFE_WAKING){
  open=life.fromOpen+(1000.f-life.fromOpen)*lifeSmooth(age/930.f);
  stretch=lifeSmooth(age/350.f)*(1.f-lifeSmooth((age-450.f)/540.f))*.45f;
 }
 if(life.relaxAt){
  float t=(float)(now-life.relaxAt);
  stretch=lifeSmooth(t/500.f)*(1.f-lifeSmooth((t-650.f)/800.f));
  open-=280.f*stretch;
 }
 if(open<35.f)open=35.f;if(open>1000.f)open=1000.f;
 life.openness=lifeRound(open/25.f)*25;if(life.openness<35)life.openness=35;
 /* Very small breathing, 12 levels over a 4–6 s cycle. Keep a continuous
    phase when state changes; amplitude/deformation steps are small. */
 int breath=lifeRound(12.f*lifeWave(now,4600));
 float b=(float)(breath-6)/6.f;
 float sleepWeight=life.stage==LIFE_ASLEEP?.65f:1.f;
 if(interrupted){b=nod=stretch=0;}
 life.sx=lifeRound(-3.f*b*sleepWeight+9.f*nod-27.f*stretch);
 life.sy=lifeRound(8.f*b*sleepWeight-14.f*nod+45.f*stretch);
 life.ox=0;life.oy=lifeRound(-b*3.f+nod*12.f-stretch*25.f);
 /* No collisions at plausible ranges; used solely as a renderer cache key. */
 life.stamp=(life.sx+64)*65536+(life.sy+64)*256+life.oy+64;
}
static int lifeOwnsMood(void){return life.stage!=LIFE_AWAKE;}
static int lifeMood(void){return life.stage==LIFE_DROWSY?14:life.stage==LIFE_ASLEEP?15:-1;}
static void lifeCompose(float *sx,float *sy,float *ox,float *oy){
 *sx*=1.f+life.sx/1024.f;*sy*=1.f+life.sy/1024.f;
 *ox+=life.ox/16.f;*oy+=life.oy/16.f;
}
/* Natural but repeatable blink intervals (not random emotion cycling).
   Return 1000 at rest, close/open over about 180 ms, sometimes a quicker follow-up. */
static int lifeBlink(UL elapsed,int *soon){
 static const unsigned short delays[]={3250,4930,3670,6110,4280,5150,2910,5480};
 UL sum=0;for(int i=0;i<8;i++)sum+=delays[i];UL t=elapsed%sum;
 for(int i=0;i<8;i++){
  if(t>=delays[i]){t-=delays[i];continue;}
  int start=delays[i]-210;int p=(int)t-start;
  if(soon)*soon=p>=-55;
  if(p<0||p>=190)return 1000;
  if(p<75)return 1000-lifeRound(1000.f*lifeSmooth(p/75.f));
  return lifeRound(1000.f*lifeSmooth((p-75)/115.f));
 }
 if(soon)*soon=0;return 1000;
}
