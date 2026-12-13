"""Authoring-only two-pane mockup; no game files or runtime assets are changed."""
from pathlib import Path
import csv
import hashlib
import json
import shutil
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/adaptive-layout-v1'
ASSETS=OUT/'assets'
ASSETS.mkdir(parents=True,exist_ok=True)
records=[]
def art(key,source,crop=None):
    p=ROOT/source
    im=Image.open(p).convert('RGBA')
    if crop:im=im.crop(crop)
    dest=ASSETS/(key+'.webp')
    im.save(dest,format='WEBP',lossless=True)
    records.append(dict(key=key,source=source,crop=crop,file=dest.relative_to(OUT).as_posix(),sha256=hashlib.sha256(dest.read_bytes()).hexdigest()))
    return 'assets/'+dest.name

art('night','Resources/res/portrait-night.png')
art('rail','Resources/res/portrait-rail-stone.png')
art('castle','content/store/ko-KR/pixel-launch-v1/inputs/lion-castle-assembly.png')
art('interior','content/store/ko-KR/service-launch-v2/crowd-inputs/castle-interior.png')
art('hero','content/store/ko-KR/pixel-launch-v1/inputs/hero.png')
for key,n in [('crew1',65),('crew2',77),('crew3',82),('enemy',3),('boss',43),('heart',46)]:
    art(key,f'content/store/ko-KR/service-launch-v2/crowd-inputs/c{n}.png')
art('roulette','Resources/res/portrait-ui-05.png')
art('fire','Resources/res/portrait-campfire.png',(0,0,64,64))
for i,key in enumerate(['armory','crew-room','shop-room']):
    art(key,'Resources/res/menu_renewal-rooms-v1.png',(0,i*512,1024,(i+1)*512))
art('gold','Resources/res/portrait-icons.png',(783,437,988,646))
art('energy','Resources/res/portrait-icons.png',(1153,106,1333,322))
art('gem','output/equipment-stats/850/equipment-main.png',(305,14,345,54))
art('card-bg','Resources/res/cardBg.png',(0,0,256,332))
for i in range(3):art('chest'+str(i),f'Resources/res/box{i}.png',(0,0,512,512))
for i,n in enumerate([0,5,11,20,40,65,90,110,126,145]):
    art('gear'+str(i),f'Resources/res/grid_items-grid{n}.png')
for i,col in enumerate([2,0,5,1,3]):
    art('nav'+str(i),'Resources/res/bottomMenu.png',(col*128+16,16,col*128+112,112))
for key,name in [('starter','starter'),('gunner','diana'),('hunter','maxx')]:
    art('banner-'+key,f'Resources/res/product-banner-{name}.png')
for key,sku in [('pack-starter','starter'),('diamond','coin_03'),('grid','grid_32')]:
    art(key,f'content/store/billing-icons-v1/google-play/{sku}.png')
native={
 'lobby':'content/store/ko-KR/service-launch-v2/sources/captures/android-phone/09.png',
 'battle':'content/store/ko-KR/service-launch-v2/sources/captures/android-phone/01.png',
 'siege':'content/store/ko-KR/service-launch-v2/sources/captures/android-phone/07.png',
 'raid':'content/store/ko-KR/service-launch-v2/sources/captures/android-phone/08.png',
 'equipment':'output/equipment-v2-850/equipment.png',
 'gear-detail':'output/equipment-v2-850/equipment-detail.png',
 'crew':'output/crew-list-review/nav-companions.png',
 'castle':'output/four-facility-menu/850/castle-01-menu.png',
 'room':'output/four-facility-menu/850/upgrade-confirm.png',
 'hero':'output/hero-fragment-growth/native/hero-growth-before.png',
 'shop':'output/shop-spec-review/recommended.png',
 'packages':'output/shop-spec-review/packages.png',
 'attendance':'output/attendance-cycle-1797098280560161900/850/attendance-ready.png',
 'mail':'output/mailbox/850/mailbox-list.png',
 'maintenance':'output/mailbox/850/maintenance.png',
}
for key,path in native.items():
    if (ROOT/path).exists():art('native-'+key,path)
for name in ['neodgm.ttf','neodgm-LICENSE.txt']:
    shutil.copy2(ROOT/'Resources/fonts'/name,ASSETS/name)

