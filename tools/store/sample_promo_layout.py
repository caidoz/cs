"""Central gameplay and native-art side compositions for the 30-second trailer."""
from pathlib import Path
import json,subprocess,shutil
from PIL import Image,ImageDraw,ImageFont,ImageOps
ROOT=Path(__file__).resolve().parents[2]
BASE=ROOT/'content/store/ko-KR/service-launch-v2'
OUT=BASE/'videos/layout-v3';OUT.mkdir(exist_ok=True)
ART=BASE/'crowd-inputs'
FONT=ROOT/'content/fonts/promotion/Pretendard-Bold.otf'
NEO=ROOT/'Resources/fonts/neodgm.ttf'
chapters=[('merge','합쳐라.','한계를 넘어.','작은 검 하나가, 전설의 무기가 된다.',4),('growth','방 하나부터,','거대한 요새까지.','짓고, 키우고, 끝까지 살아남아라.',40.2),('raid','끝까지 가라.','거대한 적에\n맞서라.','영웅을 모아, 거대한 적에 맞서라.',72)]
def font(n):return ImageFont.truetype(str(FONT),n)
def paste(im,path,x,bottom,height,flip=False):
    a=Image.open(path).convert('RGBA')
    if flip:a=ImageOps.mirror(a)
    a=a.resize((round(a.width*height/a.height),height),Image.Resampling.NEAREST)
    im.alpha_composite(a,(int(x),int(bottom-height)))
def panel(kind,top,headline,sub):
    im=Image.new('RGBA',(1920,1080),'#090f21');d=ImageDraw.Draw(im)
    # Moonlit staged native art, independent of the actual centre gameplay.
    for y in range(1080):
        t=y/1080;d.line((0,y,1920,y),fill=(int(11+10*t),int(16+7*t),int(37+9*t)))
    d.ellipse((1550,70,1685,205),fill='#eeebd0')
    for x,h in [(0,90),(100,140),(230,100),(380,180),(1420,130),(1540,170),(1730,110),(1860,200)]:
        d.rectangle((x,1010-h,x+105,1060),fill='#142b42')
    # Castle and residents form a supporting illustration, not a second video.
    paste(im,ART/'castle-interior.png' if kind=='growth' else ROOT/'Resources/res/portrait-castle-19.png',-50,1018,630)
    wheel=ROOT/'Resources/res/portrait-wheel-19.png'
    for x in [20,150,280,410]:paste(im,wheel,x,1060,110)
    paste(im,ROOT/'Resources/res/portrait-turret-19.png',275,955,205)
    for j,c in enumerate([65,76,77,78,79,82,83]):paste(im,ART/f'c{c}.png',20+j*70,1000,68)
    for j,c in enumerate([1,0,2]):paste(im,ART/f'c{c}.png',145+j*105,1050,155,True)
    if kind=='siege':
        paste(im,ROOT/'Resources/res/portrait-castle-19.png',1400,1018,510,True)
        for x in [1390,1490,1590,1690]:paste(im,wheel,x,1060,95)
        paste(im,ROOT/'Resources/res/portrait-turret-19.png',1290,955,190,True)
    for j,c in enumerate([3,4,7,13,14,26,49]):paste(im,ART/f'c{c}.png',1250+j*80,1050,90+j*24)
    if kind=='raid' and (OUT/'dragon-base-native.png').exists():paste(im,OUT/'dragon-base-native.png',1480,1050,435)
    d=ImageDraw.Draw(im)
    d.text((62,45),'CASTLE SURVIVOR',font=ImageFont.truetype(str(NEO),30),fill='#f9cb6b')
    d.text((62,130),top,font=font(78),fill='#fff2d3',stroke_width=3,stroke_fill='#101422')
    # Restrict headline to left and right panels; the centre remains untouched.
    lines=headline.replace('거대한 요새까지.','거대한\n요새까지.').replace('한계를 넘어.','한계를\n넘어.').replace('전쟁이 시작된다.','전쟁이\n시작된다.')
    d.multiline_text((1280,240),lines,font=font(78),fill='#ffcf65',spacing=12,stroke_width=3,stroke_fill='#101422')
    copy=sub.replace(', ', ',\n',1)
    d.multiline_text((62,260),copy,font=font(27),fill='#c2cee1',spacing=8)
    d.text((1280,500),'굴리고 · 합치고 · 살아남아라',font=font(25),fill='#d7e1f2')
    # Phone-size viewport at centre; no repeated gameplay crop in the sides.
    d.rounded_rectangle((655,45,1265,1040),radius=24,fill='#050910',outline='#d4ae62',width=3)
    im.save(OUT/f'{kind}-background.png')
    return im
def main():
    for kind,top,title,sub,t in chapters:
        im=panel(kind,top,title,sub)
        shot=OUT/f'{kind}-frame.png'
        subprocess.run([shutil.which('ffmpeg'),'-v','error','-y','-ss',str(t),'-i',str(BASE/'videos/sources/native-phone.mp4'),'-frames:v','1',str(shot)],check=True)
        a=Image.open(shot).convert('RGBA');a.thumbnail((580,970),Image.Resampling.NEAREST)
        im.alpha_composite(a,((1920-a.width)//2,57+(970-a.height)//2));im.convert('RGB').save(OUT/f'{kind}-sample.png')
    sheet=Image.new('RGB',(1280,2160),'#090f21')
    for i,(kind,*_) in enumerate(chapters):
        im=Image.open(OUT/f'{kind}-sample.png');im.thumbnail((1280,720));sheet.paste(im,(0,i*720))
    sheet.save(OUT/'layout-samples.png')
    license_text=(ROOT/'Resources/fonts/Pretendard-LICENSE.txt').read_text(encoding='utf-8-sig')
    (OUT/'Pretendard-LICENSE.txt').write_text('\n'.join(line.rstrip() for line in license_text.splitlines())+'\n',encoding='utf-8')
    print('Saved central gameplay layout samples: '+str(OUT))

if __name__=="__main__":main()
