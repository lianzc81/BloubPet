/* Native plush rendering. MIT textures and tint calibration: see assets/plush/NOTICE.md.
   Preserve the photographed silhouette at rest; use smooth radial deformation only during shape changes. Two body caches preserve
   a cheap eye-only update; all texture pixels are premultiplied before composition. */
#include "plush_assets.h"
extern const unsigned char plushData[] __attribute__((visibility("hidden")));
static unsigned char furData[2][PLUSH_W*PLUSH_W*2];
static int furShape[2]={-1,-1};
static int furRadiiShape[2]={-1,-1};
static U furRamp[256];static U furTint=0xffffffff;
#define FUR_RAYS 256
static unsigned short furRadii[2][FUR_RAYS],targetRadii[FUR_RAYS];
static U furRaster[VECTOR_MAX*VECTOR_MAX];
static U furCacheNative[VECTOR_MAX*VECTOR_MAX],furCacheLogical[WID*WID];
typedef struct {int bi,w,h;U tint;float sx,sy,ox,oy;} FurKey;
static FurKey furKey[2]={{-1},{-1}},furRasterKey={-1};
static int furKeySame(const FurKey*k,int bi,int w,int h,U tint,float sx,float sy,float ox,float oy){return k->bi==bi&&k->w==w&&k->h==h&&k->tint==tint&&k->sx==sx&&k->sy==sy&&k->ox==ox&&k->oy==oy;}
static int furLoad(int slot,int sh){
 if(sh<0||sh>=8)return 0;
 if(furShape[slot]==sh)return 1;
 U a=plushOffsets[sh],b=plushOffsets[sh+1];
 if(b<=a||!lz4Block(plushData+a,b-a,furData[slot],sizeof(furData[slot])))return 0;
 furShape[slot]=sh;return 1;
}
static void furColor(U tint){
 if(tint==furTint)return;
 int a=0,b=0,k=0,best=0x7fffffff;
 for(int i=0;i<12;i++){
  int r=(int)((tint>>16)&255)-(int)((palette[i]>>16)&255),g=(int)((tint>>8)&255)-(int)((palette[i]>>8)&255),bl=(int)(tint&255)-(int)(palette[i]&255);
  int d=r*r+g*g+bl*bl;if(d<best){best=d;a=b=i;}
 }
 if(best&&color!=colorPrev){
  a=colorPrev;b=color;int n=0,d=0;
  for(int s=0;s<24;s+=8){int v=(int)((palette[b]>>s)&255)-(int)((palette[a]>>s)&255),u=(int)((tint>>s)&255)-(int)((palette[a]>>s)&255);n+=u*v;d+=v*v;}
  if(d)k=clamp(n*256/d,0,256);
 }
 for(int g=0;g<256;g++)furRamp[g]=blendrgb(plushRamps[a][g],plushRamps[b][g],k);
 furTint=tint;
}
static U furSample(int slot,int x,int y){
 if(x<0||y<0||x>=(PLUSH_W-1)*256||y>=(PLUSH_W-1)*256)return 0;
 const unsigned char *p=furData[slot]+((y>>8)*PLUSH_W+(x>>8))*2;
 U u=x&255,v=y&255,iu=256-u,iv=256-v;
 U g=((p[0]*iu+p[2]*u)*iv+(p[PLUSH_W*2]*iu+p[PLUSH_W*2+2]*u)*v+32768)>>16;
 U a=((p[1]*iu+p[3]*u)*iv+(p[PLUSH_W*2+1]*iu+p[PLUSH_W*2+3]*u)*v+32768)>>16;
 if(!a)return 0;
 int neutral=clamp((g*255+a/2)/a,0,255);
 /* Specular sheen belongs on the opaque fur, not on faint, transparent fibers.
    Keep their color slightly deeper so the edge has no pale matte on white. */
 if(a<160&&neutral>170)neutral=170+(neutral-170)*a/160;
 return tintBody(a<<24,furRamp[neutral]);
}
static void furPair(int bi,int *a,int *b,int *k){
 *a=*b=0;*k=0;
 for(int i=0;i<8;i++)if(bi==(int)shapeStart[i]){*a=*b=i;return;}
 for(int i=0;i<8;i++)for(int j=0;j<8;j++)if(i!=j&&bi>=(int)transitionStart[i][j]&&bi<(int)transitionStart[i][j]+28){
  *a=i;*b=j;int t=(bi-transitionStart[i][j])*256/27;*k=t*t/256*(768-2*t)/256;return;
 }
}
/* The source WebPs contain a complete photographed silhouette, including
   wispy, naturally antialiased fibers. Never map each scanline independently:
   concave cloud lobes cause an abrupt row-to-row discontinuity. */
static int furSpan(int w,int h,int *l,int *t,int *r,int *b){
 *l=w;*t=h;*r=*b=-1;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(nativeMask[y*w+x]>=128){
  if(x<*l)*l=x;if(x>*r)*r=x;if(y<*t)*t=y;if(y>*b)*b=y;
 }
 return *b>*t&&*r>*l;
}
typedef struct{int l,t,r,b;} FurBounds;
/* Square-direction parameterization avoids trig or a large mesh. The
   radius is evaluated around a common center in normalized bbox space.
   Interpolate neighbouring rays to avoid angular seams. */
