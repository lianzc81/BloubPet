"""Accelerated native lifecycle preview; idle thresholds are shown as labels."""
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw, ImageFont
raw=np.memmap('life-preview.raw',mode='r',dtype=np.uint8).reshape(216,288,288,4)
font='/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc'
f=ImageFont.truetype(font,25);small=ImageFont.truetype(font,16);title=ImageFont.truetype(font,18)
def rgba(a):
 a=a.astype(np.uint16);alpha=a[:,:,3:4]
 rgb=np.minimum((a[:,:,[2,1,0]]*255+np.maximum(alpha,1)//2)//np.maximum(alpha,1),255)
 return Image.fromarray(np.concatenate([rgb,alpha],2).astype(np.uint8),'RGBA')
frames=[]
for n in range(216):
 b=Image.new('RGB',(440,400),'#1b1929');d=ImageDraw.Draw(b)
 d.text((220,26),'BloubPet · 自然生命感',font=title,fill='#f5f3fa',anchor='mt')
 scale=288;im=rgba(raw[n])
 b.paste(im,(76,66),im)
 if n<55:msg='轻微呼吸 · 自然眨眼';sub='正常陪伴'
 elif n<119:msg='慢慢犯困';sub='无操作约45秒'
 elif n<160:msg='闭眼休息';sub='无操作约90秒'
 else:msg='你回来啦';sub='恢复活动后自然醒来'
 d=ImageDraw.Draw(b);d.text((220,327),msg,font=f,fill='#f5f3fa',anchor='mm')
 d.text((220,363),sub+' · 时间快进预览',font=small,fill='#bdb8d0',anchor='mm')
 frames.append(b)
frames[0].save('../docs/life-preview.gif',save_all=True,append_images=frames[1:],duration=33,loop=0,optimize=True)
