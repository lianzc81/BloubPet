#include <stdio.h>
#include "desk.c"
static U bodyPreview[288*288],timerPreview[288*60];
int main(void){
 FILE*f=fopen("routine-preview.raw","wb");if(!f)return 1;
 plush=1;shape=6;color=8;eyeColor=eyeforrgb(palette[color]);clockOn=lunchOn=1;
 int phase[]={1,2,3},kind[]={0,2,3},value[]={21599,1799,0};
 for(int i=0;i<3;i++){
  dayPhase=phase[i];clockKind=kind[i];clockValue=value[i];lunchActive=i==1;
  mood=dayMood(0,i==2?40000:1000,0);float e[2][9];
  for(int j=0;j<2;j++)matrixsingle(shape,mood,0,0,j,e[j]);
  if(!renderIdleNative(bodyPreview,288,288,shapeStart[shape],palette[color],e,1000,0,0))return 2;
  if(lunchActive)drawLunchRest(bodyPreview,288,288,1200000);
  renderNativeClock(timerPreview,288,60,200);
  fwrite(timerPreview,sizeof(U),288*60,f);fwrite(bodyPreview,sizeof(U),288*288,f);
 }
 fclose(f);puts("PASS: routine mood states rendered at 200% DPI.");return 0;
}
