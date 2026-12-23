import ctypes as C, json, struct
from pathlib import Path
from itertools import groupby
from PIL import Image
r=C.CDLL('librsvg-2.so.2');c=C.CDLL('libcairo.so.2');g=C.CDLL('libgobject-2.0.so.0')
def bind(lib,name,restype,args):
 f=getattr(lib,name);f.restype=restype;f.argtypes=args;return f
P=C.c_void_p;I=C.c_int;Z=C.c_size_t
new=bind(r,'rsvg_handle_new_from_data',P,[C.c_char_p,Z,P])
render=bind(r,'rsvg_handle_render_cairo',I,[P,P])
surface=bind(c,'cairo_image_surface_create',P,[I,I,I]);ctx=bind(c,'cairo_create',P,[P])
getdata=bind(c,'cairo_image_surface_get_data',P,[P]);flush=bind(c,'cairo_surface_flush',None,[P])
destroy=bind(c,'cairo_destroy',None,[P]);ds=bind(c,'cairo_surface_destroy',None,[P]);unref=bind(g,'g_object_unref',None,[P])
meta=json.loads(Path('meta.json').read_text());w=meta['w'];assert w*w<65536
offsets=[];data=bytearray();previews=[];selected=set([0,213,429,477,510,550,700,850,950])
for l in open('frames.ndjson'):
 row=json.loads(l);svg=row['svg'].encode()
 h=new(svg,len(svg),None);assert h
 s=surface(0,w,w);cr=ctx(s);assert render(h,cr);flush(s)
 raw=C.string_at(getdata(s),w*w*4)
 destroy(cr);ds(s);unref(h)
 offsets.append(len(data))
 pixels=struct.unpack('<'+str(w*w)+'I',raw)
 # cairo ARGB32 on little-endian: premultiplied BGRA, exactly UpdateLayeredWindow needs
 for pixel,run in groupby(pixels):
  n=sum(1 for _ in run);data+=struct.pack('<HI',n,pixel)
 if row['i'] in selected:
  im=Image.frombytes('RGBa',(w,w),raw,'raw','BGRa');previews.append((row['tag'],im.convert('RGBA')))
 if row['i']%150==0:print(row['i'],flush=True)
offsets.append(len(data))
assert len(offsets)==meta['frames']+1
Path('atlas.bin').write_bytes(data)
Path('offsets.h').write_text('static const unsigned int offsets[]={'+','.join(map(str,offsets))+'};\nstatic const struct {unsigned int start,count;} reactions[]={'+','.join('{%d,%d}'%(x['start'],x['count']) for x in meta['reactions'])+'};\n',encoding='ascii')
with open('offsets.h','a') as f:f.write('static const unsigned int shapeStart[]={'+','.join(str(x['start']) for x in meta['shapes'])+'};\n')
with open('offsets.h','a') as f:f.write('static const unsigned int transitionStart[8][8]={'+','.join('{'+','.join(map(str,row))+'}' for row in meta['transitions'])+'};\n')
# validate exact frame expansion for every frame
for a,b in zip(offsets,offsets[1:]):
 assert (b-a)%6==0 and sum(n for n,p in struct.iter_unpack('<HI',data[a:b]))==w*w
from PIL import ImageDraw,ImageFont
sheet=Image.new('RGB',(3*180,3*180),'#e8edf4');draw=ImageDraw.Draw(sheet)
for i,(tag,im) in enumerate(previews):
 x=i%3*180;y=i//3*180;sheet.paste(im,(x+18,y+6),im);draw.text((x+90,y+158),tag,fill='#334155',anchor='mm')
sheet.save('BloubPet_preview.png')
print('PASS',len(offsets)-1,'frames',len(data),'compressed bytes')
