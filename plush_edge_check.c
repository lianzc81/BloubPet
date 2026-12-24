#include <stdio.h>
#include "desk.c"
static U small[WID*WID],large[VECTOR_MAX*VECTOR_MAX],pic[VECTOR_MAX*VECTOR_MAX];
static int isPremult(const U *p,int n){for(int i=0;i<n;i++){U a=p[i]>>24;if((p[i]&255)>a||((p[i]>>8)&255)>a||((p[i]>>16)&255)>a)return 0;}return 1;}
int main(int argc,char**argv){
 FILE*f=fopen(argc>1?argv[1]:"/tmp/plush-edge.raw","wb");if(!f)return 1;
 plush=1;float e[2][9];int colors[]={0,8,2,9,4,5,0,11};
 for(int sh=0;sh<8;sh++){
  U tint=palette[colors[sh]];eyeColor=eyeforrgb(tint);
  for(int j=0;j<2;j++)matrixsingle(sh,0,-240,-250,j,e[j]);
  for(int size=108;size<=144;size+=36){
   if(!renderIdleNative(pic,size,size,shapeStart[sh],tint,e,1000,0,0)||!isPremult(pic,size*size))return 2;
   fwrite(pic,sizeof(U),size*size,f);
  }
 }
 fclose(f);
#ifndef BEFORE_EDGE
 /* Small cached texture must equal alpha-weighted area average of 3x output.
    The face remains native and is drawn after the texture is reduced. */
 for(int sh=0;sh<8;sh++){
  U tint=palette[colors[sh]];
  if(!furBody(small,144,144,shapeStart[sh],tint,1,1,0,0)||!furBody(large,432,432,shapeStart[sh],tint,1,1,0,0))return 3;
  for(int y=0;y<144;y++)for(int x=0;x<144;x++){
   U sum[4]={0};for(int j=0;j<3;j++)for(int i=0;i<3;i++){U p=large[(y*3+j)*432+x*3+i];for(int k=0;k<4;k++)sum[k]+=(p>>(k*8))&255;}
   U expected=0;for(int k=0;k<4;k++)expected|=((sum[k]+4)/9)<<(k*8);
   if(small[y*144+x]!=expected)return 4;
  }
 }
 puts("PASS: 8 shapes at 108px/144px; exact premultiplied 3x area filtering; native eye rendering.");
#endif
 return 0;
}