static void furDir(int i,int*dx,int*dy){
 int side=i/64,j=i%64,k=j*8;
 if(side==0){*dx=-256+k;*dy=-256;}
 else if(side==1){*dx=256;*dy=-256+k;}
 else if(side==2){*dx=256-k;*dy=256;}
 else {*dx=-256;*dy=256-k;}
}
static int furRay(int x,int y){
 int ax=absval(x),ay=absval(y),d=ax>ay?ax:ay;
 if(!d)return 0;
 if(ay>=ax&&y<0)return (x+d)*8192/d;
 if(ax>=ay&&x>=0)return 16384+(y+d)*8192/d;
 if(ay>=ax&&y>=0)return 32768+(d-x)*8192/d;
 return (49152+(d-y)*8192/d)&65535;
}
static int furProfileAt(const unsigned short*r,int ray){
 int n=(ray>>8)&255,f=ray&255;return (r[n]*(256-f)+r[(n+1)&255]*f+128)>>8;
}
static void furProfile(const unsigned char*data,int w,int h,int channels,int alpha,FurBounds b,unsigned short*out){
 unsigned short r[FUR_RAYS];int cx=b.l+b.r,cy=b.t+b.b,dx=b.r-b.l,dy=b.b-b.t;
 for(int i=0;i<FUR_RAYS;i++){
  int vx,vy;furDir(i,&vx,&vy);int radius;
  for(radius=256;radius>24;radius-=2){
   int x=clamp((cx+vx*radius*dx/65536+1)/2,0,w-1);
   int y=clamp((cy+vy*radius*dy/65536+1)/2,0,h-1);
   if(data[(y*w+x)*channels+alpha]>=128)break;
  }
  r[i]=(unsigned short)radius;
 }
 /* A small circular smoothing kernel prevents interpolation of single
    antialiasing pixels into visible bands during a morph. */
 for(int i=0;i<FUR_RAYS;i++)out[i]=(unsigned short)((r[(i+254)&255]+2*r[(i+255)&255]+4*r[i]+2*r[(i+1)&255]+r[(i+2)&255]+5)/10);
}
static FurBounds furSourceBounds(int sh){const short*q=plushBounds[sh];return (FurBounds){q[0],q[1],q[2],q[3]};}
static void furPrepareProfile(int slot,int sh){
 if(furRadiiShape[slot]==sh)return;
 furProfile(furData[slot],PLUSH_W,PLUSH_W,2,1,furSourceBounds(sh),furRadii[slot]);furRadiiShape[slot]=sh;
}
static U furAffine(int slot,FurBounds sb,FurBounds target,int x,int y){
 int sx=(sb.l<<8)+(x-target.l)*(sb.r-sb.l)*256/(target.r-target.l);
 int sy=(sb.t<<8)+(y-target.t)*(sb.b-sb.t)*256/(target.b-target.t);
 return furSample(slot,sx,sy);
}
static U furRadial(int slot,FurBounds sb,int nx,int ny,int targetR,int ray,int strength){
 int sr=furProfileAt(furRadii[slot],ray),ratio=sr*256/(targetR>24?targetR:24);
 ratio=clamp(ratio,128,512);
 /* Full affine at either endpoint, smooth radial displacement in between.
    Mapping is continuous in both axes, including the angle wraparound. */
 int scale=256+(ratio-256)*strength/256;
 int x=(sb.l+sb.r)*128+(nx*scale/256)*(sb.r-sb.l)/2;
 int y=(sb.t+sb.b)*128+(ny*scale/256)*(sb.b-sb.t)/2;
 return furSample(slot,x,y);
}
static int furBody(U *dst,int w,int h,int bi,U tint,float sx,float sy,float ox,float oy){
 int logical=(w==WID&&h==WID),idx=logical?0:1;
 U *cache=logical?furCacheLogical:furCacheNative;FurKey *key=&furKey[idx];
 if(furKeySame(key,bi,w,h,tint,sx,sy,ox,oy)){
  for(int i=0;i<w*h;i++)dst[i]=cache[i];return 1;
 }
 if(w<1||h<1||w>VECTOR_MAX||h>VECTOR_MAX)return 0;
 /* Supersample only the fur. At 100% DPI, integrate each 3x3 group of
    premultiplied pixels into a single output pixel; faces stay native-sharp. */
 int ss=clamp(VECTOR_MAX/(w>h?w:h),1,4),rw=w*ss,rh=h*ss;
 /* Logical and HiDPI body draws often share the same 432px intermediate.
    Reuse that exact premultiplied raster instead of computing the same warp
    twice; the extra cache is bounded at about 730 KiB. */
 if(!furKeySame(&furRasterKey,bi,rw,rh,tint,sx,sy,ox,oy)){
  if(!nativeMaskReady(bi,rw,rh,sx,sy,ox,oy))return 0;
  int a,b,k,l,t,r,bot;furPair(bi,&a,&b,&k);
  if(!furLoad(0,a)||(k&&a!=b&&!furLoad(1,b))||!furSpan(rw,rh,&l,&t,&r,&bot))return 0;
  furColor(tint);
  FurBounds target={l,t,r,bot},sa=furSourceBounds(a),sb=furSourceBounds(b);
  int morph=(a!=b&&k>0&&k<256),strength=morph?4*k*(256-k)/256:0;
  if(morph){furPrepareProfile(0,a);furPrepareProfile(1,b);furProfile(nativeMask,rw,rh,1,0,target,targetRadii);}
  if(!morph){
   /* Affine texture coordinates are separable: compute each column and row
      just once instead of dividing twice for every supersampled pixel. */
   int slot=k>=256&&a!=b?1:0;FurBounds src=slot?sb:sa;
   static int sampleX[VECTOR_MAX],sampleY[VECTOR_MAX];int first=rw,last=-1;
   for(int x=0;x<rw;x++){int v=(src.l<<8)+(x-target.l)*(src.r-src.l)*256/(target.r-target.l);sampleX[x]=v;if(v>=0&&v<(PLUSH_W-1)*256){if(x<first)first=x;last=x;}}
   for(int y=0;y<rh;y++)sampleY[y]=(src.t<<8)+(y-target.t)*(src.b-src.t)*256/(target.b-target.t);
   for(int y=0;y<rh;y++){
    int v=sampleY[y],x=0;U*row=furRaster+y*rw;
    if(last<first||v<0||v>=(PLUSH_W-1)*256){for(;x<rw;x++)row[x]=0;continue;}
    for(;x<first;x++)row[x]=0;
    for(;x<=last;x++)row[x]=furSample(slot,sampleX[x],v);
    for(;x<rw;x++)row[x]=0;
   }
  }else for(int yy=0;yy<rh;yy++){
   int ny=(2*yy-t-bot)*256/(bot-t);
   for(int xx=0;xx<rw;xx++){
    int nx=(2*xx-l-r)*256/(r-l),ray=furRay(nx,ny),radius=furProfileAt(targetRadii,ray);
    U ca=furRadial(0,sa,nx,ny,radius,ray,strength),cb=furRadial(1,sb,nx,ny,radius,ray,strength);
    furRaster[yy*rw+xx]=lerpPixel(ca,cb,k);
   }
  }
  furRasterKey=(FurKey){bi,rw,rh,tint,sx,sy,ox,oy};
 }
 int n=ss*ss;
 if(ss==1){for(int i=0;i<w*h;i++)cache[i]=dst[i]=furRaster[i];}
 else for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  U sum[4]={0};
  for(int j=0;j<ss;j++)for(int i=0;i<ss;i++){
   U c=furRaster[(y*ss+j)*rw+x*ss+i];
   for(int k=0;k<4;k++)sum[k]+=(c>>(8*k))&255;
  }
  U c=0;for(int k=0;k<4;k++)c|=((sum[k]+n/2)/n)<<(8*k);
  cache[y*w+x]=dst[y*w+x]=c;
 }
 *key=(FurKey){bi,w,h,tint,sx,sy,ox,oy};return 1;
}
/* Orbit frames contain stars and eyes baked in. Only tint-matching body pixels
   receive fur shading; all other artwork remains pixel-identical. */
