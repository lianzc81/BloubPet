"""Build a visual overview from the actual native daily routine renderer."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
import numpy as np
ROOT=Path(__file__).resolve().parents[1]
raw=Path("routine-preview.raw").read_bytes()
w,h=288,348
n=w*h*4
assert len(raw)==3*n
def frame(i):
 a=np.frombuffer(raw[i*n:(i+1)*n],dtype=np.uint8).reshape(h,w,4)
 alpha=a[:,:,3:4].astype(np.float32)
 rgb=np.where(alpha>0,a[:,:,[2,1,0]].astype(np.float32)*255/np.maximum(alpha,1),0).clip(0,255).astype(np.uint8)
 return Image.fromarray(np.concatenate([rgb,alpha.astype(np.uint8)],axis=2),'RGBA')
base=Image.new("RGB",(1110,475),"#e8eff5")
d=ImageDraw.Draw(base);reg='/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc';bold='/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc'
title=ImageFont.truetype(bold,28);subtitle=ImageFont.truetype(reg,20);foot=ImageFont.truetype(reg,18)
d.text((24,18),"BloubPet · Daily rhythm",font=title,fill="#24374b")
for i,(label,desc) in enumerate([("工作中 / Focused","09:00 – 18:00（午饭除外）"),("午饭中 / Happy","11:30 – 12:00"),("休息中 / Sleepy","非工作时段或休息日")]):
 x=15+365*i;y=66
 d.rounded_rectangle((x,y,x+350,y+394),radius=18,fill="#ffffff")
 d.text((x+175,y+18),label,font=subtitle,fill="#43576d",anchor="mt")
 pet=frame(i).resize((250,302),Image.Resampling.LANCZOS)
 base.paste(pet,(x+50,y+48),pet)
 d.text((x+175,y+353),desc,font=foot,fill="#667b90",anchor="mt")
base.save(ROOT/"docs/routine-preview.png")
