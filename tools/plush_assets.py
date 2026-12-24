"""Bake neutral MIT fur images into lossless grayscale+alpha, with a tint ramp.
No codec or browser runtime is required on Windows. Each texture is independent."""
from pathlib import Path
from PIL import Image
import ctypes as C
import numpy as np
ROOT=Path(__file__).resolve().parents[1]
S=432
SHAPES="circle pebble squircle capsule triangle hexagon cloud droplet".split()
PALETTE=[0x344153,0x8b5e3c,0xe8483f,0xf08a24,0xf0b429,0x3ecf8e,0x2fbfa0,0x3b93f0,0x8b5cf6,0xe152b0,0xa3a3a3,0xf1efe9]
lz=C.CDLL('liblz4.so.1')
compress=lz.LZ4_compress_default;compress.argtypes=[C.c_void_p,C.c_void_p,C.c_int,C.c_int];compress.restype=C.c_int
decompress=lz.LZ4_decompress_safe;decompress.argtypes=compress.argtypes;decompress.restype=C.c_int
offset=[0]; rect=[]; edges=[]; data=bytearray()
for name in SHAPES:
    im=Image.open(ROOT / 'assets' / 'plush' / ('shape-'+name+'.webp')).convert('RGBA').resize((S,S),Image.Resampling.LANCZOS)
    rgba=np.asarray(im); a=rgba[:,:,3].astype(np.int32);gray=rgba[:,:,0].astype(np.int32)
    # Fade barely visible fibers, without introducing a pale fringe.
    a=np.where(a<22,np.maximum(0,a*2-22),a)
    masked=a>=128; yy,xx=np.where(masked); t,b=int(yy.min()),int(yy.max())
    l,r=int(xx.min()),int(xx.max());rect.append([l,t,r,b])
    row=[]
    for y in range(S):
        p=np.where(masked[min(b,max(t,y))])[0]
        row.append([int(p.min()),int(p.max())] if len(p) else [l,r])
    edges.append(row)
    # Premultiplied neutral intensity: interpolate transparency without matte bleed.
    raw=np.stack([(gray*a+127)//255,a],axis=-1).astype('uint8').tobytes()
    out=C.create_string_buffer(len(raw)+len(raw)//255+32)
    n=compress(raw,out,len(raw),len(out));assert n>0
    check=C.create_string_buffer(len(raw)); assert decompress(out,check,n,len(raw))==len(raw) and check.raw==raw
    data+=out.raw[:n];offset.append(len(data))
def lin(c):return c/12.92 if c<=.04045 else ((c+.055)/1.055)**2.4
def srgb(c):return 12.92*c if c<=.0031308 else 1.055*c**(1/2.4)-.055
def tint(g,c):
    k=(lin(g/255)/lin(.55))**.6
    sheen=.08*max(0,(g/255-.55)/.45)**2
    v=min(1,lin(c/255)*k); b=round(srgb(v+(1-v)*sheen)*255)
    return min(255,max(0,round(255*(b/255)**1.18)))
with open('plush_assets.h','w') as f:
    f.write('#define PLUSH_W 432\nstatic const U plushOffsets[]={'+','.join(map(str,offset))+'};\n')
    f.write('static const short plushBounds[8][4]={'+','.join('{'+','.join(map(str,r))+'}' for r in rect)+'};\n')
    f.write('static const short plushEdges[8][PLUSH_W][2]={\n')
    for row in edges:f.write('{'+','.join('{%d,%d}'%tuple(r) for r in row)+'},\n')
    f.write('};\nstatic const U plushRamps[12][256]={\n')
    for rgb in PALETTE:
        f.write('{'+','.join(hex(sum(tint(g,(rgb>>s)&255)<<s for s in (16,8,0))) for g in range(256))+'},\n')
    f.write('};\n')
Path('plush.bin').write_bytes(data)
print(f'PASS: 8 fur textures, {len(data):,} compressed bytes')
