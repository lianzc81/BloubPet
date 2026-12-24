/* Daily, same-day lunch break. Its schedule is independent of clock-out. */
static int lunchOn=0,lunchStart=690,lunchEnd=720;
static int lunchDay=-1,lunchSecond=-1,lunchFiredDay=-1,lunchPending=0;
static int clockKind=0; /* 0 work, 1 until lunch, 2 remaining lunch break, 3 off duty */
enum {MEAL_NONE=0,MEAL_INTRO=1,MEAL_BITE=2,MEAL_OUTRO=3,MEAL_PREVIEW=4,MEAL_REST=5};
static int lunchAnimating=0,lunchMode=MEAL_NONE,lunchActive=0,lunchEnding=0;
static UL lunchAt=0,lunchNextBite=0;
static int mealRestBucket=-1;
static int mealAction(UL now,int busy){
 if(busy||lunchAnimating)return MEAL_NONE;
 if(lunchEnding)return MEAL_OUTRO;
 if(lunchActive&&lunchPending)return MEAL_INTRO;
 if(lunchActive&&lunchNextBite&&now>=lunchNextBite)return MEAL_BITE;
 return MEAL_NONE;
}
static int validLunch(int start,int end){return start>=0&&end<1440&&start<end;}
static int lunchInside(int sec){return sec>=lunchStart*60&&sec<lunchEnd*60;}
/* Presence follows real wall-clock time, not a short animation timer. */
static void updateLunchPresence(UL now,int sec){
 int active=lunchOn&&lunchInside(sec);
 if(active==lunchActive)return;
 int was=lunchActive;lunchActive=active;lastframe=-1;mealRestBucket=-1;
 if(active){lunchEnding=0;lunchNextBite=now+1500;}
 else{lunchPending=0;lunchNextBite=0;lunchEnding=was&&lunchOn&&sec>=lunchEnd*60;}
}
/* Do not replay stale animations after sleep, restart, or a clock rollback. */
static int lunchCross(int day,int sec){
 int entered=lunchInside(sec)&&day>lunchFiredDay&&
  ((lunchDay==day&&lunchSecond>=0&&lunchSecond<lunchStart*60)||
   (day==lunchDay+1&&lunchSecond>=0));
 lunchDay=day;lunchSecond=sec;if(entered)lunchFiredDay=day;
 return entered;
}
static void resetLunchClock(void){lunchDay=-1;lunchSecond=-1;lunchFiredDay=-1;lunchPending=0;}
/* Active lunch is independent of working hours, including overlaps.
   Work departure is triggered independently in pollClock. */
static int chooseClock(int sec,int workRemaining,int *kind){
 *kind=0;
 if(!clockOn&&!lunchOn)return -1;
 if(lunchOn&&lunchInside(sec)){*kind=2;return lunchEnd*60-sec;}
 if(clockOn&&workRemaining==0)return 0;
 if(!workInside(sec)){*kind=3;return 0;}
 if(lunchOn&&sec<lunchStart*60&&lunchStart<endmin){
  int n=lunchStart*60-sec;
  if(!clockOn||n<=workRemaining){*kind=1;return n;}
 }
 if(clockOn&&workRemaining>0)return workRemaining;
 *kind=3;return 0;
}
static int clockVisible(void){return stretchBadgeActive||((clockOn||lunchOn)&&clockValue>=0);}
