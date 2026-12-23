"""Extract upstream cubic silhouettes; sample only the live Orbit reaction at 3x.
   LZ4 is a build-time tool. The EXE contains a small bounds-checked decoder."""
import ctypes as C,json,re,struct
from pathlib import Path
meta=json.loads(Path('meta.json').read_text());start=meta['shapes'][0]['start'];orb=next(x for x in meta['reactions'] if x['name']=='orbit')
r=C.CDLL('librsvg-2.so.2');c=C.CDLL('libcairo.so.2');g=C.CDLL('libgobject-2.0.so.0');lz=C.CDLL('liblz4.so.1')
def bind(lib,name,restype,args):
 f=getattr(lib,name);f.restype=restype;f.argtypes=args;return f
P=C.c_void_p;I=C.c_int;Z=C.c_size_t
new=bind(r,'rsvg_handle_new_from_data',P,[C.c_char_p,Z,P]);render=bind(r,'rsvg_handle_render_cairo',I,[P,P]);surface=bind(c,'cairo_image_surface_create',P,[I,I,I]);ctx=bind(c,'cairo_create',P,[P]);getdata=bind(c,'cairo_image_surface_get_data',P,[P]);flush=bind(c,'cairo_surface_flush',None,[P]);destroy=bind(c,'cairo_destroy',None,[P]);ds=bind(c,'cairo_surface_destroy',None,[P]);unref=bind(g,'g_object_unref',None,[P]);compress=bind(lz,'LZ4_compress_default',I,[P,P,I,I]);decompress=bind(lz,'LZ4_decompress_safe',I,[P,P,I,I])
paths=[];data=bytearray();offsets=[0]
W=432;n=W*W*4;dst=C.create_string_buffer(n+n//255+32);check=C.create_string_buffer(n)
for line in open('frames.ndjson'):
 row=json.loads(line);i=row['i'];svg=row['svg']
 if i>=start:
  path=re.search(r'<clipPath id="bodyClip"><path d="([^"]+)"',svg).group(1)
  # 64 endpoints, exact coordinates to 0.01 viewBox unit; Catmull-Rom reconstitutes the cubic.
  parts=path[1:-1].split('C');assert len(parts)==65
  first=[float(x) for x in parts[0].split()]
  pts=[first]+[[float(x) for x in p.split()][-2:] for p in parts[1:-1]]
  assert len(pts)==64
  paths.append([round(v*100) for p in pts for v in p])
 if orb['start']<=i<orb['start']+orb['count']:
  svg=svg.replace('width="144" height="144"',f'width="{W}" height="{W}"',1).encode()
  h=new(svg,len(svg),None);assert h
  s=surface(0,W,W);cr=ctx(s);assert render(h,cr);flush(s)
  raw=getdata(s);sz=compress(raw,dst,n,len(dst));assert sz>0
  assert decompress(dst,check,sz,n)==n and C.string_at(raw,n)==check.raw
  data+=dst.raw[:sz];offsets.append(len(data))
  destroy(cr);ds(s);unref(h)
assert len(paths)==meta['frames']-start and len(offsets)==orb['count']+1
assert all(-32768<=x<=32767 for p in paths for x in p)
with open('vector_assets.h','w') as f:
 f.write(f'#define VECTOR_START {start}\n#define HD_ORBIT_START {orb["start"]}\n#define HD_ORBIT_COUNT {orb["count"]}\n#define HD_ORBIT_W {W}\n')
 f.write('static const short vectorPaths[][128]={\n')
 for p in paths:f.write('{'+','.join(map(str,p))+'},\n')
 f.write('};\nstatic const U hdOrbitOffsets[]={'+','.join(map(str,offsets))+'};\n')
Path('orbit_hd.bin').write_bytes(data)
print(f'PASS: {len(paths)} exact body contours, {len(offsets)-1} native 432px orbit frames, {len(data):,} compressed bytes')
