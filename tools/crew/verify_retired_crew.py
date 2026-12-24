"""Verify complete retirement without changing ownership, balance or other UI."""
from pathlib import Path
import json,hashlib,re,csv,sys,contextlib,io,argparse
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/crew-art-rollback-20261223'
sys.path.insert(0,str(ROOT/'tools/swords'));from build_sword_poses import array
sys.path.insert(0,str(ROOT/'tools/build'));import check_release_scope
sys.path.insert(0,str(ROOT/'tools/content'));from make_manifest import fnv1a64
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def rows(p,key):return {r[key]:r for r in csv.DictReader((l for l in p.read_text(encoding='utf-8-sig').splitlines() if not l.startswith('#')),delimiter='\t')}
def main():
    parser=argparse.ArgumentParser();parser.add_argument('--report-only',action='store_true',help='Record successful rollback checks without approving a release when unrelated source changes block the scope gate');args=parser.parse_args()
    plan=json.loads((OUT/'plan.json').read_text());backup=Path(plan['backup']);before=backup/'pre-rollback';native=OUT/'original-native';mapping=json.loads((OUT/'replacement-mapping.json').read_text(encoding='utf-8'))
    for n in ['Classes/Cmf.h','Classes/Def/CmfDef.h','Classes/Text.h','Classes/Data/CmfBlob.cpp','Classes/Data/CmfBlob.h','Classes/Data/CmfData.cpp','Classes/Data/CmfData.h','Classes/Data/EnemyData.cpp']:
        assert (ROOT/n).read_bytes()==(native/n).read_bytes(),n
    for family in ['cmfOff','cmfMotionImg','cmfMotionImgCnt','cmfMotionImgSize','cmfCrashSize','cmfMoveInfo']:assert len(array((ROOT/'Classes/Data/CmfBlob.cpp').read_text(encoding='utf-8-sig'),family+'Slot'))==429
    source=(backup/'tree/output/crew-cmf429-20261222/source-baseline.json');original=json.loads(source.read_text())['files'];sprites={n:h for n,h in original.items() if re.fullmatch(r'Resources/res/c\d+\.png',n)}
    assert sprites and all(sha(ROOT/n)==h for n,h in sprites.items()),'Original atlas pixels changed'
    for p in (ROOT/'Classes').rglob('*'):
        if p.suffix not in {'.h','.inc','.cpp'}:continue
        t=p.read_text(encoding='utf-8-sig',errors='replace');assert not re.search(r'CrewArtPreview|LegendCrewArtPreview|CrewMenuPreviewEnabled|CrewMenuAccessible|CMF_NPC_IRON_VANGUARD|CMF_CREW_|CMF_LEGEND_',t),str(p)
    for path,key,fields,ids in [('content/enemy.tsv','id',{'label','cmf','add_hp'},{str(e['npc']) for e in mapping}),('content/merge_tree.tsv','crew',{'title'},{str(e['crew']) for e in mapping}),('content/hero_allies_balance.tsv','id',{'ability'},{str(i) for i in [6,17,22,61,47,41]})]:
        old=rows(before/path,key);now=rows(ROOT/path,key);assert old.keys()==now.keys()
        for k in old:assert {f for f in old[k] if old[k][f]!=now[k][f]} <= (fields if k in ids else set()),(path,k)
    old=rows(native/'content/enemy.tsv','id');now=rows(ROOT/'content/enemy.tsv','id')
    for e in mapping:
        for field in ['label','cmf','add_hp']:assert old[str(e['npc'])][field]==now[str(e['npc'])][field]
    strip=lambda s:re.sub(r'"(?:\\.|[^"\\])*"','""',s)
    assert strip((before/'Classes/Data/AllyBalanceData.h').read_text(encoding='utf-8-sig'))==strip((ROOT/'Classes/Data/AllyBalanceData.h').read_text(encoding='utf-8-sig'))
    old=json.loads((before/'content/runtime-assets.json').read_text());now=json.loads((ROOT/'content/runtime-assets.json').read_text());retired={f'res/c{i}.png' for i in range(429,446)};expected=dict(old);expected['assets']=[a for a in old['assets'] if a['target'] not in retired];assert now==expected
    for i in range(429,446):
        for n in [f'Classes/Cmf/c{i}.h',f'Resources/res/c{i}.png',f'asset_library/production/c{i}.png',f'proj.win32/Debug.win32/Resources/res/c{i}.png']:assert not (ROOT/n).exists(),n
    for path in plan['authoring_roots']:assert not Path(path).exists(),path
    for n,h in {**plan['files_to_retire'],**plan.get('additional_retired_encodings',{})}.items():assert sha(backup/'tree'/n)==h and not (ROOT/n).exists(),n
    baseline=json.loads((OUT/'source-baseline.json').read_text())['files']
    protected=['Classes/AccountUpgradePresentation.inc','Classes/Func_Graphics.cpp','Classes/PortraitGameUi.inc','Classes/ResourceHeaderLayout.h']
    for n in protected:assert sha(ROOT/n)==baseline[n],n
    n='Classes/MergeCastleLobbyRebuild.inc';assert (ROOT/n).read_text(encoding='utf-8-sig')==(before/n).read_text(encoding='utf-8-sig').replace('CrewMenuAccessible()','CrewFeatureUnlocked()')
    manifest={line.split('\t')[0]:line.split('\t')[1:] for line in (ROOT/'Resources/manifest.tsv').read_text().splitlines()};payload=(ROOT/'Resources/data/content.pack').read_bytes();assert manifest['data/content.pack']==[str(len(payload)),f'{fnv1a64(payload):016x}'];assert not retired&manifest.keys()
    for height in [850,1408]:
        s=json.loads((OUT/f'native-{height}/summary.json').read_text());assert s['passed'] and s['original_crews']==9 and s['captures']==10
    frozen=ROOT/'proj.win32/Debug.win32/cs-crew-restored-20261223.frozen.exe';assert sha(frozen)==sha(ROOT/'proj.win32/Debug.win32/cs.exe')
    sys.argv=['check_release_scope.py','--baseline',str(OUT/'source-baseline.json')]
    for n in plan['allowed_runtime_files']:sys.argv+=['--allow',n]
    log=io.StringIO();scope_passed=True;scope_error=''
    try:
        with contextlib.redirect_stdout(log):check_release_scope.main()
    except SystemExit as error:
        scope_passed=False;scope_error=str(error)
    (OUT/'release-scope.txt').write_text(log.getvalue()+scope_error);print(log.getvalue()+scope_error)
    if not scope_passed and not args.report_only:raise SystemExit('Rollback-specific checks passed; release scope blocked by separate changes. Baseline/allowances unchanged. Use --report-only solely to record the completed rollback evidence.')
    proof={'rollback_passed':True,'release_scope_passed':scope_passed,'release_approved':scope_passed and not args.report_only,'report_only':args.report_only,'original_cmfs':429,'retired_cmfs':list(range(429,446)),'restored_existing_crews':9,'original_atlases_unchanged':len(sprites),'retired_project_files_verified':len(plan['files_to_retire'])+len(plan.get('additional_retired_encodings',{})),'approved_runtime_assets':len(now['assets']),'native_captures':20,'original_gate_restored':True,'unrelated_ui_preserved':True,'balance_and_ownership_ids_unchanged':True,'backup':str(backup)};(OUT/'verification.json').write_text(json.dumps(proof,indent=2));print(json.dumps(proof,indent=2))
    readme='''# 추가 캐릭터 작업 백업

사용자 요청에 따라 추가 17종(CMF429–445)의 원화·시안·프롬프트·모델·비교 빌드·제작 도구를 활성 프로젝트에서 분리한 백업입니다. 삭제하지 않고 원래 경로 구조로 보관했습니다.

- `tree/content/`: 최초 콘셉트부터 최종 팔레트 시도까지 원화와 모델
- `tree/asset_library/work/`: 생성 원본, 추출 팔레트, SD/색조 시안과 프롬프트
- `tree/output/`: 비교 화면, 테스트 기록과 이전 단계 원본
- `tree/tools/crew/`, 루트 미리보기 스크립트: 해당 시안의 제작·설치·비교 도구
- `tree/proj.win32/Debug.win32/`: 해당 작업의 이전 실험 빌드
- `pre-rollback/`: 롤백 직전 코드·데이터·실행 파일
- `manifest.json`, `source-baseline.json`: 보관 파일 해시와 롤백 직전 기준선

활성 소스는 원래 CMF 429개 및 기존 동료 외형·이름으로 복원했습니다. 새 CMF/텍스처/미리보기/임시 메뉴 해제 코드는 제거했습니다. 다른 UI 작업, 동료 ID·성급·능력 수치와 실제 계정·저장 데이터는 유지했습니다. 새 원화 작업을 다시 적용하는 용도가 아니라 보관용입니다.
''';(backup/'README.md').write_text(readme,encoding='utf-8')
    html='''<!doctype html><meta charset="utf-8"><title>추가 캐릭터 롤백 확인</title><style>body{font:16px system-ui;background:#17232e;color:#eef3f6;max-width:1100px;margin:auto;padding:24px}p{line-height:1.7}img{max-width:100%;width:320px;image-rendering:pixelated}a{color:#a8dfff}</style><h1>추가 캐릭터 백업·소스 롤백</h1><p>추가 17종과 9종의 교체를 제거하고 원래 429개 CMF 및 기존 동료 이름·외형으로 복원했습니다. 임시 메뉴 해제·아트 미리보기도 제거했습니다. 다른 UI 변경과 능력 수치·소유 ID·실제 저장 데이터는 유지했습니다.</p>'''
    html+=f'<p><a href="../../backup/{backup.name}/README.md">전체 백업 안내</a> · <a href="verification.json">검증 결과</a> · <a href="release-scope.txt">정확한 변경 범위 검사</a></p>'
    if not scope_passed:html+='<p>캐릭터 롤백 전용 검증과 빌드는 통과했습니다. 작업 중 별도 전투·튜토리얼 소스 변경이 감지되어 전체 릴리스 범위 검사는 보류했습니다. 해당 파일들을 되돌리거나 기준선·허용 범위를 넓히지 않았습니다. 배포 승인을 뜻하는 기록은 아닙니다.</p>'
    for e in mapping:html+=f'<img src="native-850/restored-crew-{e["crew"]}.png" alt="원래 동료 {e["crew"]}">'
    (OUT/'index.html').write_text(html,encoding='utf-8')
    files=set(baseline)
    files.update(p.relative_to(ROOT).as_posix() for p in OUT.rglob('*') if p.is_file() and 'account' not in p.parts and p.name!='frozen-artifacts.json')
    files.update(['tools/crew/retire_added_crew.py','tools/crew/build_restored_crew.py','tools/crew/restored_crew_review.inc','tools/crew/run_restored_crew.py','tools/crew/verify_retired_crew.py','proj.win32/Debug.win32/cs.exe','proj.win32/Debug.win32/cs-crew-restored-20261223.frozen.exe','proj.win32/Debug.win32/cs-crew-restored-review-20261223.frozen.exe'])
    hashes={n:sha(ROOT/n) for n in sorted(files) if (ROOT/n).is_file()};(OUT/'frozen-artifacts.json').write_text(json.dumps({'algorithm':'sha256','backup':str(backup),'release_scope_passed':scope_passed,'release_approved':scope_passed and not args.report_only,'allowed_runtime_files':plan['allowed_runtime_files'],'files':hashes},indent=2));print('Frozen restored standard/review builds and',len(hashes),'actual source/resource/evidence hashes; release',('scope passed' if scope_passed else 'BLOCKED'))
if __name__=='__main__':main()
