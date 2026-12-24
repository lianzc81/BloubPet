"""Build the compact, bilingual commute dialog and vehicle artwork."""
from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
import itertools, math
S=3
def init(w,h):
 global im,d
 im=Image.new('RGBA',(w*S,h*S));d=ImageDraw.Draw(im)
def c(a):return tuple(round(x*S) for x in a)
def rr(a,r,f,o=None,w=1):d.rounded_rectangle(c(a),radius=round(r*S),fill=f,outline=o,width=round(w*S))
def el(a,f,o=None,w=1):d.ellipse(c(a),fill=f,outline=o,width=round(w*S))
def ln(p,f,w=2):d.line([c(x) for x in p],fill=f,width=round(w*S),joint='curve')
def poly(p,f):d.polygon([c(x) for x in p],fill=f)
def txt(x,y,t,size,bold=False,col='#192435'):
 f=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-'+('Bold' if bold else 'Regular')+'.ttc',size*S,index=2)
 d.text(c((x,y)),t,font=f,fill=col,anchor='mm')
def pet(x,y,r):
 el((x-r,y-r,x+r,y+r),'#141e2c')
 for a in [-.25,.25]:
  u=x+r*a;rr((u-r*.075,y-r*.20,u+r*.075,y+r*.17),r*.075,'#f6f8fb')
def star(x,y,r,col):
 poly([(x,y-r),(x+r*.22,y-r*.22),(x+r,y),(x+r*.22,y+r*.22),(x,y+r),(x-r*.22,y+r*.22),(x-r,y),(x-r*.22,y-r*.22)],col)
def gradient(a,r,top,bottom,edge=None):
 # Smooth vertical shading clipped to a rounded silhouette.
 from PIL import ImageColor
 x0,y0,x1,y1=c(a); w=x1-x0+1;h=y1-y0+1
 col1=ImageColor.getrgb(top);col2=ImageColor.getrgb(bottom)
 layer=Image.new('RGBA',(w,h));ld=ImageDraw.Draw(layer)
 for iy in range(h):
  v=iy/max(1,h-1)
  ld.line((0,iy,w,iy),fill=tuple(round(m+(n-m)*v) for m,n in zip(col1,col2))+(255,))
 mask=Image.new('L',(w,h));ImageDraw.Draw(mask).rounded_rectangle((0,0,w-1,h-1),radius=round(r*S),fill=255)
 layer.putalpha(mask);im.alpha_composite(layer,(x0,y0))
 if edge:rr(a,r,None,edge,0.7)
def wheel(x,y,r,kind):
 el((x-r,y-r,x+r,y+r),'#233142','#152330',1)
 el((x-r*.76,y-r*.76,x+r*.76,y+r*.76),'#8296a5')
 el((x-r*.60,y-r*.60,x+r*.60,y+r*.60),'#dfebee','#a1b3bc',1)
 if kind=='car':
  for k in range(5):
   a=k*math.tau/5;ln([(x,y),(x+r*.55*math.cos(a),y+r*.55*math.sin(a))],'#8d9ea9',1.5)
 el((x-r*.17,y-r*.17,x+r*.17,y+r*.17),'#4c6575')
