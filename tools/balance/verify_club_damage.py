"""Observe club versus two-star sword in real native playback, isolated overlay."""
from pathlib import Path
import hashlib,json,os,subprocess,time
import html

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/club-damage-20261224'
OUT.mkdir(parents=True,exist_ok=True)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
baseline={p.relative_to(ROOT).as_posix():sha(p) for p in (ROOT/'Classes').rglob('*') if p.is_file()}
(OUT/'source-baseline.json').write_text(json.dumps({'files':baseline},indent=2))
source=(ROOT/'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8-sig')
fixture=(ROOT/'tools/balance/club_damage_probe.inc').read_text(encoding='utf-8')
needle='void reviewStep(const Layout& l) {'
assert source.count(needle)==1
source=source.replace(needle,fixture+'\n'+needle+'\n    if(review&&getenv("CS_CLUB_DAMAGE_REVIEW")){clubDamageReview();return;}')
overlay=OUT/'Func_MergeRoulette.probe.cpp';overlay.write_text(source,encoding='utf-8')
props=OUT/'overlay.props'
props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup><ClCompile Remove="..\\Classes\\Func_MergeRoulette.cpp"/><ClCompile Include="'+overlay.as_posix()+'"/></ItemGroup></Project>')
name='cs-club-damage-20261224'
cmd=['C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe','proj.win32/cs.vcxproj','/p:Configuration=Debug','/p:Platform=Win32','/p:BuildProjectReferences=false','/p:PreviewTargetName='+name,'/p:PreviewIntDir=Debug.club-damage/','/p:ForceImportBeforeCppTargets='+str(props),'/m:2','/v:minimal','/nologo']
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))};env['PYTHONIOENCODING']='utf8'
with (OUT/'build.log').open('w',encoding='utf-8') as log:subprocess.run(cmd,cwd=ROOT,env=env,stdout=log,stderr=subprocess.STDOUT,check=True)
print('Native probe built',flush=True)
exe=ROOT/'proj.win32/Debug.win32'/(name+'.exe')
dest=OUT/'native-1408';account=dest/'account';account.mkdir(parents=True,exist_ok=True)
if (dest/'checks.log').exists():
 (dest/'checks-first-four.log').write_bytes((dest/'checks.log').read_bytes())
 (dest/'checks.log').write_text('')
env.update(CS_MERGE_REVIEW='1',CS_CLUB_DAMAGE_REVIEW='1',CS_CONTACT_SHARE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='1408',CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_QA_NET_POINTER_BOOT='1',CS_HIDE_DEBUG='1',ALSOFT_DRIVERS='null')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (dest/'native.log').open('w',encoding='utf8') as log:
 proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+240
  while time.monotonic()<deadline:
   trace=(dest/'checks.log').read_text(encoding='utf8') if (dest/'checks.log').exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace)
   if 'DONE club damage review' in trace:break
   if proc.poll() is not None:raise RuntimeError('Native exit '+str(proc.returncode))
   time.sleep(.2)
  else:raise TimeoutError(trace)
  time.sleep(.5)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
assert all(sha(ROOT/p)==v for p,v in baseline.items()),'Production source changed'
rows=[]
for line in trace.splitlines():
 if not line.startswith('CLUB_PROBE CONTACT '):continue
 row={k:int(v) for k,v in (part.split('=') for part in line.split()[2:])}
 if row['raw']>0:
  assert row['removed']==row['planned']==row['number']
  assert row['contact']==row['contacts']==row['hits']==1
  row['capture']=f"case-{row['case']}-action-{row['action']}-contact-1.png"
  rows.append(row)
expected=[{1:87,2:130},{1:87,2:130},{1:64,2:96},{1:64,2:96},{1:87,2:53},{1:10,2:130}]
for case,values in enumerate(expected):
 assert {r['star']:r['removed'] for r in rows if r['case']==case}==values
(OUT/'results.json').write_text(json.dumps({'passed':True,'native_size':[640,1408],'cases':6,'weapon_contacts':rows},indent=2))
table=''.join(f"<tr><td>{r['case']}</td><td>★{r['star']}</td><td>{r['attack']}</td><td>{r['raw']}</td><td>{r['before']}</td><td>{r['hp']}</td><td>{r['removed']}</td><td>{r['number']}</td><td><a href='native-1408/{r['capture']}'>네이티브 화면</a></td></tr>" for r in rows)
page="""<!doctype html><meta charset='utf-8'><title>몽둥이 피해 네이티브 확인</title><style>body{font:17px system-ui;max-width:1100px;margin:40px auto;background:#12202e;color:#edf5ff}td,th{padding:10px;border-bottom:1px solid #456}a{color:#70dcff}img{width:310px;max-width:45%}</style><h1>몽둥이와 ★2 검 실제 피해 비교</h1><p>640×1408 네이티브 실행, 생산 소스 변경 없는 격리 QA. 공격력 87에서는 몽둥이 87, ★2 검 130. HP가 140 남았을 때 몽둥이가 먼저 87을 깎으면 검은 남은 53만 제거하고 53으로 표시된다.</p><p>case 0/1: 충분한 HP, 공격력 87, 순서 반전. case 2/3: 장갑·방어구 포함, 네이티브 공격력 재계산, 순서 반전. case 4/5: 사진의 HP 140/324와 공격력 87, 순서 반전. 동료 공격은 제외해 두 무기의 피해를 분리했다. 실제 사용자 계정의 해당 순간을 녹화한 자료는 아니다.</p><table><tr><th>case</th><th>무기</th><th>공격력</th><th>기본 피해</th><th>HP 전</th><th>HP 후</th><th>실제 피해</th><th>표시</th><th>증거</th></tr>"""+table+"</table><p><a href='native-1408/checks.log'>전체 네이티브 기록</a> · <a href='results.json'>검증 결과</a></p><h2>HP 140: 몽둥이 → 검</h2><img src='native-1408/case-4-action-0-contact-1.png'><img src='native-1408/case-4-action-1-contact-1.png'>"
(OUT/'index.html').write_text(page,encoding='utf8')
(OUT/'tested-build.json').write_text(json.dumps({'exe_sha256':sha(exe),'sources_unchanged':True,'native_size':[640,1408]},indent=2))
print(trace,flush=True)
