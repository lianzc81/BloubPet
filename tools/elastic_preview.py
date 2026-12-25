"""Native-rendered interaction demonstration. Not a Windows screen recording."""
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw, ImageFont
raw=np.memmap('elastic-preview.raw',mode='r',dtype=np.uint8).reshape(2,120,288,288,4)
fontpath='/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc'
f=ImageFont.truetype(fontpath,22);small=ImageFont.truetype(fontpath,15)
def rgba(a):
 a=a.astype(np.uint16);alpha=a[:,:,3:4]
 rgb=np.minimum((a[:,:,[2,1,0]]*255+np.maximum(alpha,1)//2)//np.maximum(alpha,1),255)
 return Image.fromarray(np.concatenate([rgb,alpha],2).astype(np.uint8),'RGBA')
frames=[]
for n in range(120):
 b=Image.new('RGB',(720,390),'#1b1929');d=ImageDraw.Draw(b)
 d.text((360,24),'BloubPet · 弹性互动',font=f,fill='#f5f3fa',anchor='mt')
 for k,label in enumerate(['经典','毛绒']):
  xc=180+360*k
  d.rounded_rectangle((20+k*360,66,340+k*360,352),radius=20,fill='#28243a')
  d.text((xc,79),label,font=small,fill='#bdb8d0',anchor='mt')
  move=max(0,min(20,n-48));dx=move*5;dy=-move*1.6
  im=rgba(raw[k,n]).resize((208,208),Image.Resampling.LANCZOS)
  px=round(xc-51+dx-104);py=round(229+dy-104)
  b.paste(im,(px,py),im)
  # Pointer stays anchored to the moving window; the pet alone visibly trails.
  if 10<=n<=85:
   x=round(xc-28+dx);y=round(244+dy);d=ImageDraw.Draw(b)
   d.polygon([(x,y),(x,y+23),(x+6,y+17),(x+13,y+27),(x+17,y+24),(x+10,y+15),(x+20,y+15)],fill='#ffffff',outline='#232333')
 if n<15:status='静止'
 elif n<22:status='按住 · 软体挤压'
 elif n<45:status='松手 · 弹性回弹'
 elif n<69:status='拖动 · 惯性滞后'
 else:status='松手 · 自然归位'
 ImageDraw.Draw(b).text((360,371),status,font=small,fill='#ddd9ed',anchor='mm')
 frames.append(b)
frames[0].save('../docs/elastic-preview.gif',save_all=True,append_images=frames[1:],duration=33,loop=0,optimize=True)
