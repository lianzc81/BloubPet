#include <stdio.h>
#include "desk.c"
typedef struct {U flags;UL id;W label[96];} MenuItem;
static MenuItem rows[12][32];static int counts[12],created;
static H fakeCreate(void){return (H)(UL)++created;}
static B fakeAppend(H menu,U flags,UL id,const W *label){
 int m=(int)(UL)menu;if(m<1||m>11||counts[m]>=32)return 0;
 MenuItem *row=&rows[m][counts[m]++];row->flags=flags;row->id=id;
 int i=0;if(label)for(;i<95&&label[i];i++)row->label[i]=label[i];row->label[i]=0;return 1;
}
H (*p_CreatePopupMenu)(void)=fakeCreate;
B (*p_AppendMenuW)(H,U,UL,const W*)=fakeAppend;
static int eq(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static int storedTracking=-1,profileCalls=0;
static U fakeReadTracking(const W*section,const W*key,int def,const W*path){
 profileCalls++;if(!eq(section,S("desk"))||!eq(key,S("tracking"))||!path[0])return 99;
 return storedTracking<0?(U)def:(U)storedTracking;
}
U (*p_GetPrivateProfileIntW)(const W*,const W*,int,const W*)=fakeReadTracking;
static int trackingDefaults(void){
 if(tracking!=0||attention!=0||loadTracking()!=0||profileCalls)return 1;
 ini[0]='x';ini[1]=0;
 if(loadTracking()!=0||profileCalls!=1)return 2;
 storedTracking=1;if(loadTracking()!=1||profileCalls!=2)return 3;
 storedTracking=0;if(loadTracking()!=0||profileCalls!=3)return 4;
 ini[0]=0;return 0;
}
static int menuTest(int lang,int checks){
 created=0;for(int i=0;i<12;i++)counts[i]=0;
 zh=lang;fixedMood=4;blackEyes=checks;plush=autoMoods=top=clockOn=lunchOn=tracking=quietMode=stretchOn=trayRegistered=clickThrough=checks;workDays=62;stretchMinutes=60;
 petSize=125;shape=3;color=8;stretchStatus=STRETCH_COUNTING;stretchElapsed=75000;stretchPending=0;
 if((UL)buildContextMenu()!=1||created!=11||counts[1]!=20)return 1;
 /* Ordered list: Size, Shape, Color, Language, eye tracking, countdown. */
 UL list[]={7,3,2,11,4,6,8,5,10};
 for(int i=0;i<9;i++)if(rows[1][2+i].flags!=0x10||rows[1][2+i].id!=list[i])return 2;
 if(rows[1][11].flags!=0x800)return 3;
 UL toggles[]={15,2,19};
 for(int i=0;i<3;i++)if(rows[1][12+i].id!=toggles[i]||rows[1][12+i].flags!=(U)(checks?8:0))return 4;
 if(rows[1][15].id!=CLICK_THROUGH_CMD||rows[1][15].flags!=(U)(checks?8:1)||!eq(rows[1][15].label,lang?S("鼠标穿透"):S("Mouse pass-through")))return 20;
 if(rows[1][16].flags!=0x800||rows[1][17].id!=20||rows[1][17].flags!=(U)(checks?0:1)||rows[1][18].id!=13||rows[1][19].id!=4)return 5;
 if(!eq(rows[5][0].label,lang?S("设置工作时间：09:00 - 18:00"):S("Work hours: 09:00 - 18:00")))return 11;
 if(counts[5]!=5||rows[5][0].id!=11||rows[5][1].flags!=0x10||rows[5][1].id!=9||rows[5][2].id!=14||rows[5][3].flags!=0x800||rows[5][4].id!=10||rows[5][4].flags!=(U)(checks?8:0))return 6;
 if(!eq(rows[1][12].label,lang?S("毛绒效果"):S("Plush effect"))||!eq(rows[1][2].label,lang?S("大小"):S("Size")))return 7;
 if(counts[8]!=4||rows[8][0].id!=16||rows[8][1].id!=17||rows[8][2].flags!=0x800||rows[8][3].id!=18||rows[8][3].flags!=(U)(checks?8:0))return 10;
 for(int i=0;i<counts[1];i++)if(rows[1][i].id==6&&rows[1][i].flags!=0x10)return 15;
 if(counts[9]!=7)return 12;for(int i=0;i<7;i++)if(rows[9][i].id!=(UL)(600+(i+1)%7)||rows[9][i].flags!=(U)(i<5?8:0))return 13;
 if(counts[10]!=9||rows[10][0].flags!=1||rows[10][0].id!=0||rows[10][1].flags!=0x800||rows[10][4].id!=702||rows[10][4].flags!=8||rows[10][6].id!=741||rows[10][7].flags!=0x800||rows[10][8].id!=740||rows[10][8].flags!=(U)(checks?8:0))return 14;
 if(!eq(rows[10][0].label,checks?(lang?S("下次提醒：58:45"):S("Next reminder: 58:45")):(lang?S("提醒已关闭"):S("Reminder off"))))return 21;
 if(counts[11]!=MOOD_COUNT+2||rows[11][0].id!=MOOD_AUTO_CMD||rows[11][0].flags!=(U)(checks?8:0)||rows[11][1].flags!=0x800)return 16;
 for(int i=0;i<MOOD_COUNT;i++)if(rows[11][2+i].id!=(UL)(MOOD_FIXED_CMD+i)||rows[11][2+i].flags!=(U)(!checks&&i==fixedMood?8:0)||!eq(rows[11][2+i].label,lang?zhMoods[i]:moodNames[i]))return 17;
 if(!eq(rows[5][4].label,lang?S("开启"):S("Enable"))||!eq(rows[8][3].label,lang?S("开启"):S("Enable")))return 18;
 if(counts[2]!=15||counts[3]!=8||counts[4]!=2||counts[6]!=2||counts[7]!=4)return 8;
 if(rows[2][12].flags!=0x800||rows[2][13].id!=EYE_WHITE_CMD||rows[2][14].id!=EYE_BLACK_CMD||rows[2][13].flags!=(U)(checks?0:8)||rows[2][14].flags!=(U)(checks?8:0)||!eq(rows[2][13].label,lang?S("白色眼睛"):S("White eyes"))||!eq(rows[2][14].label,lang?S("黑色眼睛"):S("Black eyes")))return 19;
 if(rows[2][8].flags!=8||rows[3][3].flags!=8||rows[7][2].flags!=8||rows[4][lang].flags!=8||rows[6][checks?0:1].flags!=8)return 9;
 return 0;
}
int main(void){int initial=trackingDefaults();if(initial){printf("FAIL tracking default %d\n",initial);return initial;}puts("PASS: nearby default with missing INI/key, preserved stored nearby or full-screen choice.");for(int l=0;l<2;l++)for(int c=0;c<2;c++){int r=menuTest(l,c);if(r){printf("FAIL %d %d %d\n",l,c,r);return r;}}puts("PASS: 9 submenus first, 4 toggles below, no game or score, about/exit last; countdown toggle last; both languages and on/off states.");return 0;}
