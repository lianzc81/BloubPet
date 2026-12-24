#include "desk.c"
#include <assert.h>
#include <stdio.h>
static int containsW(const W*s,const W*t){
 for(;*s;s++){const W*a=s,*b=t;while(*b&&*a==*b){a++;b++;}if(!*b)return 1;}return !*t;
}
int main(void){
 for(int lang=0;lang<2;lang++){
  const W*t=aboutText(lang);
  assert(containsW(t,S("v0.2.5"))&&containsW(t,S("lianzc81"))&&containsW(t,S("Miaodan")));
  assert(!containsW(t,S("github.com"))&&!containsW(t,S("<a "))&&!containsW(t,S("dot"))&&!containsW(t,S("苗蛋")));
  assert(!containsW(t,S("Right-click"))&&!containsW(t,S("右键"))&&!containsW(t,S("Catch the Glow")));
  if(lang){assert(containsW(t,S("单击：兴奋"))&&containsW(t,S("双击：疑惑"))&&containsW(t,S("三击：星环"))&&containsW(t,S("四击：生气"))&&containsW(t,S("长按：害羞"))&&containsW(t,S("拖动：移动"))&&containsW(t,S("快速接近：害怕")));}
  else{assert(containsW(t,S("Click: excited"))&&containsW(t,S("Double-click: confused"))&&containsW(t,S("Triple-click: orbit"))&&containsW(t,S("Four clicks: annoyed"))&&containsW(t,S("Hold: shy"))&&containsW(t,S("Drag: move"))&&containsW(t,S("Fast approach: scared")));}
 }
 puts("PASS: concise bilingual About content, author and Miaodan, all seven mouse interactions; no repository link or right-click content.");
}