def vehicle(i,x,y,passenger=False,foreground=False):
 if i==0:
  # Two articulated metro carriages, a continuous teal waistline and lit glazing.
  if not foreground:
   for dx in [-82,-27,27,82]:wheel(x+dx,y+31,11,'rail')
   rr((x-12,y-18,x+12,y+26),5,'#647c88')
   for a,b in [(-116,-5),(5,116)]:
    gradient((x+a,y-38,x+b,y+31),15,'#f9fdff','#cadde1','#91a8ba')
    gradient((x+a+5,y-28,x+b-5,y+10),9,'#345567','#719da8')
    rr((x+a+3,y+15,x+b-3,y+23),3,'#3f9caa')
    rr((x+a+13,y-34,x+b-13,y-31),1.5,'#ffffff')
   rr((x-106,y-25,x-80,y+7),5,'#628c9b')
   rr((x-34,y-25,x-13,y+7),5,'#628c9b')
   rr((x+13,y-25,x+40,y+7),5,'#628c9b')
   rr((x+49,y-25,x+83,y+7),5,'#c0e8ee')
   rr((x+88,y-25,x+109,y+8),5,'#234556')
   rr((x+100,y+14,x+112,y+20),3,'#fff5cf')
   rr((x-112,y+14,x-105,y+20),3,'#e67865')
  else:
   # Window frame and waistline in front of the passenger.
   rr((x+49,y-25,x+83,y+7),5,None,'#3b6879',1.3)
   ln([(x+52,y-22),(x+64,y-22)],'#e1f7f8',1.2)
   rr((x+46,y+8,x+86,y+14),2,'#dcebee')
   for a in [-57,26]:
    rr((x+a-16,y-27,x+a+16,y+14),4,None,'#8caab0',1)
    ln([(x+a,y-25),(x+a,y+11)],'#8caab0',1.2)
 elif i==1:
  if not foreground:
   # Lightweight mint bicycle: open wheels, diamond frame, stem and swept handle.
   for a in [-48,50]:
    el((x+a-30,y+16,x+a+30,y+76),None,'#253e43',3.6)
    el((x+a-26,y+20,x+a+26,y+72),None,'#92b8ad',1.1)
    if passenger:
     for k in range(8):
      an=k*math.tau/8;ln([(x+a,y+46),(x+a+26*math.cos(an),y+46+26*math.sin(an))],'#92b8ad',1)
     el((x+a-3,y+43,x+a+3,y+49),'#406562')
   for p in [[(-48,46),(-19,2),(0,46),(-48,46)],[(-19,2),(30,2),(0,46)],[(50,46),(30,2),(25,-13),(39,-13)]]:
    ln([(x+a,y+b) for a,b in p],'#175d59',5.8)
    ln([(x+a,y+b-1) for a,b in p],'#64b9a6',2.7)
   ln([(x-25,y-4),(x-10,y-4)],'#334c50',6)
   el((x-6,y+40,x+6,y+52),'#678784','#365958',1)
   rr((x+26,y-16,x+42,y-11),2,'#263e43')
  else:
   rr((x-25,y-4,x-10,y),2,'#263e43')
   rr((x+26,y-16,x+42,y-11),2,'#263e43')
 elif i==2:
  if not foreground:
   # Rounded compact EV, warm enamel, large single glass cabin.
   for a in [-51,51]:wheel(x+a,y+36,17,'car' if passenger else 'plain')
   gradient((x-58,y-45,x+50,y+7),17,'#f0c7a5','#d39060','#b8805c')
   rr((x-44,y-37,x+36,y-7),8,'#638593')
   rr((x-17,y-36,x+34,y-7),6,'#c1dee5')
   gradient((x-87,y-13,x+87,y+39),18,'#f6bf91','#c57747','#ab673f')
   rr((x-78,y-7,x+79,y-2),2.5,'#ffe1c4')
   rr((x+65,y+1,x+84,y+11),4,'#fff4cf')
   rr((x-84,y+3,x-72,y+12),3,'#bc5149')
   for a in [-51,51]:wheel(x+a,y+36,17,'car' if passenger else 'plain')
   rr((x-9,y+2,x+9,y+5),1.5,'#b47755')
  else:
   rr((x-17,y-36,x+34,y-7),6,None,'#8f6c5d',1.2)
   rr((x-17,y-8,x+35,y-1),2,'#f4c093')
   ln([(x-11,y-33),(x+1,y-33)],'#e1f5fa',1.3)
 else:
  if not foreground:
   # Pearly capsule rocket, darker lower skirt and violet fins.
   poly([(x-23,y+5),(x-46,y+41),(x-25,y+39),(x-17,y+27)],'#8271ba')
   poly([(x+23,y+5),(x+46,y+41),(x+25,y+39),(x+17,y+27)],'#8271ba')
   gradient((x-28,y-40,x+28,y+44),22,'#fcfdff','#c7c4e2','#a9a1cc')
   poly([(x-25,y-32),(x-18,y-45),(x,y-66),(x+18,y-45),(x+25,y-32)],'#8873c2')
   poly([(x-12,y-45),(x,y-62),(x+8,y-47)],'#bfaee6')
   el((x-20,y-16,x+20,y+24),'#74669e')
   el((x-16,y-12,x+16,y+20),'#bcdce9')
   rr((x-16,y+37,x+16,y+47),4,'#75659e')
   rr((x-12,y+46,x+12,y+50),2,'#42475f')
   ln([(x-18,y-25),(x-18,y-20)],'#ffffff',2)
  else:
   el((x-20,y-16,x+20,y+24),None,'#75669f',3.4)
   ln([(x-12,y-9),(x-4,y-12)],'#e9f9ff',1.4)
 if passenger and not foreground:
  if i==0:pet(x+66,y-9,12)
  elif i==1:pet(x-17,y-32,29)
  elif i==2:pet(x+8,y-22,14)
  else:pet(x,y+4,15)
  vehicle(i,x,y,False,True)
