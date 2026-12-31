"""Render the UI concept in exact 640x1408 browser canvases; never scale an entire mockup."""
from pathlib import Path
import html,json,sys
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/unified-game-mockup-20261227'
SUBJECTS='--subjects' in sys.argv
DENSE='--dense' in sys.argv or SUBJECTS
if DENSE:
    OUT=OUT/('subject-v3' if SUBJECTS else 'dense-v2')
    OUT.mkdir(parents=True,exist_ok=True)
SOURCES={
 'study':('lobby-battle-generated-study.png',1402,1122),
 'lobby':('../portrait-19-corrected-20261227/native-1216/lobby.png',640,1216),
 'battle':('../screen-density-20261227/battle-1069/battle.png',640,1069),
 'castle':('../screen-density-20261227/menus-1069/dock-page-3.png',640,1069),
}
if DENSE:
    SOURCES={k:('../'+v[0],v[1],v[2]) for k,v in SOURCES.items()}
def crop(key,x,y,w,h,scale=1,extra=''):
    src,sw,sh=SOURCES[key]
    return f'<span class="crop {extra}" style="width:{w*scale}px;height:{h*scale}px"><img alt="" draggable="false" src="{src}" style="width:{sw*scale}px;height:{sh*scale}px;left:{-x*scale}px;top:{-y*scale}px"></span>'
def placed(content,x,y,extra=''):
    return f'<div class="placed {extra}" style="left:{x}px;top:{y}px">{content}</div>'
def action(label,color,w,icon='',extra=''):
    return f'<button class="action {color} {extra}" style="width:{w}px">{icon}<span>{label}</span></button>'
def atmosphere():
    return '<div class="world-base"></div>'+placed(crop('study',0,0,701,32,640/701),0,0,'branches')+placed(crop('study',701,1060,701,62,640/701),0,1351,'water')+'<div class="safe-marker top"></div><div class="safe-marker bottom"></div>'

lobby=atmosphere()
lobby+=placed(crop('lobby',0,0,640,76),0,112,'interactive hud')
lobby+=placed('<div class="region"><b>늪지대</b><span>스테이지 1</span></div>',182,196,'interactive')
# Art is sampled as independent world components, using one uniform scale.
# The source bitmap is never resized independently on its horizontal/vertical axes.
lobby+=placed(crop('study',90,200,550,570,640/550),0,270,'scene-art lobby-scene')
lobby+=placed('<div class="castle-name">새싹 마차</div>',486,548,'interactive')
lobby+=placed('<div class="shortcut-rail">'+crop('lobby',8,168,70,86,.88)+crop('lobby',9,304,75,84,.88)+'</div>',8,286,'interactive')
lobby+=placed('<div class="shortcut-rail">'+crop('lobby',558,79,76,90,.7)+crop('lobby',555,187,81,112,.7)+crop('lobby',548,314,90,112,.7)+'</div>',558,276,'interactive')
lobby+=placed(action('자원 수령 <small>3</small>','yellow',280),28,972,'interactive')
lobby+=placed(action('원정 <small>ϟ 10</small>','blue',280),332,972,'interactive')
lobby+=placed(action('전투 시작 <small>ϟ 5</small>','yellow',432),104,1072,'interactive primary')
lobby+=placed(crop('lobby',0,1126,640,90),0,1224,'interactive nav')

battle=atmosphere()
battle+=placed('<div class="encounter">전투 01 / 15</div>',180,121,'interactive')
battle+=placed(action('Ⅱ','blue',54),562,119,'interactive pause')
battle+=placed('<div class="encounters">'+''.join('<i class="done"></i>' if i==0 else '<i></i>' for i in range(15))+'</div>',75,183,'interactive')
battle+=placed(crop('study',731,100,640,350),0,260,'scene-art')
battle+=placed(crop('battle',16,472,608,60),16,650,'interactive stat-strip')
battle+=placed('<div class="deck" aria-label="9열 4행 전투 덱">'+''.join(f'<div class="cell" data-col="{x}" data-row="{y}"></div>' for y in range(4) for x in range(9))+'</div>',32,736,'interactive deck-wrap')
for col,sx in [(2,160),(3,224),(4,288)]:
    battle+=placed(crop('battle',sx,542,64,128),32+col*64,736,'deck-item')
