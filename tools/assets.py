from PIL import Image,ImageDraw,ImageFilter,ImageFont
from pathlib import Path
import numpy as np, math
root=Path('gx/data/images')
def save(name,img): img.save(root/(name+'.png'),optimize=True)
def sky(w,h):
 y,x=np.mgrid[0:h,0:w];x=x/w;y=y/h
 def spot(a,b,c,d):return np.exp(-((x-a)/c)**2-((y-b)/d)**2)
 a=spot(.47,.07,.42,.39);b=spot(.67,.78,.34,.28);c=spot(.12,.55,.37,.32);e=spot(.94,.32,.3,.58)
 return Image.fromarray(np.uint8(np.clip(np.stack([3+0*x,5+211*a+94*b+25*c+62*e,51+196*a+174*b+98*c+77*e],axis=-1),0,255)))
for name in ['background','wbackground']:save(name,sky(640,480))
def font(n,b=False):return ImageFont.truetype('C:/Windows/Fonts/'+('seguisb' if b else 'segoeui')+'.ttf',n)
def brand(w,h,hbc):
 a=sky(w*3,h*3).convert('RGBA') if hbc else Image.new('RGBA',(w*3,h*3))
 d=ImageDraw.Draw(a)
 if hbc:
  for k in range(7):
   d.line([(i,3*h*(.8+.1*math.sin(i*.014+k*.08)+.012*k)) for i in range(w*3)],(45+26*k,235,255),3)
 d.text((w*1.5,h*1.32),'GX Blue',font=font(int(w*.71),True),anchor='mm',fill='white')
 return a.resize((w,h),Image.Resampling.LANCZOS)
brand(128,48,True).save('gx/HBC/icon.png')
save('gxlogo',brand(296,176,False))
def icon(name,kind,size,active):
 w,h=size
 scale=4
 im=Image.new('RGBA',(w*scale,h*scale))
 d=ImageDraw.Draw(im)
 s=min(min(w,h)-2,30 if w<60 else 38)*scale/24
 def xy(x,y):return (round(w*2+s*(x-12)),round(h*2+s*(y-12)))
 def box(x,y,u,v):return xy(x,y)+xy(u,v)
 col=(245,255,255,255) if active else (86,239,255,230)
 edge=(208,255,255,245)
 def line(*pts):d.line([xy(*p) for p in pts],col,round(2*s),joint='curve')
 def rect(a,b,c,e,f=True):d.rounded_rectangle(box(a,b,c,e),s,fill=col if f else None,outline=edge,width=round(s*.9))
 def circle(x,y,r,filled=False):d.ellipse(box(x-r,y-r,x+r,y+r),fill=col if filled else None,outline=col,width=round(s*2))
 if kind=='star':
  d.polygon([xy(12+math.sin(i*math.pi/5)*r,12-math.cos(i*math.pi/5)*r) for i,r in enumerate([11,5.8]*5)],col,edge,width=round(s*.8))
 elif kind=='search':circle(10,10,7);line((15,15),(22,22))
 elif kind=='list':
  for y in [5,12,19]:circle(3,y,1.7,True);rect(8,y-1,22,y+1)
 elif kind in ['grid','channels']:
  for x in [2,10,18]:
   for y in ([2,10,18] if kind=='grid' else [5,14]):rect(x,y,x+4,y+(4 if kind=='grid' else 5))
 elif kind=='flow':
  rect(6,3,18,21,False);line((4,6),(1,6),(1,18),(4,18));line((20,6),(23,6),(23,18),(20,18))
 elif kind in ['lock','unlock']:
  d.arc(box(7,2,17,15),180,360,col,round(s*2));rect(4,10,20,22);d.ellipse(box(10,13,14,17),'#0075ab');d.rectangle(box(11,15,13,19),'#0075ab')
  if kind=='unlock':d.rectangle(box(15,7,20,11),(0,0,0,0))
 elif kind=='power':
  d.arc(box(3,4,21,22),-62,242,col,round(s*2.4));line((12,1),(12,13))
 elif kind=='case':
  rect(7,3,17,10,False);rect(1,7,23,20);d.rectangle(box(1,12,23,13),'#006497');rect(6,11,8,15);rect(16,11,18,15)
 elif kind=='pad':
  d.polygon([xy(*p) for p in [(1,18),(3,7),(6,5),(18,5),(21,7),(23,18),(20,20),(16,15),(8,15),(4,20)]],col,edge,width=round(s))
 elif kind=='disc':circle(12,12,10,True);d.ellipse(box(8,8,16,16),'#0058a2');circle(12,12,2,True);line((16,8),(20,4))
 elif kind=='category':rect(3,4,21,20,False);line((6,12),(10,16),(18,8))
 elif kind=='sd':rect(5,2,19,22,False);rect(8,3,10,9);rect(13,3,15,9)
 elif kind=='house':line((2,12),(12,3),(22,12));rect(6,10,18,21,False)
 elif kind in ['pointer','grab']:
  pts=[(9,10),(10,3),(12,2),(13,3),(13,10),(19,11),(20,14),(17,22),(10,22),(3,15),(4,13),(9,15)]
  if kind=='grab':pts=pts[4:]
  d.polygon([xy(*p) for p in pts],col,'#00367a',width=round(s*1.3))
 else:d.text(xy(12,11),kind,font=font(round(s*(14 if len(kind)<3 else 11)),True),anchor='mm',fill=col)
 glow=Image.new('RGBA',im.size,(0,213,255));glow.putalpha(im.getchannel('A').filter(ImageFilter.GaussianBlur(s*1.7)))
 save(name,Image.alpha_composite(glow,im).resize(size,Image.Resampling.LANCZOS))
