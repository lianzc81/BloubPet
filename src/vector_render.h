/* Antialiased native-resolution silhouette renderer using upstream Catmull-Rom contours.
   4 subscanlines per output pixel integrate horizontal fractional coverage. */
#include "vector_assets.h"
#define VECTOR_MAX (WID*3)
#define VERTS 384
static unsigned char nativeMask[VECTOR_MAX*VECTOR_MAX],logicalMask[WID*WID];
static float vx[VERTS],vy[VERTS],intersect[VERTS];
static unsigned int coverage[VECTOR_MAX];
static U orbitHD[HD_ORBIT_W*HD_ORBIT_W];
static int lastOrbit=-1;
extern const unsigned char hdOrbit[] __attribute__((visibility("hidden")));
static float vcubic(float p,float q,float r,float s,float t){
 float a=1.f-t;return a*a*a*p+3*a*a*t*q+3*a*t*t*r+t*t*t*s;
}
static int vectorMask(int index,int w,int h,float sx,float sy,float ox,float oy,unsigned char *out){
 int n=index-VECTOR_START;if(n<0||n>=(int)(sizeof(vectorPaths)/sizeof(vectorPaths[0]))||w<1||h<1||w>VECTOR_MAX||h>VECTOR_MAX)return 0;
 const short *xy=vectorPaths[n];
 /* Reconstruct the original 64 Catmull-Rom cubic spans; six subdivisions each
    are well below a physical pixel even at 300% display scale. */
 for(int i=0;i<64;i++){
  int a=(i+63)%64,b=i,c=(i+1)%64,d=(i+2)%64;
  float x0=xy[2*a]*.01f,x1=xy[2*b]*.01f,x2=xy[2*c]*.01f,x3=xy[2*d]*.01f;
  float y0=xy[2*a+1]*.01f,y1=xy[2*b+1]*.01f,y2=xy[2*c+1]*.01f,y3=xy[2*d+1]*.01f;
  float c1x=x1+(x2-x0)/6.f,c2x=x2-(x3-x1)/6.f,c1y=y1+(y2-y0)/6.f,c2y=y2-(y3-y1)/6.f;
  for(int j=0;j<6;j++){
   float t=j/6.f;
   vx[i*6+j]=(vcubic(x1,c1x,c2x,x2,t)*sx+158.f+ox*316.f/WID)*w/316.f;
   vy[i*6+j]=(vcubic(y1,c1y,c2y,y2,t)*sy+158.f+oy*316.f/WID)*h/316.f;
  }
 }
 for(int y=0;y<h;y++){
  for(int x=0;x<w;x++)coverage[x]=0;
  for(int sub=0;sub<4;sub++){
   float yy=y+(sub+.5f)/4.f;int count=0;
   for(int i=0;i<VERTS;i++){
    int j=i==VERTS-1?0:i+1;float a=vy[i],b=vy[j];
    if((a<=yy&&b>yy)||(b<=yy&&a>yy)){
     float xx=vx[i]+(yy-a)*(vx[j]-vx[i])/(b-a);
     int k=count++;while(k>0&&intersect[k-1]>xx){intersect[k]=intersect[k-1];k--;}intersect[k]=xx;
    }
   }
   for(int i=0;i+1<count;i+=2){
    int left=clamp((int)(intersect[i]*256.f+.5f),0,w*256);
    int right=clamp((int)(intersect[i+1]*256.f+.5f),0,w*256);
    if(right<=left)continue;
    for(int x=left>>8;x<=(right-1)>>8;x++){
     int l=left>x*256?left:x*256,r=right<(x+1)*256?right:(x+1)*256;
     coverage[x]+=(U)(r-l);
    }
   }
  }
  for(int x=0;x<w;x++)out[y*w+x]=(unsigned char)((coverage[x]*255+512)/1024);
 }
 return 1;
}
static int maskIndex=-1,maskW=0,maskH=0;static float maskSX,maskSY,maskOX,maskOY;
static int nativeMaskReady(int bi,int w,int h,float sx,float sy,float ox,float oy){
 if(bi==maskIndex&&w==maskW&&h==maskH&&sx==maskSX&&sy==maskSY&&ox==maskOX&&oy==maskOY)return 1;
 if(!vectorMask(bi,w,h,sx,sy,ox,oy,nativeMask))return 0;
 maskIndex=bi;maskW=w;maskH=h;maskSX=sx;maskSY=sy;maskOX=ox;maskOY=oy;return 1;
}
/* Bounds-checked LZ4 block decoding. Every frame is independently compressed. */
static int lz4Block(const unsigned char*src,U sz,unsigned char*dst,U size){
 U ip=0,op=0;
 while(ip<sz){
  U token=src[ip++],lit=token>>4,len=token&15;
  if(lit==15){U b;do{if(ip>=sz)return 0;b=src[ip++];if(lit>size||b>size-lit)return 0;lit+=b;}while(b==255);}
  if(lit>sz-ip||lit>size-op)return 0;
  for(U j=0;j<lit;j++)dst[op++]=src[ip++];
  if(ip==sz)return op==size;
  if(sz-ip<2)return 0;U off=src[ip]|((U)src[ip+1]<<8);ip+=2;if(!off||off>op)return 0;
  if(len==15){U b;do{if(ip>=sz)return 0;b=src[ip++];if(len>size||b>size-len)return 0;len+=b;}while(b==255);}
  len+=4;if(len>size-op)return 0;
  for(U j=0;j<len;j++){dst[op]=dst[op-off];op++;}
 }
 return op==size;
}
static int decodeOrbitHD(int index){
 int n=index-HD_ORBIT_START;if(n<0||n>=HD_ORBIT_COUNT)return 0;
 if(lastOrbit==index)return 1;
 U a=hdOrbitOffsets[n],b=hdOrbitOffsets[n+1];if(b<a)return 0;
 if(!lz4Block(hdOrbit+a,b-a,(unsigned char*)orbitHD,sizeof(orbitHD)))return 0;
 lastOrbit=index;return 1;
}
/* Sample the 3x source with area weighting, not an interpolated 144px raster. */
static U orbitArea(int x,int y,int w,int h){
 int l=x*HD_ORBIT_W*256/w,r=(x+1)*HD_ORBIT_W*256/w,t=y*HD_ORBIT_W*256/h,b=(y+1)*HD_ORBIT_W*256/h;
 U total=0,bb=0,gg=0,rr=0,aa=0;
 for(int yy=t>>8;yy<=(b-1)>>8;yy++){
  int top=t>yy*256?t:yy*256,bot=b<(yy+1)*256?b:(yy+1)*256;
  for(int xx=l>>8;xx<=(r-1)>>8;xx++){
   int left=l>xx*256?l:xx*256,right=r<(xx+1)*256?r:(xx+1)*256;
   U k=(right-left)*(bot-top),p=orbitHD[yy*HD_ORBIT_W+xx];total+=k;bb+=(p&255)*k;gg+=((p>>8)&255)*k;rr+=((p>>16)&255)*k;aa+=(p>>24)*k;
  }
 }
 if(!total)return 0;
 return ((aa+total/2)/total<<24)|((rr+total/2)/total<<16)|((gg+total/2)/total<<8)|((bb+total/2)/total);
}
static void orbitAt(U *out,int w,int h,U tint){
 if(w==HD_ORBIT_W&&h==HD_ORBIT_W){for(int i=0;i<w*h;i++)out[i]=tint==palette[0]&&!blackEyes?orbitHD[i]:recolor(orbitHD[i],tint);return;}
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){U p=orbitArea(x,y,w,h);out[y*w+x]=tint==palette[0]&&!blackEyes?p:recolor(p,tint);}
}
