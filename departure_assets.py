"""Build the compact, bilingual commute dialog and vehicle artwork."""
from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
import itertools
S=2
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
def vehicle(i,x,y,passenger=False):
 if i==0:
  for dx in [-80,-28,28,80]:el((x+dx-8,y+29,x+dx+8,y+45),'#4870a0')
  rr((x-10,y-14,x+10,y+29),5,'#91a9cb')
  for a,b in [(-114,-6),(6,114)]:
   rr((x+a,y-36,x+b,y+34),17,'#668ed0');rr((x+a+6,y-29,x+b-6,y+20),11,'#e1edff')
  for a,b in [(-100,-72),(-66,-38),(-32,-17),(17,47),(52,80)]:
   rr((x+a,y-22,x+b,y+(16 if a in [-66,17] else 6)),5,'#bdd3f5')
  for a in [-52,32]:ln([(x+a,y-19),(x+a,y+14)],'#8cacd7',1.5)
  rr((x+85,y-22,x+101,y+7),5,'#426b9d')
  for a,b in [(-108,-12),(12,106)]:rr((x+a,y+24,x+b,y+29),3,'#a8c4f0')
  rr((x+102,y+11,x+112,y+18),3,'#fff5cf')
  if passenger:pet(x+66,y-8,12)
 elif i==1:
  for a in [-41,45]:
   el((x+a-32,y+14,x+a+32,y+78),'#ddf0e3','#6b9c80',4)
   for k in range(6):
    import math
    an=k*math.pi/3;ln([(x+a,y+46),(x+a+28*math.cos(an),y+46+28*math.sin(an))],'#9ebfab',1)
  ln([(x-41,y+46),(x-13,y+2),(x+7,y+46),(x-41,y+46)],'#468468',5);ln([(x-13,y+2),(x+30,y+2),(x+7,y+46)],'#468468',5)
  ln([(x+45,y+46),(x+27,y-10),(x+40,y-10)],'#468468',5);ln([(x-27,y-3),(x-6,y-3)],'#345e51',6);el((x+1,y+40,x+13,y+52),'#5f8a73')
  if passenger:pet(x-16,y-34,31)
 elif i==2:
  rr((x-80,y-10,x+80,y+41),18,'#db9568')
  poly([(x-59,y-12),(x-36,y-42),(x+30,y-42),(x+53,y-12)],'#db9568')
  rr((x-42,y-35,x+26,y-4),9,'#ffede0')
  if passenger:pet(x-7,y-20,20)
  rr((x+53,y+2,x+77,y+14),5,'#fff5d5');rr((x-79,y+2,x-68,y+14),4,'#b96153')
  for a in [-47,47]:el((x+a-16,y+24,x+a+16,y+56),'#39434f');el((x+a-6,y+34,x+a+6,y+46),'#ced6dd')
 else:
  poly([(x-25,y+17),(x-45,y+44),(x-22,y+41)],'#9c85d1');poly([(x+25,y+17),(x+45,y+44),(x+22,y+41)],'#9c85d1')
  rr((x-28,y-29,x+28,y+45),17,'#fbf9ff','#b4a1dc',2);poly([(x-27,y-23),(x,y-64),(x+27,y-23)],'#a990df')
  el((x-21,y-13,x+21,y+29),'#d8cef2')
  if passenger:pet(x,y+8,17)
  rr((x-16,y+38,x+16,y+47),5,'#8b78bd')
def scaled_art(i,passenger=False):
 init(240,160)
 vehicle(i,120,76 if i!=1 else 67,passenger)
 return im.resize((240,160),Image.Resampling.LANCZOS)
# dialog with exact fixed button positions and responsive selection in native code
names=[('Metro','地铁'),('Bike','自行车'),('Car','开车'),('Rocket','火箭')]
colors=[('#ebf3ff','#dceaff'),('#eef8f2','#d9f1e2'),('#fff3e8','#fae4cf'),('#f2effc','#e5ddfb')]
sprites=[scaled_art(i) for i in range(4)]
cards=[scaled_art(i,True) for i in range(4)]
dialogs=[]
for lang in range(2):
 init(440,500)
 rr((1,1,439,499),24,'#fbfcfe','#dbe3ec',1)
 el((403,13,426,36),'#e9edf2');ln([(410,20),(419,29)],'#7b899a',1.4);ln([(419,20),(410,29)],'#7b899a',1.4)
 rr((178,16,262,37),10,'#141e2c');txt(220,26,'00:00:00',12,True,'#f6f8fb')
 pet(220,62,22);star(186,56,5,'#b2a2db');star(254,53,6,'#f2bf75')
 txt(220,108,'下班啦！' if lang else 'Time to go!',27,True)
 txt(220,136,'今天想怎么回家？' if lang else 'How are we getting home?',15,False,'#69788c')
 for i in range(4):
  x=18+208*(i%2);y=157+145*(i//2)
  rr((x,y,x+196,y+135),16,*colors[i])
  art=cards[i].resize((int(144*S),int(96*S)),Image.Resampling.LANCZOS)
  im.alpha_composite(art,c((x+26,y+5)))
  txt(x+98,y+112,names[i][lang],18,True)
 rr((151,453,289,486),13,'#eef1f5')
 txt(220,469,'暂不离开' if lang else 'Stay here',14,False,'#596a7d')
 dialogs.append(im.resize((440,500),Image.Resampling.LANCZOS))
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
print('departure assets generated')