def scaled_art(i,passenger=False,foreground=False):
 init(240,160)
 vehicle(i,120,76 if i!=1 else 67,passenger,foreground)
 return im.resize((240,160),Image.Resampling.LANCZOS)
# dialog with exact fixed button positions and responsive selection in native code
names=[('Metro','地铁'),('Bike','自行车'),('Car','开车'),('Rocket','火箭')]
colors=[('#ebf3ff','#dceaff'),('#eef8f2','#d9f1e2'),('#fff3e8','#fae4cf'),('#f2effc','#e5ddfb')]
sprites=[scaled_art(i) for i in range(4)]
fronts=[scaled_art(i,foreground=True) for i in range(4)]
cards=[scaled_art(i,True) for i in range(4)]
dialogs=[]
for lang in range(2):
 # Compact anchored popover. Eight pixels of transparent space on each edge
 # leave room for the native pointer to be drawn toward the pet.
 init(320,308)
 rr((8,8,311,299),18,'#fbfcfe','#dbe3ec',1)
 el((280,19,302,41),'#e9edf2');ln([(286,25),(296,35)],'#7b899a',1.4);ln([(296,25),(286,35)],'#7b899a',1.4)
 txt(160,27,'下班啦！' if lang else 'Time to go!',20,True)
 txt(160,48,'今天想怎么回家？' if lang else 'How are we getting home?',12,False,'#69788c')
 for i in range(4):
  x=16+148*(i%2);y=66+98*(i//2)
  rr((x,y,x+140,y+92),12,*colors[i])
  art=cards[i].resize((int(105*S),int(70*S)),Image.Resampling.LANCZOS)
  im.alpha_composite(art,c((x+17.5,y+1)))
  txt(x+70,y+78,names[i][lang],14,True)
 rr((107,266,213,291),10,'#eef1f5')
 txt(160,278,'暂不离开' if lang else 'Stay here',12,False,'#596a7d')
 dialogs.append(im.resize((320,308),Image.Resampling.LANCZOS))
def packed(image):
 for r,g,b,a in image.getdata():
  yield (a<<24)|((r*a+127)//255<<16)|((g*a+127)//255<<8)|((b*a+127)//255)
def write(name,im,out):
 out.write('static const U '+name+'[]={\n')
 data=[]
 for color,group in itertools.groupby(packed(im)):
  n=sum(1 for _ in group);data.append(f'{n},0x{color:08x}')
 for i in range(0,len(data),12):out.write(','.join(data[i:i+12])+',\n')
 out.write('};\n')
with open('departure_assets.h','w') as out:
 for i,im in enumerate(dialogs):write('departDialog'+str(i),im,out)
 for i,im in enumerate(sprites):write('departVehicle'+str(i),im,out)
 for i,im in enumerate(fronts):write('departFront'+str(i),im,out)
print('departure assets generated')