# All active route families and decision/reward states, rather than unused legacy menus.
rows=[
 ('start','시작','title','타이틀','lobby','title'),
 ('start','시작','login','로그인','lobby','login'),
 ('start','시작','nickname','성주 이름','lobby','nickname'),
 ('start','시작','prologue','프롤로그','lobby','prologue'),
 ('start','시작','tutorial','튜토리얼','battle','tutorial'),
 ('home','로비','lobby','로비','lobby','lobby'),
 ('home','로비','news','시작 이벤트','lobby','news'),
 ('battle','전투','prepare','전투 준비','battle','prepare'),
 ('battle','전투','battle','일반 전투','battle','battle'),
 ('battle','전투','victory','전투 승리','battle','victory'),
 ('battle','전투','reward','상자 보상','lobby','reward'),
 ('battle','전투','expedition','보급 기습','lobby','expedition'),
 ('battle','전투','pause','일시정지','battle','pause'),
 ('gear','장비·영웅','equipment','장비 보관함','equipment','equipment'),
 ('gear','장비·영웅','gear-detail','장비 상세','equipment','gear-detail'),
 ('gear','장비·영웅','merge','일괄 합성','equipment','merge'),
 ('gear','장비·영웅','enhance','장비 강화','equipment','enhance'),
 ('gear','장비·영웅','salvage','장비 분해','equipment','salvage'),
 ('gear','장비·영웅','heroes','히어로','hero','heroes'),
 ('gear','장비·영웅','hero-growth','히어로 조각 강화','hero','hero-growth'),
 ('gear','장비·영웅','hero-unlock','새 히어로','hero','hero-unlock'),
 ('crew','동료','companions','동료 보관함','crew','companions'),
 ('crew','동료','crew-detail','동료 상세·성장','crew','crew-detail'),
 ('castle','성 관리','castle','성 관리','castle','castle'),
 ('castle','성 관리','rooms','시설 목록','castle','rooms'),
 ('castle','성 관리','room','방 업그레이드','room','room'),
 ('castle','성 관리','construction','건설 진행','castle','construction'),
 ('castle','성 관리','expansion','성 증축','castle','expansion'),
 ('castle','성 관리','celebration','완공·줌 연출','castle','celebration'),
 ('castle','성 관리','repair','파손·수리','castle','repair'),
 ('shop','상점','shop','보물 상점','shop','shop'),
 ('shop','상점','packages','패키지','packages','packages'),
 ('shop','상점','product','상품 상세','packages','product'),
 ('shop','상점','grid','전투 진형 확장','packages','grid'),
 ('event','이벤트','attendance','30일 출석','attendance','attendance'),
 ('event','이벤트','pass','시즌 패스','shop','pass'),
 ('event','이벤트','journey','성장 여정','lobby','journey'),
 ('event','이벤트','challenge','도전 모드','battle','challenge'),
 ('siege','공성전','siege-home','공성전 메뉴','siege','siege-home'),
 ('siege','공성전','match','상대 추첨','siege','match'),
 ('siege','공성전','defense','방어 진형','siege','defense'),
 ('siege','공성전','siege','공성전 전투','siege','siege'),
 ('siege','공성전','siege-result','공성전 결과','siege','siege-result'),
 ('raid','보스 레이드','raid-home','레이드 준비','raid','raid-home'),
 ('raid','보스 레이드','raid','보스 레이드 전투','raid','raid'),
 ('raid','보스 레이드','raid-result','레이드 결과','raid','raid-result'),
 ('social','소셜','friends','친구·검색','lobby','friends'),
 ('social','소셜','guild','길드·도움','lobby','guild'),
 ('social','소셜','ranking','랭킹','lobby','ranking'),
 ('social','소셜','mail','우편함','mail','mail'),
 ('social','소셜','mail-detail','우편 상세','mail','mail-detail'),
 ('system','설정·오류','settings','설정','lobby','settings'),
 ('system','설정·오류','language','언어 선택','lobby','language'),
 ('system','설정·오류','network','공용 네트워크 오류','lobby','network'),
 ('system','설정·오류','maintenance','서버 점검','maintenance','maintenance'),
 ('system','설정·오류','delete','계정 삭제 확인','lobby','delete'),
]
pages=[dict(group=g,groupLabel=label,id=i,title=t,native=n,kind=k) for g,label,i,t,n,k in rows]
data=dict(pages=pages,assets={r['key']:r['file'] for r in records},
          products=list(csv.DictReader((ROOT/'docs/store/play_products_20261206.csv').open(encoding='utf-8-sig'))))
(OUT/'screens.json').write_text(json.dumps(data,ensure_ascii=False,indent=2),encoding='utf-8')
template=(ROOT/'tools/ui/adaptive_mockup.html').read_text(encoding='utf-8')
(OUT/'index.html').write_text(template.replace('__DATA__',json.dumps(data,ensure_ascii=False)),encoding='utf-8')
(OUT/'asset-manifest.json').write_text(json.dumps(records,ensure_ascii=False,indent=2),encoding='utf-8')
print(f'Prepared {len(pages)} routes, {len(records)} existing-art assets at {OUT}')
