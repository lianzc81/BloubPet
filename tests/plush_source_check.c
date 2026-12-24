#include <stdio.h>
#include <time.h>
#include "desk.c"
static U image[432*432],reference[432*432];
static int premult(const U*p,int n){for(int i=0;i<n;i++){U a=p[i]>>24;if((p[i]&255)>a||((p[i]>>8)&255)>a||((p[i]>>16)&255)>a)return 0;}return 1;}
/* Independent bilinear alpha calculation from the original neutral WebP
   payload, no row alignment, no contour-distance clipping. */
static U alphaFromSource(const unsigned char*data,int sx,int sy){
 if(sx<0||sy<0||sx>=(PLUSH_W-1)*256||sy>=(PLUSH_W-1)*256)return 0;
 int x=sx>>8,y=sy>>8,u=sx&255,v=sy&255;
 const unsigned char*p=data+2*(y*PLUSH_W+x);
 return (p[1]*(256-u)*(256-v)+p[3]*u*(256-v)+p[PLUSH_W*2+1]*(256-u)*v+p[PLUSH_W*2+3]*u*v+32768)>>16;
}
int main(void){
 for(int sh=0;sh<8;sh++){
  U tint=palette[8];int l,t,r,b;
  if(!furBody(image,432,432,shapeStart[sh],tint,1,1,0,0)||!furSpan(432,432,&l,&t,&r,&b)||!premult(image,432*432))return 1;
  if(!furLoad(0,sh))return 2;const short*s=plushBounds[sh];
  int wisps=0;
  for(int y=0;y<432;y++)for(int x=0;x<432;x++){
   int sx=(s[0]<<8)+(x-l)*(s[2]-s[0])*256/(r-l),sy=(s[1]<<8)+(y-t)*(s[3]-s[1])*256/(b-t);
   U expected=alphaFromSource(furData[0],sx,sy),actual=image[y*432+x]>>24;
   if(expected!=actual){printf("alpha mismatch %d %d %d\n",sh,x,y);return 3;}
   if(expected&&nativeMask[y*432+x]==0)wisps++;
  }
  if(wisps<50)return 4; // intact actual source strands beyond the vector silhouette
 }
 // All ordered morph pairs at endpoints, quarter steps and midpoint.
 clock_t begin=clock();
 for(int a=0;a<8;a++)for(int b=0;b<8;b++)if(a!=b){
  for(int k=0;k<=27;k+=(k==21?6:7)){
   if(!furBody(image,216,216,transitionStart[a][b]+k,palette[8],1,1,0,0)||!premult(image,216*216))return 5;
   int core=0;for(int i=0;i<216*216;i++)core+=(image[i]>>24)>128;
   if(core<216*216/15||core>216*216*8/10||image[0]||image[216*216-1])return 6;
  }
 }
 printf("PASS: true source alpha at 432px for all eight shapes; natural strands retained; all 56 ordered pairs across five morph samples, %.3f s.\n",(double)(clock()-begin)/CLOCKS_PER_SEC);
 return 0;
}
