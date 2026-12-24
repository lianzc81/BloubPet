/* 122-logical-pixel warm, high-contrast notice with a raised-arms figure.
   Glyphs are antialiased strokes, not a bitmap or external font dependency. */
static void breakEnglish(void){
 /* T A K E A B R E A K: 6 × 11 stroke lettering. */
 static const signed char glyphs[6][8][4]={
  {{0,0,6,0},{3,0,3,11},{-1,0,0,0}},
  {{0,11,3,0},{3,0,6,11},{1,7,5,7},{-1,0,0,0}},
  {{0,0,0,11},{6,0,0,6},{0,6,6,11},{-1,0,0,0}},
  {{0,0,6,0},{0,0,0,11},{0,5,5,5},{0,11,6,11},{-1,0,0,0}},
  {{0,0,0,11},{0,0,4,0},{4,0,6,2},{6,2,4,5},{0,5,4,5},{4,5,6,8},{6,8,4,11},{4,11,0,11}},
  {{0,0,0,11},{0,0,4,0},{4,0,6,2},{6,2,4,5},{4,5,0,5},{3,5,6,11},{-1,0,0,0}}
 };
 const int letters[]={0,1,2,3,1,4,5,3,1,2};float x=40;
 for(int i=0;i<10;i++){
  if(i==4||i==5)x+=4;
  for(int j=0;j<8;j++){const signed char*q=glyphs[letters[i]][j];if(q[0]<0)break;clockstroke(x+q[0],9+q[1],x+q[2],9+q[3],.67f,0x624521,255);}
  x+=7.8f;
 }
}
static void breakChinese(void){
 static const float g[][4]={
  /* 活 */
  {0,1,2,3},{0,5,2,6},{0,13,3,9},{6,2,13,0},{5,5,14,5},{9,1,9,8},{6,8,13,8},{6,8,6,14},{13,8,13,14},{6,14,13,14},
  /* 动 */
  {19,2,25,2},{18,6,26,6},{21,6,19,12},{19,12,25,11},{24,9,26,13},{28,4,33,4},{33,4,32,13},{32,13,29,14},{30,1,29,9},{29,9,26,14},
  /* 一 */
  {37,7,50,7},
  /* 下 */
  {55,2,68,2},{61,2,61,14},{61,6,66,9}
 };
 for(unsigned j=0;j<sizeof(g)/sizeof(g[0]);j++)clockstroke(48+g[j][0],7+g[j][1],48+g[j][2],7+g[j][3],.72f,0x624521,255);
}
static void drawStretchBadge(void){
 clockpill(72,15.5f,61,13,13,0x513317,48);
 clockpill(72,14.5f,60,12,12,0xc09855,230);
 clockpill(72,14.5f,59.2f,11.15f,11.15f,0xffe1a5,255);
 clockpill(26,14.5f,9.4f,9.4f,9.4f,0xf9c873,255);
 int glow=stretchBadgePhase<4?stretchBadgePhase:7-stretchBadgePhase;
 U fg=0x624521;U pulse=(U)(155+glow*32);
 clockstroke(26,8.6f,26,8.6f,1.85f,fg,255);
 clockstroke(26,12.1f,26,17.0f,1.03f,fg,255);
 clockstroke(26,13.1f,22,10.8f,.9f,fg,255);clockstroke(22,10.8f,20.5f,7.9f,.9f,fg,255);
 clockstroke(26,13.1f,30,10.8f,.9f,fg,255);clockstroke(30,10.8f,31.5f,7.9f,.9f,fg,255);
 clockstroke(26,17,23.1f,21,.9f,fg,255);clockstroke(26,17,28.9f,21,.9f,fg,255);
 clockstroke(18.5f,7,17,5.5f,.6f,fg,pulse);clockstroke(33.5f,7,35,5.5f,.6f,fg,pulse);
 if(zh)breakChinese();else breakEnglish();
}