battle+=placed(crop('battle',138,810,368,130,1.1),117.6,1020,'interactive reel')
battle+=placed('<div class="energy"><span class="bolt">ϟ</span><div class="energy-bar">'+('<i></i>'*5)+'</div><b>5 / 5</b></div>',91,1180,'interactive')
battle+=placed(action('대포','blue',188),24,1232,'interactive')
battle+=placed(action('공격','yellow',188),226,1232,'interactive')
battle+=placed(action('돌리기','yellow',188),428,1232,'interactive')

if DENSE:
    def dense_world(kind):
        return f'<img class="world-art" src="{kind}-world.png" alt="">'+ '<div class="safe-marker top"></div><div class="safe-marker bottom"></div>'
    lobby=dense_world('lobby')
    lobby+=placed(crop('lobby',0,0,640,76),0,112,'interactive hud')
    lobby+=placed('<div class="region"><b>늪지대</b><span>스테이지 1</span></div>',182,200,'interactive')
    lobby+=placed('<div class="shortcut-rail">'+crop('lobby',8,168,70,86,.88)+crop('lobby',9,304,75,84,.88)+'</div>',8,286,'interactive')
    lobby+=placed('<div class="shortcut-rail">'+crop('lobby',558,79,76,90,.7)+crop('lobby',555,187,81,112,.7)+crop('lobby',548,314,90,112,.7)+'</div>',558,276,'interactive')
    lobby+=placed('<div class="castle-name">새싹 마차</div>',458,892,'interactive')
    lobby+=placed(action('자원 수령 <small>3</small>','yellow',280),28,1036,'interactive')
    lobby+=placed(action('원정 <small>ϟ 10</small>','blue',280),332,1036,'interactive')
    lobby+=placed(action('전투 시작 <small>ϟ 5</small>','yellow',432),104,1130,'interactive primary')
    lobby+=placed(crop('lobby',0,1126,640,90),0,1234,'interactive nav')
    battle=battle.replace(atmosphere(),dense_world('battle'),1)
    battle=battle.replace(placed(crop('study',731,100,640,350),0,260,'scene-art'),'')

