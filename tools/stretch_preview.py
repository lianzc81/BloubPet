"""Create a 10-second reminder GIF from the native renderer."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
import numpy as np
ROOT=Path(__file__).resolve().parents[1]
raw=Path("stretch-preview.raw").read_bytes()
w,h=216,261
n=w*h*4
count=111
assert len(raw)==2*count*n
def frame(i):
 a=np.frombuffer(raw[i*n:(i+1)*n],dtype=np.uint8).reshape(h,w,4)
 alpha=a[:,:,3:4].astype(np.float32)
 rgb=np.where(alpha>0,a[:,:,[2,1,0]].astype(np.float32)*255/np.maximum(alpha,1),0).clip(0,255).astype(np.uint8)
 return Image.fromarray(np.concatenate([rgb,alpha.astype(np.uint8)],axis=2),'RGBA')
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc',18)
title=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',22)
frames=[]
for i in range(count):
 bg=Image.new("RGB",(530,352),"#e8eff5")
 d=ImageDraw.Draw(bg);d.text((265,16),"Stretch reminder · 久坐提醒",font=title,fill="#26394e",anchor="mt")
 for j,name in enumerate(["Classic / EN","Plush / ZH"]):
  x=12+j*259
  d.rounded_rectangle((x,58,x+247,336),radius=18,fill="#ffffff")
  p=frame(j*count+i);bg.paste(p,(x+15,58),p)
  d.text((x+123,313),name,font=font,fill="#587088",anchor="mt")
 frames.append(bg)
frames[0].save(ROOT/'docs/stretch.gif',save_all=True,append_images=frames[1:],duration=[50]*80+[200]*30+[1200],loop=0,optimize=True,disposal=2)
frames[6].save(ROOT/'docs/stretch-preview.png')
