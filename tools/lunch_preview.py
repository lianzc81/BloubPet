"""Create README preview from tests/lunch_preview.c (run from build/)."""
from PIL import Image, ImageDraw, ImageFont
from pathlib import Path
import numpy as np
ROOT=Path(__file__).resolve().parents[1]
raw=Path('lunch-preview.raw').read_bytes()
def rgba(b,w,h):
    a=np.frombuffer(b,dtype=np.uint8).reshape(h,w,4)
    alpha=a[:,:,3:4].astype(np.float32)
    rgb=np.where(alpha>0,a[:,:,[2,1,0]].astype(np.float32)*255/np.maximum(alpha,1),0).clip(0,255).astype('uint8')
    return Image.fromarray(np.concatenate([rgb,alpha.astype('uint8')],axis=2),'RGBA')
n=216*45*4
HEADS=12
headers=[rgba(raw[i*n:(i+1)*n],216,45) for i in range(HEADS)]
frames=np.frombuffer(raw[HEADS*n:],dtype=np.uint8).reshape(2,-1,216,216,4)
F='/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'
B='/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
font=ImageFont.truetype(B,19);small=ImageFont.truetype(F,13)
def panel(i,pre=False):
    o=Image.new('RGB',(550,324),'#e9eef5');d=ImageDraw.Draw(o)
    d.text((18,12),'BloubPet  /  Lunch break',fill='#26384d',font=font)
    d.text((532,18),'11:30 – 12:00',fill='#687a91',font=small,anchor='ra')
    for mode in range(2):
        x=13+mode*269;y=43
        d.rounded_rectangle((x,y,x+255,y+262),radius=15,fill='#fcfdff')
        h=headers[0 if pre else 1+min(HEADS-2,i*40//1000)]
        o.paste(h,(x+19,y+4),h)
        im=rgba(frames[mode,0 if pre else i].tobytes(),216,216)
        o.paste(im,(x+19,y+42),im)
        d.text((x+126,y+250),'CLASSIC' if mode==0 else 'PLUSH',fill='#6a7e96',font=small,anchor='mm')
    return o
images=[panel(0,True)]
dur=[600]
for i in range(0,frames.shape[1],2):
    images.append(panel(i));dur.append(80)
images.append(panel(frames.shape[1]-1));dur.append(700)
images[15].save(ROOT/'docs/lunch-preview.png')
# A shared palette avoids flashing colors between frames.
palette=images[15].quantize(colors=256)
images=[im.quantize(palette=palette,dither=Image.Dither.NONE) for im in images]
images[0].save(ROOT/'docs/lunch.gif',save_all=True,append_images=images[1:],duration=dur,loop=0,optimize=True,disposal=2)
print('Saved native lunch animation preview.')

# Render the actual timer samples (including both language forms of off duty).
from PIL import ImageDraw, ImageFont
clock_raw = Path('clock-icons.raw').read_bytes()
if len(clock_raw) == 5*432*90*4:
    def actual_clock(idx):
        n=432*90*4
        a=Image.frombytes('RGBA',(432,90),clock_raw[idx*n:(idx+1)*n],'raw','BGRA')
        # The native renderer emits premultiplied alpha; unpremultiply for PNG.
        data=[]
        for r,g,b,alpha in a.getdata():
            data.append(tuple(min(255,(v*255+alpha//2)//alpha) if alpha else 0 for v in (r,g,b))+(alpha,))
        a.putdata(data)
        return a
    canvas=Image.new('RGB',(1120,482),'#e8eff5')
    d=ImageDraw.Draw(canvas)
    regular='/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc'
    bold='/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc'
    title=ImageFont.truetype(bold,28)
    label=ImageFont.truetype(regular,21)
    foot=ImageFont.truetype(regular,18)
    d.text((24,18),'BloubPet / Countdown states',font=title,fill='#24374b')
    cards=[(1,'午饭前 · 等待开饭','09:00 – 11:30'),
           (2,'午休中 · 剩余午休','11:30 – 12:00'),
           (0,'上班中 · 下班倒计时','12:00 – 18:00'),
           (4,'休息 · Off duty','18:00 – 次日 09:00')]
    for i,(idx,name,span) in enumerate(cards):
        x=16+(i%2)*552;y=70+(i//2)*200
        d.rounded_rectangle((x,y,x+536,y+186),radius=18,fill='#ffffff')
        d.text((x+268,y+21),name,font=label,fill='#43576d',anchor='mt')
        a=actual_clock(idx)
        canvas.paste(a,(x+52,y+48),a)
        d.text((x+268,y+147),span,font=foot,fill='#6a7d93',anchor='mt')
    canvas.save(ROOT/'docs/clock-modes.png')
