"""Update the README gallery from the native flat/plush regression frames."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
import numpy as np
ROOT=Path(__file__).resolve().parents[1]
P=288;raw=Path('plush-test.raw').read_bytes()
assert len(raw)==16*P*P*4
a=np.frombuffer(raw,dtype=np.uint8).reshape(8,2,P,P,4)
def frame(i,j):
 q=a[i,j];alpha=q[:,:,3:4].astype(np.float32)
 rgb=(q[:,:,[2,1,0]].astype(np.float32)*255/np.maximum(alpha,1)).clip(0,255).astype(np.uint8)
 return Image.fromarray(np.concatenate([rgb,alpha.astype(np.uint8)],axis=2),'RGBA')
im=Image.new('RGB',(1280,590),'#e8eff5');d=ImageDraw.Draw(im)
f='/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc';b='/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc'
title=ImageFont.truetype(b,28);name=ImageFont.truetype(f,20);sub=ImageFont.truetype(f,16)
d.text((24,16),'BloubPet / Plush effect',font=title,fill='#24374b')
d.text((1256,33),'Native source texture · 8 shapes',font=sub,fill='#657b90',anchor='rm')
names=['圆形 / Circle','鹅卵石 / Pebble','圆角方形 / Squircle','胶囊 / Capsule','三角形 / Triangle','六边形 / Hexagon','云朵 / Cloud','水滴 / Droplet']
for i,s in enumerate(names):
 x=12+i%4*318;y=60+i//4*258
 d.rounded_rectangle((x,y,x+306,y+246),radius=18,fill='white')
 d.text((x+153,y+15),s,font=name,fill='#43576d',anchor='mt')
 for j,s2 in enumerate(['Classic','Plush']):
  pic=frame(i,j).resize((190,190),Image.Resampling.LANCZOS)
  cx=x+77+151*j;im.paste(pic,(cx-95,y+36),pic)
  d.text((cx,y+218),s2,font=sub,fill='#657b90',anchor='mt')
im.save(ROOT/'docs/plush-preview-v024.png',optimize=True)