if SUBJECTS:
    def subject(file,width,height):
        with Image.open(OUT/file) as im:
            sw,sh=im.size
            assert 'A' in im.getbands(),f'{file}: expected real transparency'
            bbox=im.getchannel('A').getbbox()
            assert im.getchannel('A').getextrema()[0]==0,f'{file}: opaque backdrop'
        x,y,right,bottom=bbox;w,h=right-x,bottom-y
        scale=min(width/w,height/h)
        return f'<span class="subject-crop" style="width:{w*scale}px;height:{h*scale}px"><img src="{file}" alt="" style="width:{sw*scale}px;height:{sh*scale}px;left:{-x*scale}px;top:{-y*scale}px"></span>',w*scale,h*scale
    lobby='<div class="plain-base"></div><div class="safe-marker top"></div><div class="safe-marker bottom"></div>'
    lobby+=placed(crop('lobby',0,0,640,76),0,112,'interactive hud')
    lobby+=placed('<div class="region"><b>늪지대</b><span>스테이지 1</span></div>',182,194,'interactive')
    art,aw,ah=subject('lobby-subject.png',624,610)
    lobby+=placed(art,(640-aw)/2,274+(610-ah)/2,'subject-art')
    lobby+=placed('<div class="shortcut-rail">'+crop('lobby',8,168,70,86,.8)+crop('lobby',9,304,75,84,.8)+'</div>',8,284,'interactive')
    lobby+=placed('<div class="shortcut-rail">'+crop('lobby',558,79,76,90,.7)+crop('lobby',555,187,81,112,.7)+crop('lobby',548,314,90,112,.7)+'</div>',558,276,'interactive')
    facilities='<div class="facilities"><div>'+crop('castle',27,553,110,82,.72)+'<span>투석기 · Lv.1</span></div><div>'+crop('castle',27,714,110,82,.72)+'<span>주방 · Lv.1</span></div></div>'
    lobby+=placed(facilities,24,900,'interactive')
    lobby+=placed(action('자원 수령 <small>3</small>','yellow',280),28,1008,'interactive')
    lobby+=placed(action('원정 <small>ϟ 10</small>','blue',280),332,1008,'interactive')
    lobby+=placed(action('전투 시작 <small>ϟ 5</small>','yellow',432),104,1102,'interactive primary')
    lobby+=placed(crop('lobby',0,1126,640,90),0,1234,'interactive nav')
    battle=battle.replace(dense_world('battle'),'<div class="plain-base"></div><div class="safe-marker top"></div><div class="safe-marker bottom"></div>',1)
    battle=battle.replace('전투 01 / 15','보스전 15 / 15')
    battle=battle.replace('<i></i>','<i class="done"></i>')
    battle=battle.replace(placed(crop('battle',16,472,608,60),16,650,'interactive stat-strip'),placed(crop('battle',16,472,408,60),24,650,'interactive stat-strip'))
    battle+=placed('<div class="boss-label">늪지대 보스</div>',426,304,'interactive')
    battle+=placed(crop('battle',426,472,190,60),426,334,'interactive enemy-health')
    art,aw,ah=subject('battle-subject.png',640,400)
    battle+=placed(art,(640-aw)/2,234+(400-ah)/2,'subject-art battle-subject')

