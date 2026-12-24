#include <stdio.h>
#include "desk.c"
static U actual[432*432],bare[432*432];
static int stored=-1;
static U readPref(const W*s,const W*k,int def,const W*p){return stored<0?(U)def:(U)stored;}
static B writePref(const W*s,const W*k,const W*v,const W*p){stored=v[0]-'0';return 1;}
U (*p_GetPrivateProfileIntW)(const W*,const W*,int,const W*)=readPref;
B (*p_WritePrivateProfileStringW)(const W*,const W*,const W*,const W*)=writePref;
static int isWhite(U p){return (p>>24)>230&&((p>>16)&255)>222&&((p>>8)&255)>215&&(p&255)>200;}
static int isBlack(U p){return (p>>24)>230&&((p>>16)&255)<43&&((p>>8)&255)<48&&(p&255)<54;}
int main(void){
 ini[0]='x';ini[1]=0;loadEyePreference();if(blackEyes||stored!=-1)return 1;
 chooseEyeColor(1);if(!blackEyes||stored!=1||lastframe!=-1)return 2;
 blackEyes=0;loadEyePreference();if(!blackEyes)return 3;
 chooseEyeColor(0);if(blackEyes||stored!=0)return 4;
 stored=99;loadEyePreference();if(blackEyes)return 5; // invalid setting falls back to white
 FILE*f=fopen("eye-white.raw","wb");if(!f)return 6;
 for(int dark=0;dark<2;dark++){chooseEyeColor(dark);
  for(int mode=0;mode<2;mode++){
   plush=mode;
   for(int c=0;c<12;c++){
    U tint=palette[c];if(eyeforrgb(tint)!=(dark?0x090c13:0xffffff))return 7;
    float e[2][9];for(int j=0;j<2;j++)matrixsingle(0,0,0,0,j,e[j]);
    if(!renderIdleNative(actual,432,432,shapeStart[0],tint,e,1000,0,0))return 8;
    for(int j=0;j<2;j++){int x=(int)((e[j][4]+158)*432/316),y=(int)((e[j][5]+158)*432/316);U p=actual[y*432+x];if(!(dark?isBlack(p):isWhite(p))){printf("eye mismatch: %d %d %d %08x\n",dark,mode,c,p);return 9;}}
    for(int i=0;i<432*432;i++){U p=actual[i],a=p>>24;if((p&255)>a||((p>>8)&255)>a||((p>>16)&255)>a)return 10;}
    if((!dark&&c==11)||(dark&&c==0)){
     if(mode){if(!furBody(bare,432,432,shapeStart[0],tint,1,1,0,0))return 11;}
     else{if(!nativeMaskReady(shapeStart[0],432,432,1,1,0,0))return 11;for(int i=0;i<432*432;i++)bare[i]=tintBody((U)nativeMask[i]<<24,tint);}
     int contrast=0;for(int i=0;i<432*432;i++)if((actual[i]>>24)>240&&(bare[i]>>24)>240){
      int a=(actual[i]>>16)&255,b=(bare[i]>>16)&255;if(dark?a>b+8:b>a+12)contrast++;
     }if(contrast<30){printf("insufficient contrast %d %d %d\n",dark,mode,contrast);return 12;}
    }
    fwrite(actual,4,432*432,f);
   }
  }
  for(int i=0;i<12;i++){U p=recolor(0xfff4f8ff,palette[i]);if(!(dark?isBlack(p):isWhite(p)))return 13;}
 }
 fclose(f);
 puts("PASS: white default and saved black/white choice; both eye colors across all 48 style/color states; contrasting outline on similar colors, orbit and alpha.");
 return 0;
}
