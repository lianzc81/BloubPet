/* Render the fixed expressions using the same native body and eye matrices as the app. */
#include <stdio.h>
#include "desk.c"
static U preview[288*288];
int main(void){
 FILE *f=fopen("expression-preview.raw","wb");if(!f)return 1;
 plush=0;shape=0;color=0;eyeColor=eyeforrgb(palette[color]);lunchActive=0;
 for(int i=0;i<MOOD_COUNT;i++){
  float e[2][9];for(int j=0;j<2;j++)matrixsingle(shape,i,0,0,j,e[j]);
  if(!renderIdleNative(preview,288,288,shapeStart[shape],palette[color],e,1000,0,0))return 2;
  if(fwrite(preview,sizeof(U),288*288,f)!=288*288)return 3;
 }
 fclose(f);puts("PASS: 16 native expressions at 200% DPI.");return 0;
}
