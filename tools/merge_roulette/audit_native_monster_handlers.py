"""Trace native bindings and persistent child controllers, never infer attacks from ap[] alone."""
import csv,json,re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/native-monster-handlers-20261216';OUT.mkdir(parents=True,exist_ok=True)
def clean(text):
 return re.sub(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',lambda m:''.join('\n' if c=='\n' else ' ' for c in m[0]),text)
def endbrace(s,start):
 depth=1;i=start+1
 while depth and i<len(s):
  if s[i]=='{':depth+=1
  elif s[i]=='}':depth-=1
  i+=1
 assert depth==0
 return i
functions={}
for name in ('Func_Movement.cpp','Func_Map.cpp','Func_Object.cpp'):
 path=ROOT/'Classes'/name;raw=path.read_text(encoding='utf-8-sig');s=clean(raw)
 for m in re.finditer(r'(?m)^(?:static\s+)?(?:void|int|bool|float|long(?:\s+long)?|OBJECT\s*\*)\s+(\w+)\s*\([^;{}]*?\)\s*\{',s):
  start=m.end()-1;end=endbrace(s,start)
  functions[m[1]]=dict(name=m[1],file=str(path.relative_to(ROOT)),line=raw[:m.start()].count('\n')+1,body=s[start+1:end-1],raw=raw[m.start():end])
def switches(code,field):
 result=[]
 for m in re.finditer(r'switch\s*\(\s*pObj->'+field+r'\s*\)\s*\{',code):
  start=m.end()-1;end=endbrace(code,start);depth=1;labels=[]
  for t in re.finditer(r'[{}]|case\s+(\w+)\s*:|default\s*:',code[start+1:end-1]):
   token=t[0]
   if token=='{':depth+=1
   elif token=='}':depth-=1
   elif depth==1:labels.append((t[1] or 'default',start+1+t.start(),start+1+t.end()))
  groups={};pending=[]
  for i,(label,a,b) in enumerate(labels):
   pending.append(label);tail=labels[i+1][1] if i+1<len(labels) else end-1;body=code[b:tail].strip()
   if body:
    for key in pending:groups[key]=body
    pending=[]
  result.append((m.start(),end,groups))
 return result
def specialize(code,enum,cmf):
 for field,value in [('type',enum),('cmf',cmf)]:
  for a,b,groups in reversed(switches(code,field)):code=code[:a]+groups.get(value,groups.get('default',''))+code[b:]
 return code
dispatch={}
for _,_,groups in switches(functions['MoveObj']['body'],'moveHandler'):
 for handler,body in groups.items():dispatch[handler]=list(dict.fromkeys(n for n in re.findall(r'\b(\w+)\s*\(',body) if n in functions and n!='MoveObj'))
enemy_groups={}
for _,_,g in switches(functions['SetEnemy']['body'],'type'):enemy_groups.update(g)
rows=list(csv.DictReader((s for s in (ROOT/'content/enemy.tsv').read_text(encoding='utf-8-sig').splitlines() if not s.startswith('#')),delimiter='\t'))
known={
 'ENEMY_FOGRA':dict(children='위성 2개',functions=['FograMove','FograSubMove'],lifecycle='SetEnemy에서 memcpy 생성, mom으로 부모 연결; 소멸성 탄환과 별개로 계속 공전. 공전 반경 95*_2X*zoom, 각속도 호출당 5/8도. 원본 발사 진입은 mainFrame>=720 && Random(100)>95, 공격 상태는 frame>=5에서 기본 상태로 복귀.',attacks=['본체 레이저','본체 방사탄','위성 3방향 발사'],idle_damage='위성 기본 공전에는 공격 판정 없음; 공격 상태가 생성한 탄환에만 판정'),
 'ENEMY_BAHAMUT':dict(children='목 3개 + 머리 1개',functions=['BahamutReady','BahamutBodyMove','BahamutNeckMove','BahamutHeadMove'],lifecycle='BahamutReady가 생성하고 부모/목 연결을 유지',attacks=['머리 화염','머리 탄환','머리 물리 공격'],idle_damage='목의 추종 동작 자체를 별도 공격으로 세지 않음'),
 'ENEMY_CASTLE_BOSS1':dict(children='팔 4개',functions=['DebrionBodyMove','DebrionArmMove'],lifecycle='SetEnemy가 4개 팔을 별도 OBJECT로 생성, 상/하 및 좌/우 별도 상태',attacks=['본체 폭탄','본체 탄환','상단 팔 이동/탄환','하단 팔 이동/탄환'],idle_damage='팔 기본/이동/사망 상태와 발사 상태를 구분해야 함'),
 'ENEMY_CASTLE_BOSS4':dict(children='손 2개',functions=['HandMove'],lifecycle='SetEnemy가 HANDMOVE 손을 생성, mom 및 서로의 tileX1 연결 유지',attacks=['손 내려찍기/공격','손 붙잡기 계열'],idle_damage='HAND_NEUTRAL/RETURN 추종을 공격으로 처리하면 안 됨'),
 'ENEMY_CASTLE_BOSS3':dict(children='상/하 껍질 2개 + 생성 벌레',functions=['FollowMomMove','EnemyMove_AddObj'],lifecycle='SetEnemy에서 FOLLOWMOMMOVE 껍질 생성; 별도 벌레 생성 경로도 존재',attacks=['본체 원본 공격표','생성 벌레/폭탄/가시 경로'],idle_damage='껍질 표시/추종은 공격 패턴과 분리'),
 'ENEMY_MACHINE':dict(children='매니저/모서리 장치/공격체',functions=['MachineManagerMove','MachineMove','MachineBossMove'],lifecycle='SetEnemy의 슬롯별 override와 매니저 생성 경로를 함께 봐야 함',attacks=['각 이동 함수의 레이저/이동 공격 상태를 개별 검토'],idle_damage='표의 ENEMYMOVE/THUNDERBOSS_ATTACK 1개로 실제 동작 전체를 설명할 수 없음'),
 'ENEMY_SHIP':dict(children='본체 + 개별 포대',functions=['ShipMainMove','ShipSubMove','RegenMove'],lifecycle='SetEnemy의 주석 처리된 경로와 RegenMove의 실제 생성 경로를 구분',attacks=['포대 포격','본체 레이저/가이드/약점 단계'],idle_damage='현재 지역 편성 미사용; 표의 중립 대체로 공격 없음이라고 단정할 수 없음'),
 'ENEMY_DARKDRAGON':dict(children='연결된 몸통/추종 부위',functions=['MobiusMove'],lifecycle='MobiusMove가 연결 오브젝트의 위치/존재를 제어',attacks=['이동 컨트롤러/추종 부위 접촉을 실제 상태별 확인'],idle_damage='상시 추종과 활성 공격 상태를 구분'),
}
report=[]
for row in rows:
 if not 3<=int(row['id'])<=53:continue
 enum=row['enum_name'];setup=enemy_groups.get(enum,'');parent=list(dict.fromkeys(re.findall(r'pObj->moveHandler\s*=\s*(\w+)',setup))) or [row['move_handler']]
 child=list(dict.fromkeys(re.findall(r'ao\[[^\]]+\]\.moveHandler\s*=\s*(\w+)',setup)))
 queue=[f for h in parent+child for f in dispatch.get(h,[])]+[f for f in re.findall(r'\b(\w+)\s*\(',setup) if f in functions]
 queue+=known.get(enum,{}).get('functions',[]);seen=set();traced=[]
 while queue:
  name=queue.pop(0)
  if name in seen or name not in functions or name in ('MoveObj','SetEnemy','SetNpc','AddObject','SaveGame') or (name.startswith('Player') and name!='PlayerHandMove'):continue
  seen.add(name);f=functions[name];body=specialize(f['body'],enum,row['cmf'])
  calls=list(dict.fromkeys(n for n in re.findall(r'\b(\w+)\s*\(',body) if n in functions))
  spawned=list(dict.fromkeys(re.findall(r'ADDOBJ_[A-Z0-9_]+',body)))
  handlers=list(dict.fromkeys(re.findall(r'(?:->|\.)moveHandler\s*=\s*([A-Z][A-Z0-9_]+)',body)))
  states=list(dict.fromkeys(re.findall(r'case\s+([A-Z][A-Z0-9_]+)\s*:',body)))
  traced.append(dict(function=name,file=f['file'],line=f['line'],states=states,spawn_ids=spawned,assigned_handlers=handlers,calls=calls))
  if name!='PlayerHandMove':queue += calls+[n for h in handlers for n in dispatch.get(h,[])]
 helper_parent=[];helper_child=[]
 for helper in re.findall(r'\b(\w+)\s*\(',setup):
  if helper not in functions or helper in ('MoveObj','InitMotion','SetEnemy'):continue
  code=functions[helper]['body'];helper_parent+=re.findall(r'pObj->moveHandler\s*=\s*([A-Z][A-Z0-9_]+)',code)
  for rhs in re.findall(r'ao\[[^\]]+\]\.moveHandler\s*=\s*([^;]+);',code):helper_child+=re.findall(r'\b[A-Z][A-Z0-9_]*MOVE\b',rhs)
 report.append(dict(id=int(row['id']),name=row['label'],enum=enum,table_handler=row['move_handler'],setup_parent_handlers=parent,setup_child_handlers=child,setup_helper_parent_handlers=list(dict.fromkeys(helper_parent)),setup_helper_child_handlers=list(dict.fromkeys(helper_child)),setup_clone=('memcpy' in setup),native_functions=traced,manual_review=known.get(enum)))
data=dict(scope='Static source connection trace, comments/strings excluded and type switches specialized. Function reachability and state candidates are NOT an automatic count of actual attacks. Shared if-branches/CMF motion events still require manual and native replay review.',rows=report,handler_dispatch=dispatch)
(OUT/'connections.json').write_text(json.dumps(data,ensure_ascii=False,indent=2),encoding='utf-8')
lines=['# 몬스터 연결 함수와 지속 보조 오브젝트 조사','', '공격표 수를 최종 패턴 수로 사용하지 않는다. `enemyData → SetEnemy/재생성 override → MoveObj dispatch → 본체 함수 → 지속 자식 함수 → 발사체` 순서로 추적한다. 아래 결과는 코드 연결 조사이며 모든 동작의 구현/검증 완료 보고가 아니다.','', '| ID | 몬스터 | 표 handler | 초기화 후 부모 handler | 초기화 지속 자식 handler |','|---:|---|---|---|---|']
for r in report:lines.append(f"|{r['id']}|{r['name']}|{r['table_handler']}|{' / '.join(r['setup_parent_handlers']+r['setup_helper_parent_handlers'])}|{' / '.join(r['setup_child_handlers']+r['setup_helper_child_handlers']) or '직접 지정 없음; 이동 함수 내 생성 별도 확인'}|")
lines+=['','## 지속 오브젝트 우선 검토','']
for r in report:
 if not r['manual_review']:continue
 k=r['manual_review'];lines += [f"### {r['name']} — {r['enum']}",'',f"- 구성: {k['children']}",f"- 생명주기: {k['lifecycle']}",f"- 공격 후보: {' / '.join(k['attacks'])}",f"- 판정 원칙: {k['idle_damage']}"]
 for f in r['native_functions']:
  if f['function'] in k['functions']:lines.append(f"- [{f['function']}](/C:/Users/polyp/Desktop/CP/cs/{f['file']}:{f['line']}): 상태 `{', '.join(f['states'])}`; 생성 `{', '.join(f['spawn_ids']) or '직접 AddObject 없음'}`.")
 lines.append('')
lines+=['## 제한과 다음 검증','', '- 단순 탄환은 자신의 수명/충돌 뒤 소멸하고, 위성/손/목/포대/껍질 같은 지속 객체는 별도 상태 머신을 갖는다. 후자의 기본 상태는 무공격이며 공격 상태에서만 생성/활성화한 판정을 써야 한다.', '- `SetEnemy`에 없다는 이유만으로 자식 없음으로 판정하지 않는다. 이동 함수 내부 생성, `RegenMove`, `BahamutReady`, CMF 모션 이벤트와 `AddObject` 정의도 확인한다.', '- 여러 중립/이동/복귀 상태를 공격 패턴으로 각각 세지 않는다. 하나의 준비→공격→회복 경로를 묶고, 지속 자식이 독립적으로 발사/돌진하면 그 경로도 턴 패턴으로 등록한다.', '- 원본 방/타일/전역 ao[] 컨트롤러를 아레나에서 무작정 실행하지 않는다. 실제 생성·이동·발사 조건을 지역 전투 좌표로 옮기고, 동일한 화면 경로/충돌/HP 감소로 검증한다.','']
dest=ROOT/'docs/몬스터_연결함수_지속오브젝트_조사_20261216.md';dest.write_text('\n'.join(lines),encoding='utf-8')
print(json.dumps(dict(species=len(report),dispatch_handlers=len(dispatch),persistent_review=list(known),report=str(dest.relative_to(ROOT))),ensure_ascii=False))
