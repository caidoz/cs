"""Store campaign: merge, recruit, build. No hero illustration assets."""
from html import escape
import shutil

PANELS = [
    dict(source=5, tag='01 / MERGE', lines=['머지로', '압도적으로 강해져라!'], sub='장비와 동료를 합쳐 더 강한 전력을 완성하라.', accent='#ffd26a', glow='#704124', art='merge', proof='실제 높은 단계 검을 배치한 진형. 합성 대상은 장비와 동료이며 영웅 자체 합성을 주장하지 않음'),
    dict(source=3, tag='02 / RECRUIT', lines=['히어로와 동료를', '영입하라!'], sub='새로운 영웅과 동료의 스킬로 전장을 돌파하라.', accent='#d3b2ff', glow='#50316d', art='crew', proof='실제 영웅과 동료가 함께 싸우는 스킬 타격 화면. 장식용 히어로 일러스트 없음'),
    dict(source=10, tag='03 / BUILD', lines=['거대한 성을', '세워라!'], sub='작은 이동 성을 넘어, 나만의 거대한 요새로.', accent='#ffdc87', glow='#68452e', art='castle', proof='최고 단계 성을 준비한 실제 네이티브 전투 화면. 자연 성장 속도나 보상을 주장하지 않음'),
    dict(source=2, tag='ROULETTE', lines=['룰렛을 돌려', '다음 한 수를!'], sub='장비와 동료. 눈앞에 펼쳐지는 새로운 선택.', accent='#8cf2d0', glow='#19554d', art='merge', proof='실제 룰렛 결과 카드가 진형으로 이동하는 장면. 합성 동작이라고 주장하지 않음'),
    dict(source=4, tag='CANNON', lines=['성의 대포로', '묵직한 한 방!'], sub='요새의 화력으로 적에게 포격을 가하라.', accent='#ffb978', glow='#783d28', art='cannon', proof='실제 대포 발사 후 적 타격과 피해 숫자가 나타난 장면. HP/피해 숫자를 편집하지 않음'),
    dict(source=6, tag='GROWTH', lines=['성을 키워', '더 먼 전장으로!'], sub='성을 증축하고 다음 전투를 준비하라.', accent='#9bdcfb', glow='#294e63', art='castle', proof='실제 중간 단계 성의 전투 화면. 건설 UI를 합성하지 않음'),
    dict(source=7, tag='SIEGE · AI 연습 화면', lines=['성 대 성', '전력의 승부!'], sub='진형과 포격으로 맞서는 두 이동 요새.', accent='#ffa5a5', glow='#653441', art='cannon', proof='실제 공성전 렌더러의 AI 연습 상대. 접속 중 이용자/실시간 대전이라고 표현하지 않음'),
    dict(source=8, tag='BOSS RAID', lines=['거대한 보스에', '함께 맞서라!'], sub='영웅과 동료의 힘을 모아 보스에 도전하라.', accent='#d7b3ff', glow='#462d6c', art='boss', proof='격리된 네이티브 보스 레이드의 실제 타격 화면. HP/피해 숫자를 편집하지 않음'),
    dict(source=9, tag='SURVIVE', lines=['작은 성 하나', '생존의 시작!'], sub='위협 속에서 시작되는 이동 요새의 여정.', accent='#b4e2e4', glow='#2c5356', art='starter', proof='첫 단계 성의 실제 전투 화면. 동료와 재화는 촬영용 준비 상태'),
    dict(source=1, tag='YOUR STRATEGY', lines=['나만의 진형으로', '끝까지 생존하라!'], sub='머지하고, 영입하고, 거대한 성을 세워라.', accent='#ffd26a', glow='#684a2c', art='crew', proof='실제 진형과 이동 성을 보여주는 전투 준비 화면'),
]


def prepare_design_assets(root, out):
    assets = {
        'castle.png': 'content/store/ko-KR/pixel-launch-v1/inputs/lion-castle-assembly.png',
        'cannon.png': 'Resources/res/portrait-turret-19.png',
        'wood.png': 'Resources/res/grid_items-grid0.png',
        'sword.png': 'Resources/res/grid_items-grid34.png',
        'armor.png': 'Resources/res/grid_items-grid114.png',
        'boss.png': 'content/store/ko-KR/service-launch-v2/videos/layout-v3/dragon-base-native.png',
        'starter.png': 'Resources/res/portrait-castle-01.png',
    }
    destination = out / 'sources/design'
    destination.mkdir(exist_ok=True)
    for name, source in assets.items():
        shutil.copy2(root / source, destination / name)
    return assets