static int furIsBody(U p,U tint){
 U a=p>>24;if(a<40)return 0;
 U expected=tintBody(p,tint);
 return absval((int)(p&255)-(int)(expected&255))<=3&&absval((int)((p>>8)&255)-(int)((expected>>8)&255))<=3&&absval((int)((p>>16)&255)-(int)((expected>>16)&255))<=3;
}
static void furOrbit(U *dst,int w,int h,U tint){
 if(!furLoad(0,0))return;furColor(tint);
 int l=w,r=-1,t=h,b=-1;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++)if((dst[y*w+x]>>24)>240&&furIsBody(dst[y*w+x],tint)){if(x<l)l=x;if(x>r)r=x;if(y<t)t=y;if(y>b)b=y;}
 if(r-l<4||b-t<4)return;
 const short *bounds=plushBounds[0];
 int dx=(bounds[2]-bounds[0])*256/(r-l),dy=(bounds[3]-bounds[1])*256/(b-t);
 for(int y=t;y<=b;y++)for(int x=l;x<=r;x++){
  U p=dst[y*w+x];if(!furIsBody(p,tint))continue;
  U c=furSample(0,(bounds[0]<<8)+(x-l)*dx,(bounds[1]<<8)+(y-t)*dy);
  U a=c>>24;if(a<60)continue;
  U rgb=((U)clamp(((c>>16)&255)*255/a,0,255)<<16)|((U)clamp(((c>>8)&255)*255/a,0,255)<<8)|(U)clamp((c&255)*255/a,0,255);
  dst[y*w+x]=tintBody(p,rgb);
 }
}
