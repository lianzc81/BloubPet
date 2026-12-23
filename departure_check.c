#include <stdio.h>
#include "desk.c"
/* Extract the shipped popup and actual composed animation; no Windows dependency. */
static U sample[DPW*DPH], scene[DAW*DAH];
int main(void){
 FILE *f=fopen("/tmp/bloub-depart-dialog.raw","wb");if(!f)return 1;
 if(!DEP_DECODE(departDialog1,sample,DPW*DPH))return 2;
 fwrite(sample,sizeof(U),DPW*DPH,f);fclose(f);
 if(!decode(shapeStart[0],body))return 3;
 for(int i=0;i<WID*WID;i++)pixels[i]=tintBody(body[i],palette[0]);
 float e[9];for(int k=0;k<2;k++){matrixsingle(0,0,0,0,k,e);rendereye(e,1000);}
 for(int i=0;i<WID*WID;i++)departPet[i]=pixels[i];
 departBits=scene;departOrigin.x=100;departOrigin.y=100;departPetCenter.x=280;departPetCenter.y=130;departMonitor=(RECT){0,0,1000,700};
 f=fopen("/tmp/bloub-depart-frames.raw","wb");if(!f)return 4;
 for(int mode=0;mode<4;mode++){
  departMode=mode;int ok=mode==0?DEP_DECODE(departVehicle0,departSprite,240*160):mode==1?DEP_DECODE(departVehicle1,departSprite,240*160):mode==2?DEP_DECODE(departVehicle2,departSprite,240*160):DEP_DECODE(departVehicle3,departSprite,240*160);
  if(!ok)return 5;
  for(int n=0;n<5;n++){
   int t=(int[]){0,1200,1850,2300,3100}[n];POINT pt=drawDepartureFrame(t);int visible=0;
   for(int i=0;i<DAW*DAH;i++)if(scene[i]>>24)visible++;
   if(visible<50)return 6;if(n==4&&((mode==3&&pt.y>=departOrigin.y)||(mode!=3&&pt.x<=departOrigin.x)))return 7;
   fwrite(scene,sizeof(U),DAW*DAH,f);
  }
 }
 fclose(f);return 0;
}
