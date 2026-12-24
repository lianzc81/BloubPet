"""Compose the README masthead from the actual native-rendered classic/plush frames.
Run bash build.sh --reuse-assets --banner from the repository root."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont, ImageFilter
import numpy as np
ROOT=Path(__file__).resolve().parents[1]
W,H=1440,492
yy,xx=np.mgrid[0:H,0:W]
t=(xx/W)[...,None]
left=np.array([249,250,253]);right=np.array([229,237,250])
rgb=left*(1-t)+right*t
# Soft radial accent gives the product art depth without adding visual clutter.
light=np.exp(-(((xx-1200)/430)**2+((yy-170)/270)**2))[...,None]
rgb=rgb*(1-.17*light)+np.array([215,210,250])*(.17*light)
base=Image.fromarray(np.uint8(np.clip(rgb,0,255)),'RGB').convert('RGBA')
raw=Path('banner-render.raw').read_bytes()
def rgba(data,w,h):
    a=np.frombuffer(data,dtype=np.uint8).reshape(h,w,4)
    alpha=a[:,:,3:4].astype(np.float32)
    rgb=np.where(alpha>0,a[:,:,[2,1,0]].astype(np.float32)*255/np.maximum(alpha,1),0).clip(0,255).astype(np.uint8)
    im=Image.fromarray(np.concatenate([rgb,alpha.astype(np.uint8)],axis=2),'RGBA')
    return im.crop(im.getbbox())
n=432*432*4
classic=rgba(raw[:n],432,432);plush=rgba(raw[n:2*n],432,432);clock=rgba(raw[2*n:],432,90)

# Use commonly installed fonts when available; Linux build instructions include Noto CJK.
sans=Path('/usr/share/fonts/truetype/artifacts/inter')
fallback=Path('/usr/share/fonts/truetype/dejavu')
def font(size,bold=False):
    p=sans/('Inter_700Bold.ttf' if bold else 'Inter_500Medium.ttf')
    if not p.exists():p=fallback/('DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf')
    return ImageFont.truetype(str(p),size)
def cn(size,bold=False):
    return ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-'+('Bold' if bold else 'Regular')+'.ttc',size,index=2)
def fit(im,w):
    return im.resize((w,round(im.height*w/im.width)),Image.Resampling.LANCZOS)
# Thin orbit lines, subtly displaced from the original design.
orn=Image.new('RGBA',(W,H));d=ImageDraw.Draw(orn)
for box in [(814,24,1394,467),(853,50,1354,440),(897,83,1310,410)]:
    d.ellipse(box,outline=(120,148,203,58),width=2)
def star(x,y,r,c):
    d.polygon([(x,y-r),(x+r*.23,y-r*.23),(x+r,y),(x+r*.23,y+r*.23),(x,y+r),(x-r*.23,y+r*.23),(x-r,y),(x-r*.23,y-r*.23)],fill=c)
star(1302,103,13,(242,186,105,235));star(853,131,9,(147,151,220,210));star(1373,324,8,(119,160,210,210));star(1001,48,6,(148,168,209,150))
base.alpha_composite(orn)
# Shadows in the banner are just layout decoration, not a change to the pet itself.
shadow=Image.new('RGBA',(W,H));d=ImageDraw.Draw(shadow)
d.ellipse((793,371,969,393),fill=(59,76,111,47))
d.ellipse((1055,399,1320,427),fill=(72,61,119,47))
base.alpha_composite(shadow.filter(ImageFilter.GaussianBlur(13)))
classic=fit(classic,174);plush=fit(plush,306);clock=fit(clock,213)
base.alpha_composite(classic,(808,382-classic.height))
base.alpha_composite(plush,(1014,403-plush.height))
base.alpha_composite(clock,(1061,44))
d=ImageDraw.Draw(base)
d.rounded_rectangle((58,47,242,85),radius=19,fill='#e1eaf8')
d.text((150,66),'DESKTOP PET',font=font(17,True),fill='#55729a',anchor='mm')
d.text((54,103),'BloubPet',font=font(105,True),fill='#17253d',stroke_width=0)
d.text((60,224),'桌宠 Bloub',font=cn(44,True),fill='#324964')
d.text((62,291),'工作时陪伴，下班时一起离开。',font=cn(29),fill='#536982')
d.text((62,369),'WINDOWS  /  NATIVE WIN32  /  NO INSTALL',font=font(17,True),fill='#7087a6')
d.text((895,424),'CLASSIC',font=font(15,True),fill='#5c7190',anchor='mm')
d.text((1167,443),'PLUSH',font=font(15,True),fill='#655f8c',anchor='mm')
base.convert('RGB').save(ROOT/'docs/banner-plush.png',optimize=True)
print('Updated docs/banner-plush.png from native renders.')
