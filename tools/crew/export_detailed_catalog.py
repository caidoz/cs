"""Export current crew/skill/object data plus reproducible model reference quotes."""
from pathlib import Path
import argparse,csv,json,re,hashlib,html,collections,sys
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--out',default='output/crew-detailed-20261223');p.add_argument('--finish',action='store_true');a=p.parse_args()
OUT=ROOT/a.out;OUT.mkdir(parents=True,exist_ok=True)
def table(name):
 return list(csv.DictReader((s for s in (ROOT/'content'/name).read_text(encoding='utf-8-sig').splitlines() if s and not s.startswith('#')),delimiter='\t'))
def writecsv(path,rows):
 if not rows:return
 with path.open('w',encoding='utf-8-sig',newline='') as f:
  w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
crews=table('crew.tsv');skills=table('skill.tsv');by_skill={r['enum_name']:r for r in skills};by_enemy={r['enum_name']:r for r in table('enemy.tsv') if r['enum_name']};trees={int(r['crew']):r for r in table('merge_tree.tsv')};turns={int(r['crew']):r for r in table('crew-skill-turns.tsv')};auth={int(r['id']):r for r in table('hero_allies_balance.tsv')};calls={int(r['crew']):r for r in table('crew_skill_loadout.tsv')}
assert len(crews)==64 and len(trees)==64 and len(turns)==64
sys.path.insert(0,str(ROOT/'tools/content'))
import gacha_rates as packed
pack=packed.read_pack();item_types=packed.read_item_types();starts=packed.cells_of(pack,'itemStartCnt');item_stars=packed.cells_of(pack,'itemStar');crew_offset=starts[item_types['ITEM_CREW']]
collection_stars={i:item_stars[crew_offset+i]//100 for i in range(64)}
assert all(None not in r for r in skills)
hero={'ROBIN':0,'DIANA':1,'MAXX':2,'0':0};hero_names=['검사(로빈)','거너(디아나)','헌터(맥스)']
attack={};v=None
for line in (ROOT/'Classes/Def/SkillDef.h').read_text(encoding='utf-8-sig').split('//여기서 크류스킬')[0].splitlines():
 line=re.sub(r'//.*','',line).strip().rstrip(',');m=re.fullmatch(r'([A-Z][A-Z0-9_]*)(?:\s*=\s*([A-Z0-9_]+))?',line)
 if not m:continue
 name,expr=m.groups()
 if name=='ATTACK_NORMAL':v=0
 if v is None:continue
 if expr is not None:
  if expr.isdigit():v=int(expr)
  elif expr in attack:v=attack[expr]
  else:v=None;continue
 else:v+=1
 attack[name]=v
curve_text=(ROOT/'Classes/Config/BalanceConfig.h').read_text(encoding='utf-8-sig').split('#define CREW_LEVEL_MUL_LIST',1)[1].split('\n\n',1)[0]
curves=[[int(x) for x in re.findall(r'\d+',s)] for s in re.findall(r'\{([^}]+)\}',curve_text)]
assert len(curves)==6 and all(len(x)==14 for x in curves)
cost_text=(ROOT/'Classes/Data/ItemData.cpp').read_text(encoding='utf-8-sig').split('upgradeCostCrew_builtin[][2 * 14] = {',1)[1].split('\n};',1)[0]
cost_text=re.sub(r'//[^\n]*','',cost_text)
costs=[[int(x) for x in re.findall(r'\d+',v)] for v in re.findall(r'\{([^}]+)\}',cost_text)]
assert len(costs)==6
costs=[v+[0]*(28-len(v)) for v in costs]
max_levels=[next((lv for lv in range(1,14) if v[lv*2:lv*2+2]==[0,0]),14) for v in costs]
effect_timing=table('combat-effect-timing.tsv');durations={v['effect']:int(v['duration']) for v in effect_timing}
bullet_text=(ROOT/'Classes/Data/SkillData.cpp').read_text(encoding='utf-8-sig').split('crewBulletAni_builtin[] = {',1)[1].split('\n};',1)[0]
bullet_meta={}
for line in bullet_text.splitlines():
 m=re.search(r'(CREWBULLETANI_\w+)\s*,\s*//(\d+)\s*(.*)',line)
 if m:bullet_meta[int(m[2])]={'animation':m[1],'label':m[3]}
rows=[];variants=[];issues=[];inputs=[]
for cr in crews:
 cid=int(cr['id']);t=trees[cid];star=int(t['star']);slot=1 if star<=2 else 2 if star<=4 else 3;en=by_enemy[cr['enemy_type']];ability=auth[cid];active=by_skill[cr['skill'+str(slot)]]
 row={'id':cid,'enum':cr['enum_name'],'name':en['label'],'owner_hero':int(t['hero']),'owner_name':hero_names[int(t['hero'])],'star':star,'role':t['role_name'],'trait':t['trait'],'ability_name':ability['ability'],'base_str':int(cr['str']),'active_slot':slot,'cooldown_turns':int(turns[cid]['interval_turns']),'potency_pct':int(turns[cid]['potency_pct']),'native_ability_seconds':float(turns[cid]['native_ability_seconds']),'authoring':ability,'raw_crew':cr,'raw_enemy':en,'variants':[]}
 for n in [1,2,3]:
  sk=by_skill[cr['skill'+str(n)]];kind=sk['kind'];nat=by_skill.get(sk['hero_skill']) if kind in ['HEROSKILL','SUMMONHERO'] else None
  caster=hero.get(sk['hero_type'],int(t['hero'])) if nat else -1
  if nat:
   icon={'atlas':'sIcon.png','index':int(nat['icon']),'cell':64};display=nat['label'];target='적 전열 1명; 실제 범위는 공격 종류/광역 판정에 따름'
  elif kind in ['CREWBULLET','CREWSUMMON']:
   icon={'atlas':'crewBullet.png','index':int(sk['bullet_icon']),'cell':64};display='독립 전투 표시명 없음';target='적 전열 1명; 연타/광역 동료는 증원에도 피해'
  else:
   summoned=by_enemy.get(sk['summon_enemy'],{})
   icon={'atlas':None,'index':None,'cell':None,'summon_enemy':sk['summon_enemy'],'summon_name':summoned.get('label',sk['summon_enemy']),'source_cmf':summoned.get('cmf'),'render_rule':'고정 아이콘 셀 대신 소환 NPC의 원본 CMF 포즈를 그림'};display='소환: '+summoned.get('label',sk['summon_enemy']);target='원본 소환 참조; 현재 모델의 소환 지속은 별도 확인'
  native_attack=attack.get(nat['attack_type'],-1) if nat else -1
  band={'slot':n,'star_band':['1~2','3~4','5~6'][n-1],'currently_active':n==slot,'id':int(sk['id']),'enum':sk['enum_name'],'raw_label':sk['label'],'kind':kind,'display_name':display,'caster_hero':caster,'caster_name':hero_names[caster] if caster>=0 else '동료 자체','native_skill':nat,'native_attack_number':native_attack,'icon':icon,'bullet':bullet_meta.get(int(sk['bullet_icon']),{}) if kind in ['CREWBULLET','CREWSUMMON'] else {},'raw':sk,'target_rule':target,'configured_hit_max':int(nat['hit_max']) if nat else int(sk['hit_max']),'contact_policy':'실제 네이티브 충돌. 설정 hit_max와 실제 타격 수는 다름; 유도탄은 최대 30발' if nat else '동료 1회 행동의 실제 타격 시점; 소환 후속 피해는 별도'}
  row['variants'].append(band)
  variants.append({'crew_id':cid,'crew_name':row['name'],'star':star,'slot':n,'currently_active':n==slot,'resolved_display_name':display,'caster':band['caster_name'],'native_skill_enum':nat['enum_name'] if nat else '',**sk})
  if n==slot:
   row['active']=band
   inputs.append([cid,star,collection_stars[cid],int(cr['str']),max(100,int(sk['dmg_pct'])),int(kind in ['HEROSKILL','SUMMONHERO']),int(kind=='HEROSKILL'),int(n==3 and kind in ['SUMMON','CREWSUMMON','SUMMONHERO']),caster,native_attack])
 if active['kind']=='HEROSKILL' and cid not in calls:issues.append({'crew':cid,'name':row['name'],'issue':'현재 영웅스킬 호출자이나 19명 영웅 호출 티어표에는 없음','native':row['active']['display_name']})
 if row['active']['native_skill']:
  native_id=int(row['active']['native_skill']['id']);expected=native_id//30
  if expected!=row['active']['caster_hero']:issues.append({'crew':cid,'name':row['name'],'issue':'호출 스킬의 소속 영웅과 실행 caster 설정이 다름','skill_hero':expected,'caster':row['active']['caster_hero']})
 rows.append(row)
 if collection_stars[cid]!=star:issues.append({'crew':cid,'name':row['name'],'issue':'전투 성급(MergeTrees)과 강화 계산 성급(itemStar)이 다름; 코드의 각 기준을 별도 보존','battle_star':star,'training_star':collection_stars[cid]})
for row in rows:
 row['training_star']=collection_stars[row['id']]
 row['max_training_level']=max_levels[row['training_star']-1]
 row['model_summon_turns']=durations['summon'] if row['star']>=5 and row['active']['kind'] in ['SUMMON','CREWSUMMON','SUMMONHERO'] else 0
 for b in row['variants']:
  summoned=by_enemy.get(b['raw']['summon_enemy'])
  b['object_details']={'raw_host':b['raw']['host_obj'],'raw_projectile':b['raw']['bullet_obj'],'raw_summon':b['raw']['summon_enemy'],'summon_enemy_id':int(summoned['id']) if summoned else None,'summon_enemy_name':summoned['label'] if summoned else None,'summon_cmf':summoned['cmf'] if summoned else None,'native_replay_owner':'ao[PLAYER]에 캐스터를 복사' if b['native_skill'] else '동료 자체 방출 위치','native_collision_target':'ao[ENEMY]; 실제 생존 좌석/광역 분배는 Run::step에서 처리'}
cpp='''#include "@MODEL@"
#include "@HERO@"
#include "@PROFILE@"
#include <cstdio>
#include <algorithm>
using namespace MergeRoulette;
struct Input{int id,star,trainingStar,base,pct,hero,heroKind,summon,caster,attack;};
Input in[]={@INPUTS@};
int curves[6][14]={@CURVES@};
int main(){
 puts("crew_id,training_level,weapon,trained_str,crew_power,hit_quote,dot_quote,dot_turns,heal_on_1000,guard_on_1000,inspire,expose,skip,half,area,piercing,status,cannon_bonus_pct,utility,profile_kind");
 for(auto d:in)for(int lv=1;lv<=14;++lv)for(int weapon:{20,100,1000}){
  const long long trained=std::max((long long)d.base+lv-1,((long long)d.base*curves[d.trainingStar-1][lv-1]+50)/100);
  Stats st;st.realVitals=true;st.weapon=weapon;auto& c=st.crew[d.id];
  c.power=std::max(10LL,std::min(trained,100000000LL))*d.pct/100;
  c.trait=(Trait)MergeTrees::Trait(d.id);c.heroSkill=d.hero!=0;c.casterHero=d.caster;c.summon=d.summon!=0;
  c.cannonSupportPct=BattleStrategy::engineer(d.id)?STRAT_CANNON_STAR_PCT:0;
  auto look=CombatSkill::profile(d.caster,d.attack);
  if(d.heroKind)c.power=HeroCallBalance::power(HeroCallBalance::base(trained,d.base,weapon,0),d.pct,d.star);
  if(d.hero&&look.utility())c.power=0;
  c.piercing=CombatElement::skillPierces(d.caster,d.attack);
  if(d.attack>=11)c.area=!look.utility()&&(look.kind==CombatSkill::Spread||look.kind==CombatSkill::Beam||look.kind==CombatSkill::Flame||look.kind==CombatSkill::Satellite);
  const auto a=AllyBalance::Profiles[d.id].action;
  c.element=a==AllyBalance::Action::Burn?CombatElement::Fire:a==AllyBalance::Action::Chill?CombatElement::Frost:a==AllyBalance::Action::Shock?CombatElement::Thunder:CombatElement::Physical;
  c.status=a==AllyBalance::Action::Poison?2:a==AllyBalance::Action::Chill?0:a==AllyBalance::Action::Shock?3:-1;
  if(CombatElement::skillStatus(d.caster,d.attack)>=0)c.status=CombatElement::skillStatus(d.caster,d.attack);
  if(d.hero)c.element=CombatElement::Physical;c.fire=c.element==CombatElement::Fire;
  Run r;r.choosing=false;r.setVitals(1000,0);r.lives=500;r.guard=500;r.monsterNpc=ENEMY_SNAIL;r.encounterRules=1;
  Block b;b.family=MergeTrees::Role(d.id);b.crew=d.id;b.level=d.star;b.x=b.y=0;r.board={b};
  Effects e;const auto shot=r.evaluate(b,st,e);const auto support=r.forecast(st);
  printf("%d,%d,%d,%lld,%lld,%lld,%lld,%d,%lld,%lld,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\\n",d.id,lv,weapon,trained,c.power,shot.damage,shot.dot,shot.dotTurns,support.healing,support.charge,e.inspire,e.expose,e.skip,e.half,shot.area||BattleStrategy::areaCrew(d.id),shot.piercing,shot.status,r.cannonSupport(st),d.hero&&look.utility(),(int)look.kind);
 }
}
'''
for key,value in {'MODEL':str(ROOT/'Classes/MergeRouletteModel.h'),'HERO':str(ROOT/'Classes/HeroCallBalance.h'),'PROFILE':str(ROOT/'Classes/CombatSkillPresentation.h')}.items():cpp=cpp.replace('@'+key+'@',value.replace('\\','/'))
cpp=cpp.replace('@INPUTS@',','.join('{'+','.join(map(str,x))+'}' for x in inputs)).replace('@CURVES@',','.join('{'+','.join(map(str,x))+'}' for x in curves))
(OUT/'reference-model.cpp').write_text(cpp,encoding='utf-8')
(OUT/'raw-catalog.json').write_text(json.dumps({'crews':rows,'all_skills':skills,'issues':issues,'curve_pct':curves},ensure_ascii=False,indent=2),encoding='utf-8')
writecsv(OUT/'all-192-crew-skills.csv',variants)
if not a.finish:
 print('Prepared 64 crews / 192 wrapper skills / model reference source; compile reference-model.cpp, then --finish.');raise SystemExit
quotes=list(csv.DictReader((OUT/'reference-powers.csv').open(encoding='utf-8-sig')));assert len(quotes)==64*14*3
quotes=[{k:int(v) for k,v in q.items()} for q in quotes];by_quote={(q['crew_id'],q['training_level'],q['weapon']):q for q in quotes}
summary=[];reverse=collections.defaultdict(list);profile_names=['Slash','Bolt','Spread','Rockets','Homing','Satellite','Beam','Flame','Orbit','Heal','Shield','Energy','Empower','Cleanse','Leech']
for row in rows:
 cid=row['id'];b=row['active'];raw=b['raw'];q=by_quote[cid,1,20];row['reference']=q;row['reference_by_weapon']={str(w):by_quote[cid,1,w] for w in [20,100,1000]}
 row['reference']['profile_name']=profile_names[q['profile_kind']]
 target='전열 적' + (' + 증원 광역' if q['area'] else '')
 if q['heal_on_1000']:target+=' / 아군 HP 회복'
 if q['guard_on_1000']:target+=' / 아군 보호막'
 if q['cannon_bonus_pct']:target+=' / 아군 대포 지원'
 if q['utility']:target='호출 영웅 유틸리티 '+profile_names[q['profile_kind']]+' / '+target
 row['actual_target_summary']=target
 obj=raw['bullet_obj'] if b['kind']=='CREWBULLET' else raw['summon_enemy'] if b['kind'] in ['SUMMON','CREWSUMMON'] else 'native '+b['native_skill']['attack_type'] if b['native_skill'] else raw['host_obj']
 row['object_summary']=obj
 s={'ID':cid,'동료':row['name'],'성급':row['star'],'소속영웅':row['owner_name'],'역할':row['role'],'특성':row['trait'],'기획능력명':row['ability_name'],'실제스킬표시명':b['display_name'],'스킬ID':b['id'],'스킬enum':b['enum'],'종류':b['kind'],'발동영웅':b['caster_name'],'아이콘':str(b['icon']),'원본STR':row['base_str'],'원본피해배율_pct':int(raw['dmg_pct']),'발동위력보정_pct':row['potency_pct'],'재사용_턴':row['cooldown_turns'],'기준_내부위력_Lv1_W20':q['crew_power'],'기준_직접피해_Lv1_W20':q['hit_quote'],'기준_직접피해_Lv1_W100':by_quote[cid,1,100]['hit_quote'],'기준_직접피해_Lv1_W1000':by_quote[cid,1,1000]['hit_quote'],'기준_지속피해':q['dot_quote'],'지속_턴':q['dot_turns'],'기준_HP1000회복':q['heal_on_1000'],'기준_보호막1000회복':q['guard_on_1000'],'표식_pct':q['expose'],'다음공격고무값':q['inspire'],'대포지원_pct':q['cannon_bonus_pct'],'광역':bool(q['area']),'관통':bool(q['piercing']),'상태ID':q['status'],'설정최대타격':b['configured_hit_max'],'타겟':target,'오브젝트':obj,'host_obj_원본':raw['host_obj'],'summon_enemy_원본':raw['summon_enemy'],'bullet_obj_원본':raw['bullet_obj'],'기획조건':row['authoring']['condition'],'기획단점':row['authoring']['drawback']}
 summary.append(s)
 row['model_element']='Physical' if b['kind'] in ['HEROSKILL','SUMMONHERO'] else {'Burn':'Fire','Chill':'Frost','Shock':'Thunder'}.get(row['authoring']['action'],'Physical')
 s['무기속성_기준']='Physical';s['현모델동료속성']=row['model_element']
 s['강화계산성급']=row['training_star'];s['강화최대Lv']=row['max_training_level'];s['현모델소환지속_턴']=row['model_summon_turns'];s['상태명']={-1:'없음',0:'둔화',1:'실명',2:'독',3:'기절',4:'저주'}[q['status']]
 for key in [('skill',b['display_name']),('object',obj),('icon',str(b['icon']))]:reverse[key].append(cid)
writecsv(OUT/'current-64.csv',summary);writecsv(OUT/'reference-powers-2688.csv',quotes)
for q in quotes:q['within_upgrade_cap']=q['training_level']<=max_levels[collection_stars[q['crew_id']]-1]
writecsv(OUT/'reference-powers-2688.csv',quotes)
reverse_rows=[{'분류':k[0],'값':k[1],'동료_ID':','.join(map(str,v)),'동료_이름':', '.join(rows[c]['name'] for c in v)} for k,v in reverse.items()];writecsv(OUT/'reverse-object-icon-skill.csv',reverse_rows)
(OUT/'catalog.json').write_text(json.dumps({'reference_scope':'Training Lv1, weapon20/100/1000, facility0, physical weapon; innate crew elements preserved, all heroes alive; one card, no preceding buffs. Raw quote before enemy guard/armor/element/status mitigation. Support reference maxHP/guard1000, current500. Not a real account damage promise. Levels beyond the actual upgrade cap are explicitly marked as guard-curve references.','crews':rows,'all_skills':skills,'issues':issues,'all_skill_variants':variants,'level_curves_pct':curves,'effect_timing':effect_timing},ensure_ascii=False,indent=2),encoding='utf-8')
import openpyxl
wb=openpyxl.Workbook();wb.remove(wb.active)
for name,data in [('현재64명',summary),('스킬192칸',variants),('레벨무기별견적2688',quotes),('스킬아이콘오브젝트역색인',reverse_rows),('원본스킬303',skills),('효과지속시간',effect_timing),('확인필요',issues)]:
 ws=wb.create_sheet(name)
 if not data:continue
 keys=list(dict.fromkeys(k for d in data for k in d));ws.append(keys)
 for d in data:ws.append([json.dumps(d.get(k,''),ensure_ascii=False) if isinstance(d.get(k), (dict,list)) else d.get(k,'') for k in keys])
 ws.freeze_panes='C2';ws.auto_filter.ref=ws.dimensions
 for col in ws.columns:ws.column_dimensions[col[0].column_letter].width=min(55,max(12,len(str(col[0].value))*2))
wb.save(OUT/'동료-스킬-상세데이터.xlsx')
def esc(v):return html.escape(str(v))
def icon(b):
 i=b['icon']
 if not i['atlas']:return '<span>소환체 원본 그림</span>'
 n=i['index'];return f'<span class="icon" style="background-image:url(../../Resources/res/{i["atlas"]});background-position:-{n%16*64}px -{n//16*64}px" title="{esc(i)}"></span>'
parts=['<!doctype html><html lang="ko"><meta charset="utf-8"><title>동료 스킬 상세 64명</title><style>body{font:15px system-ui;background:#101820;color:#eee;margin:24px}a{color:#83dfff}input{font:inherit;padding:12px;width:min(600px,90%)}article{border:1px solid #47545d;padding:16px;margin:14px 0}.icon{display:inline-block;width:64px;height:64px;image-rendering:pixelated;vertical-align:middle}table{border-collapse:collapse;width:100%}td,th{border:1px solid #44505a;padding:7px;text-align:left}pre{white-space:pre-wrap;overflow-wrap:anywhere}small{color:#b5c5d2}</style><h1>현재 동료 64명 · 스킬 192칸 상세 데이터</h1><p>실제 현재 성급에서 사용하는 칸을 먼저 표시합니다. 능력 설명명과 실제 호출 스킬명은 구분합니다. 아이콘은 게임의 원본 아틀라스입니다.</p><p><b>기준 견적:</b> 강화 Lv1, 무기 공격20, 시설0, 무속성, 모든 영웅 생존. 적 방어·방벽·속성·상태 보정 전의 단일 카드 모델 값입니다. 회복/방어막은 최대1000·현재500 기준이며 실제 계정 피해를 확정한 수치가 아닙니다. 2688개 견적은 별도 시트에 있습니다.</p><p>같은 동료ID는 재사용 간격을 공유합니다. 원본 초 단위 쿨다운과 현재 일반 전투의 턴 간격은 다릅니다. hit_max는 실제 충돌 횟수가 아닙니다. 영웅 스킬 투사체는 애니메이션 이벤트로 생성되어 raw bullet_obj=0이어도 투사체가 생길 수 있습니다.</p><p><a href="동료-스킬-상세데이터.xlsx">엑셀 전체 데이터</a> / <a href="catalog.json">전체 JSON</a> / <a href="current-64.csv">현재64명 CSV</a> / <a href="all-192-crew-skills.csv">192개 스킬칸 CSV</a> / <a href="reverse-object-icon-skill.csv">스킬·아이콘·오브젝트 역색인</a></p><input id="q" placeholder="동료·스킬·아이콘·오브젝트 검색" oninput="document.querySelectorAll(\'article\').forEach(e=>e.hidden=!e.textContent.toLowerCase().includes(this.value.toLowerCase()))">']
parts[0]=parts[0].replace('시설0, 무속성','시설0, 무기 무속성(동료 고유 속성 유지)')
if issues:parts.append('<details><summary>데이터 확인 필요 '+str(len(issues))+'건: 전투/강화 성급 차이 및 호출 영웅 설정</summary><pre>'+esc(json.dumps(issues,ensure_ascii=False,indent=2))+'</pre></details>')
for row,s in zip(rows,summary):
 b=row['active'];q=row['reference'];parts.append(f'<article><h2>{row["id"]:02d} · {esc(row["name"])} · ★{row["star"]}</h2>'+icon(b)+f' <b>{esc(b["display_name"])}</b> / {esc(b["kind"])}<p>능력 설명명: {esc(row["ability_name"])} · 소속 {esc(row["owner_name"])} · 실제 발동 {esc(b["caster_name"])} · {esc(row["role"])} / {esc(row["trait"])}</p><table>')
 for k,v in s.items():parts.append('<tr><th>'+esc(k)+'</th><td>'+esc(v)+'</td></tr>')
 parts.append('</table><details><summary>3개 스킬 칸 · 원본 데이터 · 조건/시너지 · 기준 모델값</summary><pre>'+esc(json.dumps(row,ensure_ascii=False,indent=2))+'</pre></details></article>')
parts.append('<h2>위력 계산 근거</h2><p>GetCrewPower → detailCrewStats → Run::evaluate → 실제 적별 피해 처리 순서입니다. 영웅 호출은 HeroCallBalance, 일반 동료는 STR·성급 CrewMul·특성 보정·CrewSkillTurns 위력보정을 거칩니다. 모델의 현재 CrewMul=1.5^(성급−1)와 영웅 호출 보정의 2^(성급−1)는 서로 다르므로 실제 결과를 일률적인 2.5배 성장으로 표기하지 않습니다. 기획 조건과 시너지는 원본 데이터이며 현재 일반전투가 그 모든 기획 조건을 그대로 집행한다고 가정하지 않습니다.</p></html>')
(OUT/'index.html').write_text('\n'.join(parts),encoding='utf-8')
md=['# 동료별 현재 스킬 목록','상세 원본·아이콘·192개 스킬칸·2688개 기준 견적은 index.html / 엑셀 / JSON 참조.','|ID|동료|★|실제 스킬 표시명|기준 피해 W20|간격(턴)|대상 / 오브젝트|','|---:|---|---:|---|---:|---:|---|']
for r in rows:md.append(f'|{r["id"]}|{r["name"]}|{r["star"]}|{r["active"]["display_name"]}|{r["reference"]["hit_quote"]}|{r["cooldown_turns"]}|{r["actual_target_summary"]} / {r["object_summary"]}|')
(OUT/'목록.md').write_text('\n'.join(md)+'\n',encoding='utf-8')
paths=['content/crew.tsv','content/skill.tsv','content/enemy.tsv','content/merge_tree.tsv','content/crew-skill-turns.tsv','content/hero_allies_balance.tsv','content/crew_skill_loadout.tsv','content/combat-effect-timing.tsv','content/item_star.tsv','Resources/data/content.pack','Classes/MergeRouletteModel.h','Classes/HeroCallBalance.h','Classes/BoardModel.h','Classes/Func_MergeRoulette.cpp','Classes/Func_Item.cpp','Classes/Func_Graphics.cpp','Classes/Config/BalanceConfig.h','Classes/Config/BalanceGenerated.h','Classes/Data/ItemData.cpp','Classes/Data/AllyBalanceData.h','Classes/Data/CrewSkillTurns.h','Classes/Data/CrewHeroCallTiers.h','Classes/Data/CombatEffectTiming.h','Classes/CombatSkillPresentation.h','Classes/CombatElementRules.h','Resources/res/sIcon.png','Resources/res/crewBullet.png']
(OUT/'source-hashes.json').write_text(json.dumps({n:hashlib.sha256((ROOT/n).read_bytes()).hexdigest() for n in paths},indent=2))
print('PASS detailed 64-crew catalog, 192 skill slots, 2688 model quotes, live-atlas icons, reverse index, XLSX/JSON/CSV/HTML; issues:',len(issues))
