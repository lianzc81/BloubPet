/* Native plush rendering. MIT textures and tint calibration: see assets/plush/NOTICE.md.
   Resample the neutral fur on the current vector contour. Two body caches preserve
   a cheap eye-only update; all texture pixels are premultiplied before composition. */
#include "plush_assets.h"
extern const unsigned char plushData[] __attribute__((visibility("hidden")));
static unsigned char furData[2][PLUSH_W*PLUSH_W*2];
static int furShape[2]={-1,-1};
static U furRamp[256];static U furTint=0xffffffff;
static int furLeft[VECTOR_MAX],furRight[VECTOR_MAX];
static unsigned char furDistance[VECTOR_MAX*VECTOR_MAX];
static U furSum[VECTOR_MAX][4];
static U furCacheNative[VECTOR_MAX*VECTOR_MAX],furCacheLogical[WID*WID];
typedef struct {int bi,w,h;U tint;float sx,sy,ox,oy;} FurKey;
static FurKey furKey[2]={{-1},{-1}};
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
static int furSpan(int w,int h,int *l,int *t,int *r,int *b){
 *l=w;*t=h;*r=*b=-1;
 for(int y=0;y<h;y++){
  int a=w,z=-1;for(int x=0;x<w;x++)if(nativeMask[y*w+x]>=128){if(a==w)a=x;z=x;}
  furLeft[y]=a;furRight[y]=z;
  if(z>=a){if(a<*l)*l=a;if(z>*r)*r=z;if(y<*t)*t=y;*b=y;}
 }
 return *b>*t&&*r>*l;
}
typedef struct {int y,x,dx;} FurRow;
/* Scanline warp aligns both shape textures to the live contour, including
   the photographed soft alpha fringe. Clamp at narrow tips to avoid stretching. */
static FurRow furRow(int sh,int l,int t,int r,int b,int y){
 const short *bounds=plushBounds[sh];
 int yy=(bounds[1]<<8)+((y-t)*(bounds[3]-bounds[1])*256)/(b-t);
 int fixed=clamp(yy,bounds[1]<<8,bounds[3]<<8),row=fixed>>8,next=row<bounds[3]?row+1:row;
 int frac=fixed&255;
 int ry=clamp(y,t,b);int dl=furLeft[ry],dr=furRight[ry];
 if(dr<dl){dl=l;dr=r;}
 int sl=(plushEdges[sh][row][0]*(256-frac)+plushEdges[sh][next][0]*frac);
 int sr=(plushEdges[sh][row][1]*(256-frac)+plushEdges[sh][next][1]*frac);
 int scale=(bounds[2]-bounds[0])*256/(r-l);
 int dx=clamp((sr-sl)/(dr-dl+1),scale*60/100,scale*180/100);
 int x=(sl+sr)/2-(dl+dr)*dx/2;
 return (FurRow){yy,x,dx};
}
/* Chamfer distance to the actual silhouette, not merely the row's outer
   bounds. This also cleans up stray fibers between the cloud's lobes. */
static int furMin(int a,int b){return a<b?a:b;}
static void furDistances(int w,int h){
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x,v=nativeMask[i]>=128?0:nativeMask[i]>0?1:250;
  if(x)v=furMin(v,furDistance[i-1]+3);
  if(y){v=furMin(v,furDistance[i-w]+3);if(x)v=furMin(v,furDistance[i-w-1]+4);if(x+1<w)v=furMin(v,furDistance[i-w+1]+4);}
  furDistance[i]=(unsigned char)v;
 }
 for(int y=h-1;y>=0;y--)for(int x=w-1;x>=0;x--){
  int i=y*w+x,v=furDistance[i];
  if(x+1<w)v=furMin(v,furDistance[i+1]+3);
  if(y+1<h){v=furMin(v,furDistance[i+w]+3);if(x)v=furMin(v,furDistance[i+w-1]+4);if(x+1<w)v=furMin(v,furDistance[i+w+1]+4);}
  furDistance[i]=(unsigned char)v;
 }
}
static int furBody(U *dst,int w,int h,int bi,U tint,float sx,float sy,float ox,float oy){
 int logical=(w==WID&&h==WID),idx=logical?0:1;
 U *cache=logical?furCacheLogical:furCacheNative;FurKey *key=&furKey[idx];
 if(key->bi==bi&&key->w==w&&key->h==h&&key->tint==tint&&key->sx==sx&&key->sy==sy&&key->ox==ox&&key->oy==oy){
  for(int i=0;i<w*h;i++)dst[i]=cache[i];return 1;
 }
 if(w<1||h<1||w>VECTOR_MAX||h>VECTOR_MAX)return 0;
 /* Supersample only the fur. At 100% DPI, integrate each 3x3 group of
    premultiplied pixels into a single output pixel; faces stay native-sharp. */
 int ss=clamp(VECTOR_MAX/(w>h?w:h),1,4),rw=w*ss,rh=h*ss;
 if(!nativeMaskReady(bi,rw,rh,sx,sy,ox,oy))return 0;
 int a,b,k,l,t,r,bot;furPair(bi,&a,&b,&k);
 if(!furLoad(0,a)||(k&&a!=b&&!furLoad(1,b))||!furSpan(rw,rh,&l,&t,&r,&bot))return 0;
 furColor(tint);furDistances(rw,rh);
 /* Roughly two logical pixels. Smoothly attenuate strands beyond the core. */
 int fringe=clamp((rw*3+40)/64,4,24),n=ss*ss;
 for(int y=0;y<h;y++){
  for(int x=0;x<w;x++)for(int i=0;i<4;i++)furSum[x][i]=0;
  for(int j=0;j<ss;j++){
   int yy=y*ss+j;FurRow p=furRow(a,l,t,r,bot,yy),q=p;
   if(k&&a!=b)q=furRow(b,l,t,r,bot,yy);
   for(int xx=0;xx<rw;xx++){
    int d=furDistance[yy*rw+xx];if(d>=fringe)continue;
    U c=furSample(0,p.x+xx*p.dx,p.y);
    if(k&&a!=b)c=lerpPixel(c,furSample(1,q.x+xx*q.dx,q.y),k);
    if(d&&c){U z=(U)d*256/fringe;U fade=256-(z*z/256)*(768-2*z)/256;c=lerpPixel(0,c,fade);}
    int x=xx/ss;for(int i=0;i<4;i++)furSum[x][i]+=(c>>(8*i))&255;
   }
  }
  for(int x=0;x<w;x++){
   U c=0;for(int i=0;i<4;i++)c|=((furSum[x][i]+n/2)/n)<<(8*i);
   cache[y*w+x]=dst[y*w+x]=c;
  }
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
