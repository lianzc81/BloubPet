/* Validate anchored placement at monitor edges and Windows DPI scales. */
#include <stdio.h>
#include <assert.h>
#include "desk.c"
static U dialog[DPW*DPH];
int main(void){
 RECT screens[]={{0,0,1920,1040},{-1920,0,0,1040},{0,0,1280,680},{0,-1200,1600,0},{0,0,800,560}};
 int tested=0;
 for(int i=0;i<5;i++)for(int j=0;j<5;j++){
  int dpi=(int[]){100,125,150,200,250}[j],pw=scaledFor(144,dpi),ph=scaledFor(174,dpi);
  RECT m=screens[i];if(pw>=m.right-m.left||ph>=m.bottom-m.top)continue;
  for(int x=0;x<=4;x++)for(int y=0;y<=4;y++){
   RECT pet={m.left+(m.right-m.left-pw)*x/4,m.top+(m.bottom-m.top-ph)*y/4,0,0};pet.right=pet.left+pw;pet.bottom=pet.top+ph;
   DepPlacement z=depPlaceDialog(pet,m,dpi);int w=scaledFor(DPW,z.scale),h=scaledFor(DPH,z.scale);
   assert(z.scale>0&&z.scale<=dpi);assert(z.x>=m.left&&z.y>=m.top&&z.x+w<=m.right&&z.y+h<=m.bottom);
   if(z.side==0)assert(z.y+h<=pet.top);
   if(z.side==1)assert(z.y>=pet.bottom);
   if(z.side==2)assert(z.x+w<=pet.left);
   if(z.side==3)assert(z.x>=pet.right);
   assert(composeDepartDialog(tested&1,tested%5,z,dialog));
   tested++;
  }
 }
 printf("PASS: %d placements across monitor edges, negative coordinates and 100–250%% DPI\n",tested);
 return 0;
}