css='''
@font-face{font-family:Maple;src:url('../../Resources/fonts/MaplestoryBold.ttf')}*{box-sizing:border-box}body{margin:0;background:#101720;color:#f3f5f7;font-family:Maple,system-ui,sans-serif}header{padding:24px 28px 12px}header h1{font-size:26px;margin:0 0 8px}header p{font:14px/1.6 system-ui,sans-serif;color:#bdcbd4;margin:6px 0}a{color:#ffdb8a}button{font:inherit}nav{display:flex;gap:20px;align-items:center;font:14px system-ui,sans-serif}.gallery{display:flex;gap:28px;align-items:flex-start;padding:14px 28px 30px;overflow-x:auto}.screen{margin:0;flex:0 0 640px}.screen>figcaption{font:16px system-ui,sans-serif;margin-bottom:12px}.phone{position:relative;width:640px;height:1408px;overflow:hidden;isolation:isolate;background:#0c1d2d;outline:1px solid #57717d}.placed{position:absolute;z-index:3}.crop{position:relative;display:block;overflow:hidden;flex:none}.crop img{position:absolute;max-width:none;image-rendering:pixelated;pointer-events:none}.world-base{position:absolute;inset:0;background:radial-gradient(ellipse at 50% 33%,#193c52 0%,transparent 49%),linear-gradient(#0b192c 0%,#142d3e 48%,#213d43 68%,#152c35 100%)}.world-base:after{content:'';position:absolute;inset:855px 0 0;opacity:.22;background:repeating-linear-gradient(0deg,transparent 0 37px,#537079 38px 41px,transparent 42px 44px),repeating-linear-gradient(90deg,#111b24 0 66px,#6b7471 67px 69px,#1a303c 70px 132px)}.hud{z-index:8}.branches{z-index:2}.water{z-index:2}.scene-art{z-index:2}.region{width:276px;height:68px;border:2px solid #a49a65;border-radius:8px;background:#132d3be8;display:flex;flex-direction:column;align-items:center;justify-content:center;font-size:25px;line-height:1.18;color:white;text-shadow:0 2px #061019}.region span{font-size:23px}.shortcut-rail{display:flex;flex-direction:column;gap:18px;background:#102333b8;border-radius:6px;padding:4px}.castle-name{width:154px;height:58px;background:#16303feF;border:2px solid #b99d63;border-radius:6px;font-size:24px;display:grid;place-items:center;text-shadow:0 2px #07121d}.quiet-caption{width:208px;height:38px;border:2px solid #9a9068;border-radius:6px;background:#122b39;font-size:24px;display:grid;place-items:center;text-shadow:0 2px #061019}.action{height:72px;border:3px solid #18252e;border-radius:9px;box-shadow:inset 0 3px #ffffff57,inset 0 -7px #00000040,0 3px 0 #07151acc;display:flex;align-items:center;justify-content:center;gap:12px;padding:4px 10px 8px;color:white;font-size:28px;text-shadow:0 2px 0 #09202c;cursor:pointer;white-space:nowrap}.action:active{transform:translateY(2px)}.action.blue{background:#188fbb}.action.yellow{background:#e9b31b}.action.green{background:#6dae36}.action small{font-size:26px;margin-left:14px}.primary .action{height:80px;font-size:34px}.pause .action{height:54px;font-size:32px}.encounter{font-size:30px;text-shadow:0 2px #07131f}.encounters{width:478px;display:flex;justify-content:space-between;position:relative;gap:10px}.encounters:before{content:'';position:absolute;left:6px;right:6px;height:3px;top:7px;background:#456b7d}.encounters i{position:relative;width:14px;height:14px;border-radius:50%;background:#4c7286;box-shadow:0 2px #07131d}.encounters i.done{background:#f2c954}.stat-strip{z-index:4}.deck{display:grid;width:576px;height:256px;grid-template-columns:repeat(9,64px);grid-template-rows:repeat(4,64px);outline:3px solid #677f85;background:#0e2531ed;box-shadow:0 5px #07151a}.cell{width:64px;height:64px;padding:3px;border:1px solid #415d68}.cell:after{content:'';display:block;width:56px;height:56px;border:1px solid #82bdc4;border-radius:5px;background:linear-gradient(135deg,#102f3d,#061a22)}.deck-item{z-index:5}.energy{height:32px;display:flex;align-items:center;gap:14px;font-size:26px;text-shadow:0 2px #06131e}.bolt{color:#ffd450;font-size:46px;line-height:1}.energy-bar{display:flex;gap:3px;width:348px;height:26px;border:3px solid #142834;border-radius:7px;background:#10222e;padding:2px;box-shadow:0 2px #587989}.energy-bar i{flex:1;background:#f5cd45;border-radius:3px;box-shadow:inset 0 2px #ffeda0,inset 0 -2px #c59620}.safe-marker{position:absolute;left:0;right:0;z-index:20;pointer-events:none;display:none;background:#57cee02b;border-color:#57cee0;border-style:dashed;border-width:0}.safe-marker.top{height:112px;top:0;border-bottom-width:2px}.safe-marker.bottom{height:80px;bottom:0;border-top-width:2px}.show-safe .safe-marker{display:block}.footer{padding:0 28px 28px;font:14px system-ui,sans-serif;color:#bdcbd4}
'''
css+='''header{height:220px}.screen>figcaption{height:24px;line-height:24px}.castle-name{height:82px;background:#16303f}.world-base:after{opacity:.12}.water{height:57px;overflow:hidden}.lobby-scene>.crop{clip-path:polygon(0 0,620px 0,620px 330px,640px 330px,640px 100%,0 100%)}.reel .crop{border-radius:64px}.reel img{mix-blend-mode:lighten}'''
if DENSE:
    css=css.replace("../../Resources/fonts/MaplestoryBold.ttf","../../../Resources/fonts/MaplestoryBold.ttf")
    css+='''.world-art{position:absolute;inset:0;width:640px;height:1408px;object-fit:cover;object-position:50% 50%;image-rendering:pixelated}.shortcut-rail{background:#0b233260;gap:12px}.castle-name{width:170px;height:40px;font-size:22px;background:#122f3bd9}.region{background:#102d3bb8}.deck{background:#071e29d9}.cell:after{background:#051c25b0}.action{box-shadow:inset 0 3px #ffffff52,inset 0 -7px #00000042,0 3px 0 #07151acc}.safe-marker{z-index:20}'''
