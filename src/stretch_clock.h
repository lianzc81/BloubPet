/* Break reminder: a local timer for continuous computer use, not a sitting detector.
   No input contents are captured; only elapsed inactivity is read from Windows. */
static const int stretchChoices[]={30,45,60,90};
static int stretchOn=0,stretchMinutes=60,stretchPending=0;
static UL stretchLast=0,stretchElapsed=0,stretchPoll=0;
enum {STRETCH_WAIT,STRETCH_COUNTING,STRETCH_OUTSIDE,STRETCH_MEAL,STRETCH_REST,STRETCH_UNAVAILABLE};
static int stretchStatus=STRETCH_WAIT;
static int stretchRemainingSeconds(void){
 UL target=(UL)stretchMinutes*60000;
 return stretchElapsed>=target?0:(int)((target-stretchElapsed+999)/1000);
}
#define STRETCH_GESTURE 6
#define STRETCH_BOUNCE_MS 960
#define STRETCH_DURATION (STRETCH_BOUNCE_MS+3000)
#define STRETCH_BADGE_MS 10000
static UL stretchBadgeAt=0;static int stretchBadgeActive=0,stretchBadgePhase=0;
static void dismissStretchBadge(void){if(stretchBadgeActive){stretchBadgeActive=0;lastframe=-1;}}
static void showStretchBadge(UL now){stretchBadgeAt=now;stretchBadgeActive=1;stretchBadgePhase=0;lastframe=-1;}
static void updateStretchBadge(UL now){
 if(!stretchBadgeActive)return;
 if(now-stretchBadgeAt>=STRETCH_BADGE_MS){dismissStretchBadge();return;}
 int phase=(int)((now-stretchBadgeAt)/200%8);if(phase!=stretchBadgePhase){stretchBadgePhase=phase;lastframe=-1;}
}
#define STRETCH_BREAK_MS 300000
static int validStretchMinutes(int n){
 for(int i=0;i<4;i++)if(n==stretchChoices[i])return n;return 60;
}
static void resetStretch(void){stretchLast=stretchElapsed=stretchPoll=0;stretchPending=0;stretchStatus=STRETCH_WAIT;}
/* No catch-up across sleep, a calendar break or a long absence. */
static void advanceStretch(UL now,U idle,int eligible){
 if(!stretchOn||!eligible||idle>=STRETCH_BREAK_MS){resetStretch();return;}
 UL span=stretchLast&&now>=stretchLast?now-stretchLast:0;
 stretchLast=now;
 if(span>10000){stretchElapsed=0;stretchPending=0;return;}
 UL target=(UL)stretchMinutes*60000;
 if(stretchElapsed<target){
  stretchElapsed+=span;
  if(stretchElapsed>=target){stretchElapsed=target;stretchPending=1;}
 }
}
static int stretchReady(U idle,int busy){return stretchOn&&stretchPending&&!busy&&idle<60000;}
static int takeStretch(U idle,int busy){
 if(!stretchReady(idle,busy))return 0;
 stretchElapsed=0;stretchPending=0;return 1;
}
