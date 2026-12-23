/* Offline preview of the actual runtime departure animation, in screen coordinates. */
#include <stdio.h>
#include "desk.c"
static U scene[DAW*DAH];
int main(void){
 if(!decode(shapeStart[0],body))return 1;
 for(int i=0;i<WID*WID;i++)pixels[i]=tintBody(body[i],palette[0]);
 float e[9];for(int k=0;k<2;k++){matrixsingle(0,3,192,0,k,e);rendereye(e,1000);}
 for(int i=0;i<WID*WID;i++)departPet[i]=pixels[i];
 departBits=scene;departOrigin=(POINT){45,22};departPetCenter=(POINT){278,123};departMonitor=(RECT){0,0,560,250};
 for(int mode=0;mode<4;mode++){
  departMode=mode;if(!loadDepartureVehicle(mode))return 2;
  for(int n=0;n<=141;n++){
   int t=n*1000/30;
   POINT p=drawDepartureFrame(t);
   if(n==0&&(p.x!=45||p.y!=22))return 3;
   if(n==141&&((mode==3&&p.y+DAH>0)||(mode!=3&&p.x<560)))return 4;
   fwrite(&p,sizeof(p),1,stdout);fwrite(scene,sizeof(U),DAW*DAH,stdout);
  }
 }
 return 0;
}