if SUBJECTS:
    css+='''.plain-base{position:absolute;inset:0;background:#12232e}.subject-crop{display:block;position:relative;overflow:hidden}.subject-crop img{position:absolute;max-width:none;image-rendering:pixelated}.subject-art{z-index:2;pointer-events:none}.region{border:0;background:none}.shortcut-rail{background:#12232e}.facilities{display:flex;gap:12px;width:592px;height:86px}.facilities>div{display:flex;align-items:center;gap:12px;width:290px;border:1px solid #49616b;background:#182d38;padding:8px}.facilities span{font-size:23px}.facilities .crop{flex:none}.nav .crop{background:#12232e}.reel .crop{border-radius:64px}.boss-label{font-size:23px;text-shadow:0 2px #06141e}.enemy-health{z-index:6}'''
page=f'''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>640×1408 로비·전투 시안</title><style>{css}</style><header><h1>640×1408 · 로비와 전투 시안</h1><p>각 화면은 정확히 1:2.2입니다. 구성 영역 y=112~1328(640×1216), 전투판 9열×4행·64px. 배경은 화면 끝까지 이어지며 안전 여백은 한 번만 적용합니다.</p><p>시안용 HTML 구성입니다. 도트 장면은 생성한 참고 그림, HUD·장비·룰렛·하단 메뉴는 기존 네이티브 화면을 사용했습니다. 전체 그림을 세로로 늘리지 않았습니다. 실제 게임 적용본은 아닙니다.</p><nav><label><input type="checkbox" onchange="document.body.classList.toggle('show-safe',this.checked)"> 안전 영역 표시</label><a href="index.html#references">확인한 다른 게임</a><a href="lobby-640x1408.png">로비 PNG</a><a href="battle-640x1408.png">전투 PNG</a></nav></header><main class="gallery"><figure class="screen"><figcaption>로비 · 640×1408</figcaption><div id="lobby" class="phone">{lobby}</div></figure><figure class="screen"><figcaption>전투 · 640×1408</figcaption><div id="battle" class="phone">{battle}</div></figure></main><p class="footer">기존 Maplestory Bold 사용 · <a href="../../Resources/fonts/Maplestory-LICENSE.txt">공식 폰트 이용 안내</a> · 원본 계정·전투 규칙·리소스 등록은 변경하지 않았습니다.</p></html>'''
if DENSE:
    page=page.replace('href="index.html#references"','href="../index.html#references"').replace('href="../../Resources/fonts/Maplestory-LICENSE.txt"','href="../../../Resources/fonts/Maplestory-LICENSE.txt"')
    page=page.replace('도트 장면은 생성한 참고 그림,','세로 전체를 연속된 도트 장면으로 채웠습니다. 도트 장면은 생성한 참고 그림,')
if SUBJECTS:
    page=page.replace('세로 전체를 연속된 도트 장면으로 채웠습니다. 도트 장면은 생성한 참고 그림,','배경은 단색으로 고정했습니다. 성·인물·적은 배경을 분리한 도트 주제 이미지,')
    page=page.replace('배경은 화면 끝까지 이어지며 안전 여백은 한 번만 적용합니다.','배경을 제외한 콘텐츠 자체의 크기·배치로 밀도를 검토합니다. 안전 여백은 한 번만 적용합니다.')
    page=page.replace('640×1408 · 로비와 전투 시안','640×1408 · 단색 배경 밀도 시안')
(OUT/'phone22.html').write_text(page,encoding='utf-8')
print('Wrote exact 640x1408 lobby/battle HTML canvases')
