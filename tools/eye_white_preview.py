"""Generate the all-white-eye palette gallery from the actual native regression frames."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
import numpy as np
ROOT=Path(__file__).resolve().parents[1]
allraw=np.frombuffer(Path('eye-white.raw').read_bytes(),dtype=np.uint8).reshape(2,2,12,432,432,4)
raw=allraw[0]
names=['Ink','Brown','Red','Orange','Amber','Green','Turquoise','Blue','Violet','Pink','Gray','Cream']
base=Image.new('RGB',(1180,890),'#e8eff5');d=ImageDraw.Draw(base)
reg='/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc';bold='/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc'
title=ImageFont.truetype(bold,32);lab=ImageFont.truetype(reg,21);small=ImageFont.truetype(reg,18)
d.text((590,16),'统一白眼睛 · White eyes in every color',font=title,fill='#25364b',anchor='mt')
for m in range(2):
 d.text((30,70+410*m),'经典 / Classic' if m==0 else '毛绒 / Plush',font=lab,fill='#25364b')
 for i,name in enumerate(names):
  x=13+(i%6)*194;y=105+410*m+(i//6)*175
  d.rounded_rectangle((x,y,x+184,y+165),radius=16,fill='#fff' if i<11 else '#f2f5fa')
  q=raw[m,i];alpha=q[:,:,3:4].astype(np.float32)
  rgb=(q[:,:,[2,1,0]].astype(np.float32)*255/np.maximum(alpha,1)).clip(0,255).astype(np.uint8)
  im=Image.fromarray(np.concatenate([rgb,alpha.astype(np.uint8)],axis=2),'RGBA').resize((160,160),Image.Resampling.LANCZOS)
  base.paste(im,(x+12,y-8),im);d.text((x+92,y+143),name,font=small,fill='#526b83',anchor='mm')
base.save(ROOT/'docs/color-preview-v025.png',optimize=True)

# Show the selectable eyes on four representative tints, including the
# hard contrast cases: ink and cream.
compare=Image.new('RGB',(1120,960),'#e8eff5');dd=ImageDraw.Draw(compare)
dd.text((560,20),'眼睛颜色 · White / Black',font=title,fill='#25364b',anchor='mt')
for mode in range(2):
 for dark in range(2):
  row=mode*2+dark;y=92+row*207
  dd.text((25,y+90),('经典' if mode==0 else '毛绒')+(' · 白眼' if dark==0 else ' · 黑眼'),font=lab,fill='#25364b',anchor='lm')
  for j,i in enumerate([0,4,8,11]):
   x=225+j*218
   dd.rounded_rectangle((x,y,x+202,y+196),radius=18,fill='#fff' if i!=11 else '#f2f5fa')
   q=allraw[dark,mode,i];alpha=q[:,:,3:4].astype(np.float32)
   rgb=(q[:,:,[2,1,0]].astype(np.float32)*255/np.maximum(alpha,1)).clip(0,255).astype(np.uint8)
   im=Image.fromarray(np.concatenate([rgb,alpha.astype(np.uint8)],axis=2),'RGBA').resize((184,184),Image.Resampling.LANCZOS)
   compare.paste(im,(x+9,y-2),im);dd.text((x+101,y+173),names[i],font=small,fill='#526b83',anchor='mm')
compare.save(ROOT/'docs/eye-colors-v025.png',optimize=True)
