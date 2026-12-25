#include <stdio.h>
#include <assert.h>
#include "desk.c"
static U screen[VECTOR_MAX*(WINH*3)],saved[VECTOR_MAX*VECTOR_MAX],snap[WID*WID];
static UL now=100000;static int calls;
static UL timeNow(void){return now;}
static B update(H a,H b,POINT*c,SIZE*d,H e,POINT*f,U g,BLEND*h,U i){calls++;return 1;}
UL (*p_GetTickCount64)(void)=timeNow;
B (*p_UpdateLayeredWindow)(H,H,POINT*,SIZE*,H,POINT*,U,BLEND*,U)=update;
static void testHeader(int pct){
 mainSurface=screen;petScale=pct;mainW=scaledFor(WID,pct);mainH=scaledFor(WINH,pct);
 mainBodyValid=0;lastframe=-1;presentedClockW=-1;lastLifeStamp=-1;
 clockOn=1;clockKind=0;clockValue=3599;clockPoll=0;lunchOn=lunchActive=0;zh=0;
 shape=shapeFrom=6;color=colorPrev=8;plush=1;blackEyes=0;mood=moodFrom=0;moodAt=now-500;gesture=0;react=-1;morphing=0;lifeReset();softReset();
 calls=0;showidle(0,0,1000);assert(calls==1&&mainBodyValid&&!headerChanged());
 int n=mainW*bodyNativeH();for(int i=0;i<n;i++)saved[i]=nativeBody()[i];
 showidle(0,0,1000);assert(calls==1);
 /* Body remains exactly equal while the header alone changes. */
 int ph=petPixels(TOPPAD),hsize=mainW*ph;U before=0,after=0;for(int i=0;i<hsize;i++)before=before*31+mainSurface[i];
 clockValue--;assert(headerChanged());showidle(0,0,1000);assert(calls==2&&!headerChanged());
 for(int i=0;i<n;i++)assert(saved[i]==nativeBody()[i]);
 for(int i=0;i<hsize;i++)after=after*31+mainSurface[i];assert(before!=after);
 /* No needless presentation for unrendered attention changes. */
 attention+=50;showidle(0,0,1000);assert(calls==2);
 /* Lazy departure snapshot uses the actual visible body and is equivalent
    to the premultiplied downsample, never stale logical pre-render data. */
 assert(snapshotDeparture());scalePixels(nativeBody(),mainW,bodyNativeH(),snap,WID,WID);
 for(int i=0;i<WID*WID;i++)assert(snap[i]==departPet[i]);
 /* Hide clears cached header; body remains unchanged. */
 clockOn=0;clockValue=-1;showidle(0,0,1000);assert(calls==3);
 for(int i=0;i<hsize;i++)assert(mainSurface[i]==0);
 for(int i=0;i<n;i++)assert(saved[i]==nativeBody()[i]);
 /* Re-enable at previous value, must restore a legible header. */
 clockOn=1;clockValue=3598;showidle(0,0,1000);assert(calls==4);
 int visible=0;for(int i=0;i<hsize;i++)visible|=mainSurface[i]!=0;assert(visible);
}
int main(void){testHeader(100);testHeader(125);testHeader(300);puts("PASS: no redraw for unchanged content, header-only updates, clear/re-enable, exact lazy departure snapshot across DPI scales.");return 0;}