def screenshot_html(panel, shot_ref, size, native_size, index, count):
    w, h = size
    sw, sh = native_size
    tablet = w / h > .65
    type_scale = 1 if tablet else min(1.24, h / w / 1.78)
    scale = min(w * .88 / sw, h * .71 / sh)
    shot_w, shot_h = round(sw * scale), round(sh * scale)
    shot_x, shot_y = (w - shot_w) // 2, round(h * .075)
    combat_closeup = panel['art'] == 'boss'
    if combat_closeup:
        # Increase the whole native image uniformly, clipping only the lower
        # controls. Boss, castle, projectiles and HP retain their native scale.
        shot_w, shot_h = round(w * .98), round(h * .71)
        shot_x = (w - shot_w) // 2
    props = {
        'merge': '<img class="wood" src="../sources/design/wood.png"><span class="merge-arrow">››</span><img class="sword" src="../sources/design/sword.png">',
        'crew': '<img class="shield" src="../sources/design/armor.png"><img class="sword side" src="../sources/design/sword.png">',
        'castle': '<img class="castle" src="../sources/design/castle.png">',
        'cannon': '<img class="cannon" src="../sources/design/cannon.png">',
        'boss': '',
        'starter': '<img class="starter" src="../sources/design/starter.png">',
    }[panel['art']]
    title = ''.join(f'<span class="line l{i}">{escape(line)}</span>' for i, line in enumerate(panel['lines']))
    return f'''<!doctype html><html lang="ko"><meta charset="utf-8"><title>{escape(' '.join(panel['lines']))}</title><style>
@font-face{{font-family:promo;src:url('../sources/Pretendard-Bold.otf')}}
*{{box-sizing:border-box}}body{{margin:0;background:#0a1020;color:#fff;font-family:promo,sans-serif}}
main{{width:{w}px;height:{h}px;position:relative;overflow:hidden;background:radial-gradient(ellipse at 80% 68%,{panel['glow']},transparent 64%),linear-gradient(150deg,#182437,#0a1020 65%)}}
.rays{{position:absolute;inset:0;background:repeating-conic-gradient(from 22deg at 78% 79%,transparent 0deg 12deg,{panel['accent']}0c 12deg 13deg);opacity:.8}}
.aura{{position:absolute;width:88vw;height:88vw;right:-21vw;bottom:7%;border-radius:50%;background:radial-gradient(ellipse,{panel['accent']}30,transparent 70%)}}
.brand{{position:absolute;left:6%;right:6%;top:2%;display:flex;align-items:center;justify-content:space-between;color:#ffe6af;font-size:{'2.1' if tablet else '3'}vw;letter-spacing:-.03em;text-shadow:0 2px 5px #000}}
.brand span{{font-size:1.65vw;letter-spacing:.12em;color:#c7bba9}}
.shot{{position:absolute;left:{shot_x}px;top:{shot_y}px;width:{shot_w}px;height:{shot_h}px;border-radius:1vw;box-shadow:0 0 0 .25vw #19101c,0 0 0 .52vw #b88b4f,0 0 0 .7vw #25141b,0 1.5vw 5vw #0009}}
.shot:before{{content:'';position:absolute;left:50%;top:-.95vw;width:1.5vw;height:1.5vw;transform:translateX(-50%) rotate(45deg);background:{panel['accent']};border:.25vw solid #704c2a;z-index:2}}
.shot img{{display:block;width:100%;height:{'auto' if combat_closeup else '100%'};border-radius:.8vw;image-rendering:pixelated}}
.shot{{overflow:{'hidden' if combat_closeup else 'visible'}}}
.props{{position:absolute;left:0;right:0;top:54%;height:25%;z-index:3;pointer-events:none}}
.props img{{position:absolute;bottom:0;object-fit:contain;image-rendering:pixelated;filter:drop-shadow(0 .8vw .7vw #030710) drop-shadow(0 0 2vw {panel['accent']}30)}}
.wood{{left:56%;height:65%;transform:rotate(-24deg)}}.merge-arrow{{position:absolute;left:69%;bottom:10%;font-size:9vw;color:#fff3b9;text-shadow:0 0 2vw #ffae3a;transform:rotate(-14deg)}}
.sword{{right:1%;height:110%;transform:rotate(22deg)}}.shield{{right:4%;height:65%;transform:rotate(-15deg)}}.sword.side{{right:27%;height:93%;transform:rotate(-20deg)}}
.castle{{right:-4%;height:125%;transform:rotate(5deg)}}.cannon{{right:-5%;height:82%;transform:rotate(-12deg)}}.boss{{right:-2%;height:120%;transform:scaleX(-1)}}.starter{{right:3%;height:115%;transform:rotate(6deg)}}
.banner{{position:absolute;left:-5%;right:-5%;bottom:-2%;height:25%;z-index:4;transform:rotate(-3deg);background:linear-gradient(135deg,{panel['glow']} 0%,#12101c 62%,#0a0b14);border-top:.6vw solid {panel['accent']};box-shadow:0 -1vw 0 #080b14bb}}
.banner:before{{content:'';position:absolute;inset:0;background:repeating-linear-gradient(-12deg,transparent 0 1.2vw,{panel['accent']}0c 1.2vw 1.35vw);opacity:.7}}
header{{position:absolute;left:5%;right:5%;bottom:4.0%;z-index:5;text-align:center;transform:rotate(-3deg)}}
.tag{{font-size:{'1.8' if tablet else '2.2'}vw;letter-spacing:.15em;color:{panel['accent']};margin-bottom:.7vw}}
h1{{margin:0;font-weight:700;letter-spacing:-.055em;line-height:1.11;text-shadow:0 .45vw 0 #070a12,0 0 1vw #000}}
.line{{display:block;paint-order:stroke fill;-webkit-text-stroke:{'.48' if tablet else '.7'}vw #090a11}}
.l0{{font-size:{5.1 if tablet else 6.7 * type_scale:.2f}vw;color:#fff6e9}}
.l1{{font-size:{6.4 if tablet else 8.8 * type_scale:.2f}vw;color:{panel['accent']}}}
.sub{{margin:1.4vw 0 0;font-size:{'1.8' if tablet else '2.35'}vw;color:#e6dcd0;letter-spacing:-.03em;text-shadow:0 2px 6px #000}}
</style><main><div class="rays"></div><div class="aura"></div><div class="brand">캐슬 서바이버<span>MERGE · RECRUIT · BUILD</span></div>
<div class="shot"><img src="{shot_ref}" alt="네이티브 게임 화면"></div><div class="props" aria-label="별도 홍보용 게임 원화 구성">{props}</div>
<div class="banner"></div><header><div class="tag">{escape(panel['tag'])}</div><h1>{title}</h1><p class="sub">{escape(panel['sub'])}</p></header></main></html>'''
