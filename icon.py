"""Build the BloubPet icon from a tiny, original vector-style drawing."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFilter
S=4
N=256*S
def box(*xs): return tuple(round(v*S) for v in xs)
im=Image.new("RGBA",(N,N),(0,0,0,0))
# A neutral light squircle makes the navy face readable on any wallpaper.
mask=Image.new("L",(N,N),0)
ImageDraw.Draw(mask).rounded_rectangle(box(12,12,244,244),radius=57*S,fill=255)
gradient=Image.new("RGBA",(N,N))
d=ImageDraw.Draw(gradient)
for y in range(N):
    k=y/(N-1)
    c=tuple(round(a+(b-a)*k) for a,b in zip((251,253,255),(211,229,247)))
    d.line((0,y,N,y),fill=(*c,255))
gradient.putalpha(mask)
im.alpha_composite(gradient)
d=ImageDraw.Draw(im)
d.rounded_rectangle(box(12,12,244,244),radius=57*S,outline=(255,255,255,235),width=2*S)
shadow=Image.new("RGBA",(N,N))
ImageDraw.Draw(shadow).ellipse(box(46,59,210,223),fill=(22,43,70,75))
shadow=shadow.filter(ImageFilter.GaussianBlur(8*S))
im.alpha_composite(shadow)
d=ImageDraw.Draw(im)
d.ellipse(box(43,43,213,213),fill=(17,26,39,255))
# Two distinct capsule eyes, deliberately oversized enough to survive 16 px.
for x,y in [(104,128),(153,124)]:
    eye=Image.new("RGBA",(44*S,58*S))
    ImageDraw.Draw(eye).rounded_rectangle(box(14,7,30,49),radius=8*S,fill=(248,251,255,255))
    eye=eye.rotate(12,resample=Image.Resampling.BICUBIC)
    im.alpha_composite(eye,(round((x-22)*S),round((y-29)*S)))
im=im.resize((256,256),Image.Resampling.LANCZOS)
Path("assets").mkdir(exist_ok=True);Path("docs").mkdir(exist_ok=True)
im.save("docs/icon.png",optimize=True)
im.save("assets/BloubPet.ico",sizes=[(n,n) for n in (16,24,32,48,64,128,256)])
