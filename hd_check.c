#include <stdio.h>
#include "desk.c"
/* Offline renderer regression: native output at multiple scales and all live Orbit frames. */
static U hi[VECTOR_MAX*VECTOR_MAX],low[WID*WID],old[VECTOR_MAX*VECTOR_MAX];
int main(void){
 FILE*f=fopen("/tmp/bloub-hd-preview.raw","wb");if(!f)return 1;
 if(!decode(shapeStart[0],body))return 2;
 float e[2][9];for(int k=0;k<2;k++)matrixsingle(0,0,0,0,k,e[k]);
 for(int i=0;i<WID*WID;i++)pixels[i]=tintBody(body[i],palette[0]);
 for(int k=0;k<2;k++)rendereye(e[k],1000);
 scalePixels(pixels,WID,WID,old,288,288);
 if(!renderIdleNative(hi,288,288,shapeStart[0],palette[0],e,1000,0,0))return 3;
 fwrite(old,sizeof(U),288*288,f);fwrite(hi,sizeof(U),288*288,f);
 scalePixels(pixels,WID,WID,old,432,432);
 if(!renderIdleNative(hi,432,432,shapeStart[0],palette[0],e,1000,0,0))return 4;
 fwrite(old,sizeof(U),432*432,f);fwrite(hi,sizeof(U),432*432,f);
 /* Different shapes, eyes and gesture transforms still render with transparent corners. */
 for(int sh=0;sh<8;sh++){
  for(int k=0;k<2;k++)matrixsingle(sh,3,420,-112,k,e[k]);
  if(!renderIdleNative(hi,216,216,shapeStart[sh],palette[sh],e,1000,1,80))return 5;
  if(hi[0]!=0||!(hi[108*216+108]>>24))return 6;
  fwrite(hi,sizeof(U),216*216,f);
  int j=(sh+1)%8;
  if(!renderIdleNative(hi,216,216,transitionStart[sh][j]+12,palette[sh],e,500,0,0))return 7;
 }
 for(int k=0;k<HD_ORBIT_COUNT;k++){
  if(!decodeOrbitHD(HD_ORBIT_START+k))return 8;
  if(k==78||k==130){orbitAt(hi,432,432,palette[0]);fwrite(hi,sizeof(U),432*432,f);}
 }
 fclose(f);
 /* Bounds handling and overlapping back-reference validation. */
 unsigned char lz[]={0x10,'A',0x01,0x00},out[5];
 if(!lz4Block(lz,4,out,5)||out[4]!='A'||lz4Block(lz,4,out,4))return 9;
 return 0;
}
