"""Generate the README countdown GIF from tests/demo_check.c's native pixels.

Run the demo binary in build/ with a docs/ subdirectory, then this script.
"""
from pathlib import Path
from PIL import Image
import numpy as np
raw = Path("docs/countdown_demo.raw").read_bytes()
w,h=144,174
n=w*h*4
assert len(raw)%n==0
frames=[]
for offset in range(0,len(raw),n*3):
    a=np.frombuffer(raw[offset:offset+n],dtype=np.uint8).reshape(h,w,4)
    alpha=a[:,:,3:4].astype(np.float32)
    rgb=np.where(alpha>0,a[:,:,[2,1,0]].astype(np.float32)*255/np.maximum(alpha,1),0).clip(0,255).astype(np.uint8)
    im=Image.fromarray(np.concatenate([rgb,alpha.astype(np.uint8)],axis=2),'RGBA')
    canvas=Image.new('RGBA',(232,190),'#e9eff5')
    canvas.alpha_composite(im,(44,8))
    frames.append(canvas.convert('RGB'))
frames[0].save(Path(__file__).resolve().parents[1]/'docs/countdown.gif',save_all=True,append_images=frames[1:],duration=240,loop=0,optimize=True,disposal=2)