kinds=dict(favIcon='star',searchIcon='search',arrangeList='list',arrangeGrid='grid',arrangeBannerGrid='channels',arrangeCarousel='flow',category='category',loader_mode='pad',lock='lock',unlock='unlock',dvd='disc',button_install='disc',settings_button='case',menu_button='Wii',menu_button_gc='GC',menu_button_custom='All',menu_button_nand='CH',menu_button_emunand='Emu',wiimote_poweroff='power',sdcard='sd',browser='house',abcIcon='A-Z',rankIcon='star',playCountIcon='#',playersSortIcon='P')
for p in root.glob('*.png'):
 n=p.stem;k=n.removesuffix('_over').removesuffix('_gray')
 if k in kinds:icon(n,kinds[k],Image.open(p).size,n.endswith('_over') or k.startswith('arrange') and n==k)
 if n.startswith('player') and n.endswith(('point','grab')):icon(n,'grab' if n.endswith('grab') else 'pointer',(96,96),n.startswith('player1'))
for name in ['dialogue_box','dialogue_box_startgame','wdialogue_box_startgame','button_dialogue_box','bg_options_settings','settings_title','settings_title_over','theme_dialogue_box','categoryPrompt','bg_browser','bg_browser_selection','bg_options_entry','scrollbar_box','scrollBarTile','scrollBarTop','scrollBarBottom','progressbar','progressbar_empty']:
 w,h=Image.open(root/(name+'.png')).size
 a=Image.new('RGBA',(w,h));d=ImageDraw.Draw(a)
 if name.startswith('scroll'):
  t=3 if name=='scrollbar_box' else 1
  d.rounded_rectangle((w//2-t,0,w//2+t,h-1),min(t,h//2),fill=(102,247,255,245 if t==3 else 105))
 elif name=='bg_options_entry':
  y,x=np.mgrid[:h,:w]
  a=Image.new('RGBA',(w,h),(73,232,255));a.putalpha(Image.fromarray(np.uint8(100*np.exp(-((x-113)/139)**2-((y-14)/10)**2))))
 else:
  r=min(16,h//3,w//3)
  d.rounded_rectangle((0,0,w-1,h-1),r,fill=(125,232,255,245) if 'over' in name or 'selection' in name or name=='progressbar' else (206,243,255,244),outline='#6cefff',width=2)
 save(name,a)
a=Image.new('RGBA',(640,480))
d=ImageDraw.Draw(a)
for j in range(480):
 v=max(0,1-j/126)
 d.line((0,j,639,j),fill=(188,241,255,int(225*v*v)))
save('settings_background',a)
for key in ['up','down']:
 a=Image.new('RGBA',(32,20));d=ImageDraw.Draw(a);d.line([(10,12),(16,6),(22,12)],(128,243,255,220),2)
 save('scrollbar_arrow'+key,a if key=='up' else a.transpose(Image.Transpose.FLIP_TOP_BOTTOM))
for key in ['scrollBarTop','scrollBarBottom','scrollBarTile']:
 w,h=Image.open(root/(key+'.png')).size
 a=Image.new('RGBA',(w,h));ImageDraw.Draw(a).line((w//2,0,w//2,h-1),(111,246,255,155),2);save(key,a)
for i,c in enumerate(['#f8ffff','#9affdd','#ffbcda','#ffe0a3'],1):
 for k in ['point','grab']:
  name=f'player{i}_{k}'
  icon(name,'pointer' if k=='point' else 'grab',(96,96),True)
  a=Image.open(root/(name+'.png')).convert('RGBA');d=ImageDraw.Draw(a)
  d.ellipse((51,54,67,70),'#0063ae',c);d.text((59,61),str(i),font=font(11,True),anchor='mm',fill=c)
  save(name,a)
