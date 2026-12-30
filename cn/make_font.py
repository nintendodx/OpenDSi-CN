from pathlib import Path as P
import gzip
buf=bytearray(65536*32)
for line in gzip.open('cn/unifont.gz','rt'):
    key,hexcode=line.strip().split(':')
    i=int(key,16)
    if i>65535:continue
    b=bytes.fromhex(hexcode)
    if len(b)==16:b=b''.join((x<<4).to_bytes(2,'big') for x in b)
    if len(b)==32:buf[32*i:32*i+32]=b
import struct

from fontTools.ttLib import TTFont
from PIL import Image,ImageDraw,ImageFont
path='cn/round.ttf'
tt=TTFont(path)
cmap=tt.getBestCmap()
fonts=[ImageFont.truetype(path,n*4) for n in (16,13,11)]
old=bytes(buf)
root=P('src/arm9/source')
chars={ord(c) for s in ('ui.c','ui_setup.h','ui_upload.h','ui_update.h','clock.c','net.c','main.c','report.c') for c in (root/s).read_text(encoding='utf8') if ord(c)>126}
chars.add(0x25a1)
allcp={cp for cp in cmap if 127<=cp<=65535 and not 0xe000<=cp<0xf900}
allcp.update(range(0x3000,0xa000))
allcp.update(range(0xf900,0xfb00))
allcp.update(range(0xff01,0xffef))
order=[0x25a1]+sorted(chars-{0x25a1})+sorted(allcp-chars)
print(len(order),len(chars),[chr(i) for i in chars if i not in cmap],flush=True)
lut=bytearray(131072)
dest=P('dist/OpenDSi')
dest.mkdir(parents=True,exist_ok=True)
table=bytes(round(i*31/255) for i in range(256))
with (dest/'round.cnf').open('wb') as f:
 f.write(lut)
 for i,cp in enumerate(order):
  struct.pack_into('<H',lut,cp*2,i)
  bitmap=old[cp*32:cp*32+32]
  if cp not in cmap and not any(bitmap) and cp!=0x3000:
   struct.pack_into('<H',lut,cp*2,0)
  for font,n in zip(fonts,(16,13,11)):
   if cp in cmap:
    size=n*4
    a=Image.new('L',(size,size))
    asc,desc=font.getmetrics()
    ImageDraw.Draw(a).text((size/2,(size+asc-desc)/2),chr(cp),font=font,anchor='ms',fill=255)
   else:a=Image.frombytes('1',(16,16),bitmap).convert('L')
   f.write(a.resize((n,n),Image.Resampling.LANCZOS).tobytes().translate(table))
 f.seek(0);f.write(lut)
print('complete')
