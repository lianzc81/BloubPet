#include <stdio.h>
#include "desk.c"
static U pic[432*432],clock[432*90];
int main(void){
 FILE*f=fopen("banner-render.raw","wb");if(!f)return 1;
 float e[2][9];
 plush=0;eyeColor=eyeforrgb(palette[0]);for(int j=0;j<2;j++)matrixsingle(0,0,430,-80,j,e[j]);
 if(!renderIdleNative(pic,432,432,shapeStart[0],palette[0],e,1000,0,0))return 2;
 fwrite(pic,sizeof(U),432*432,f);
 plush=1;eyeColor=eyeforrgb(palette[8]);for(int j=0;j<2;j++)matrixsingle(6,11,-150,-100,j,e[j]);
 if(!renderIdleNative(pic,432,432,shapeStart[6],palette[8],e,1000,0,0))return 3;
 fwrite(pic,sizeof(U),432*432,f);
 clockOn=1;clockValue=5;renderNativeClock(clock,432,90,300);
 fwrite(clock,sizeof(U),432*90,f);fclose(f);
 return 0;
}
