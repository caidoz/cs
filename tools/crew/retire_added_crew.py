"""Archive the rejected art project and surgically undo its runtime additions."""
from pathlib import Path
import json,hashlib,shutil,re,sys,csv,difflib,datetime,argparse,ast
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/crew-art-rollback-20261223'
sys.path.insert(0,str(ROOT/'tools/swords'));from build_sword_poses import array
CONTENT=['crew-concepts-v1-20261222','crew-complete-v2-20261222','crew-legends-v3-20261222','crew-style-unified-v4-20261222','crew-final-v5-20261223']
OUTPUT=['crew-concept-20261222','crew-cmf429-20261222','crew-complete-20261222','crew-legends-20261222','crew-style-comparison-20261222','crew-style-unified-20261222','crew-final-20261223','crew-priest-style-20261223','crew-priest-sd-20261223','crew-priest-ratio-tone-20261223']
WORK=['crew-final-v5-20261223','crew-priest-style-20261223','crew-priest-sd-20261223','crew-priest-ratio-tone-20261223']
TOOLS='build_complete_crew_art build_complete_crew_review build_design_review build_design_sample build_final_crew build_installed_vanguard_review build_legend_art build_legend_gallery build_legend_review build_priest_ratio_tone_art build_priest_ratio_tone_review build_priest_sd_art build_priest_sd_review build_priest_style build_style_comparison build_unified_style_review collect_final_crew complete_crew_review design_sample_artwork design_sample_review evaluate_priest_style export_final_crew export_unified_style freeze_complete_crew freeze_legend_crew install_complete_crew install_final_crew install_iron_vanguard install_legend_cmfs install_priest_style install_unified_style legend_crew_review prepare_design_sample prepare_legend_review prepare_unified_style priest_sd_compare priest_style_compare publish_final_crew publish_priest_ratio_tone_review publish_priest_sd_review publish_priest_style publish_style_comparison publish_unified_style review_final_crew review_unified_style run_final_crew run_priest_ratio_tone_review run_priest_sd_review run_priest_style run_style_comparison run_unified_style style_compare style_compare_driver update_unified_manifest verify_complete_crew verify_design_review verify_design_sample verify_installed_vanguard verify_legend_crew'.split()
LAUNCH=['preview-all-crew.ps1','preview-applied-crew.ps1','preview-crew-comparison.ps1','preview-crew-design-sample.ps1','preview-crew-vanguard.ps1','preview-final-crew.ps1','preview-legend-crew.ps1','preview-unified-crew.ps1','preview-priest-style.ps1','preview-priest-sd.ps1','preview-priest-ratio-tone.ps1']
DOCS=['qa-all-companions-20261222.md','qa-crew-design-sample-20261222.md','companion-legend-families-20261222.md','qa-legend-crew-20261222.md','qa-crew-style-comparison-20261222.md','qa-crew-style-unified-20261222.md','qa-crew-final-20261223.md','qa-priest-style-20261223.md','qa-priest-sd-20261223.md','qa-priest-ratio-tone-20261223.md']
RUNTIME=['Classes/Cmf.h','Classes/Def/CmfDef.h','Classes/Text.h','Classes/Data/CmfBlob.cpp','Classes/Data/CmfBlob.h','Classes/Data/CmfData.cpp','Classes/Data/CmfData.h','Classes/Data/EnemyData.cpp','Classes/Data/AllyBalanceData.h','Classes/Data/DataList.h','Classes/ApprovedRuntimeImages.h','Classes/EarlyProgression.h','Classes/Func_Input.cpp','Classes/Func_Menu.cpp','Classes/Func_System.cpp','Classes/MergeCastleLobbyRebuild.inc','Classes/CrewArtPreview.inc','Classes/LegendCrewArtPreview.inc','content/enemy.tsv','content/merge_tree.tsv','content/hero_allies_balance.tsv','content/runtime-assets.json','Resources/data/content.pack','Resources/manifest.tsv']+[f'Classes/Cmf/c{i}.h' for i in range(429,446)]+[f'Resources/res/c{i}.png' for i in range(429,446)]
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def safe(p):
    p=p.resolve();assert p.is_relative_to(ROOT) and p!=ROOT;return p
def read(p):return p.read_text(encoding='utf-8-sig')
def write(p,text):
    bom=p.exists() and p.read_bytes().startswith(b'\xef\xbb\xbf');p.write_bytes((b'\xef\xbb\xbf' if bom else b'')+text.encode('utf-8'))
def prepare():
    OUT.mkdir(exist_ok=True);assert not (OUT/'plan.json').exists(),'Never refresh a rollback baseline'
    backup=safe(ROOT/'backup'/('added-characters-retired-'+datetime.datetime.now().strftime('%Y%m%d-%H%M%S')));backup.mkdir(parents=True)
    baseline={p.relative_to(ROOT).as_posix():sha(p) for f in ['Classes','Resources','content'] for p in (ROOT/f).rglob('*') if p.is_file()};(OUT/'source-baseline.json').write_text(json.dumps({'files':baseline},indent=2))
    roots=[ROOT/'content'/n for n in CONTENT]+[ROOT/'output'/n for n in OUTPUT]+[ROOT/'asset_library/work'/n for n in WORK]
    files={p for folder in roots if folder.is_dir() for p in folder.rglob('*') if p.is_file()}
    files.update(ROOT/n for n in LAUNCH if (ROOT/n).is_file());files.update(ROOT/'docs'/n for n in DOCS if (ROOT/'docs'/n).is_file())
    files.update(p for p in (ROOT/'tools/crew').iterdir() if p.is_file() and p.stem in TOOLS)
    files.update(p for p in (ROOT/'tools/crew/__pycache__').glob('*') if p.name.split('.')[0] in TOOLS)
    exe=re.compile(r'^cs-(?:crew-(?:complete|vanguard|legends|style-compare|unified-style|final|design-sample)(?:-review)?|priest-(?:sd|style|ratio-tone))-2026122[23](?:\.frozen)?\.(?:exe|pdb|exp|lib)$')
    files.update(p for p in (ROOT/'proj.win32/Debug.win32').iterdir() if p.is_file() and exe.match(p.name))
    targets={f'res/c{i}.png' for i in range(429,446)};catalog=json.loads((ROOT/'content/runtime-assets.json').read_text());remaining={a['source'] for a in catalog['assets'] if a['target'] not in targets}
    # Every still-referenced asset is protected, even when its encoding was shared.
    masters={ROOT/f'asset_library/production/c{i}.png' for i in range(429,446)};files.update(p for p in masters if p.exists())
    candidates=set()
    for p in list(files):
        if p.suffix.lower()=='.png' and (re.fullmatch(r'c(?:42[9]|4[34]\d|445)\.png',p.name) or p in masters):
            raw=p.read_bytes()
            for v in ['webp-lossless-exact-v1-method4','webp-lossless-exact-v2-alpha-compatible-method4']:
                key=hashlib.sha256(v.encode()+raw).hexdigest();candidates.add(ROOT/f'asset_library/production/runtime-{key}.webp');candidates.add(ROOT/f'asset_library/work/runtime-encoding/cache/{key}.webp');candidates.add(ROOT/f'asset_library/work/runtime-encoding/cache/{key}.json')
    for a in catalog['assets']:
        if a['target'] in targets:candidates.add(ROOT/a['source'])
    files.update(p for p in candidates if p.is_file() and p.relative_to(ROOT).as_posix() not in remaining)
    # Runtime preimages are copied separately; only pure project additions move.
    additions=[ROOT/'Classes/CrewArtPreview.inc',ROOT/'Classes/LegendCrewArtPreview.inc']+[ROOT/f'Classes/Cmf/c{i}.h' for i in range(429,446)]+[ROOT/f'Resources/res/c{i}.png' for i in range(429,446)]+[ROOT/f'proj.win32/Debug.win32/Resources/res/c{i}.png' for i in range(429,446)]
    files.update(p for p in additions if p.is_file())
    original=ROOT/'output/crew-cmf429-20261222/before';shutil.copytree(original,OUT/'original-native',dirs_exist_ok=False)
    mapping=json.loads((ROOT/'content/crew-complete-v2-20261222/installed-catalog.json').read_text(encoding='utf-8'));(OUT/'replacement-mapping.json').write_text(json.dumps(mapping,ensure_ascii=False,indent=2),encoding='utf-8')
    record={}
    for p in sorted(files):
        p=safe(p);rel=p.relative_to(ROOT).as_posix();target=backup/'tree'/rel;target.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(p,target);digest=sha(p);assert sha(target)==digest;record[rel]=digest
    for n in RUNTIME:
        p=ROOT/n
        if p.is_file():t=backup/'pre-rollback'/n;t.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(p,t);assert sha(t)==sha(p)
    allowed=sorted(set(RUNTIME)|{n for n in record if n.startswith(('Classes/','Resources/','content/'))})
    plan={'backup':str(backup),'files_to_retire':record,'allowed_runtime_files':allowed,'authoring_roots':[str(p) for p in roots]};(OUT/'plan.json').write_text(json.dumps(plan,indent=2));(backup/'manifest.json').write_text(json.dumps(plan,indent=2));print('Verified backup',backup,'files',len(record),flush=True)
def alter_tsv(path,source,key,ids,fields):
    old={row[key]:row for row in csv.DictReader((l for l in read(source).splitlines() if not l.startswith('#')),delimiter='\t')};lines=read(path).splitlines(keepends=True);header=next(l for l in lines if not l.startswith('#')).rstrip('\r\n').split('\t')
    for i,line in enumerate(lines):
        if line.startswith('#'):continue
        row=line.rstrip('\r\n').split('\t')
        if row[0] not in {str(v) for v in ids}:continue
        for f in fields:row[header.index(f)]=old[row[0]][f]
        lines[i]='\t'.join(row)+ ('\r\n' if line.endswith('\r\n') else '\n')
    write(path,''.join(lines))
def rollback():
    plan=json.loads((OUT/'plan.json').read_text());base=OUT/'original-native';mapping=json.loads((OUT/'replacement-mapping.json').read_text(encoding='utf-8'));crew={e['crew'] for e in mapping};npcs={e['npc'] for e in mapping}
    for family in ['cmfOff','cmfMotionImg','cmfMotionImgCnt','cmfMotionImgSize','cmfCrashSize','cmfMoveInfo']:
        before=read(base/'Classes/Data/CmfBlob.cpp');now=read(ROOT/'Classes/Data/CmfBlob.cpp');v=array(before,family+'Blob');s=array(before,family+'Slot');nv=array(now,family+'Blob');ns=array(now,family+'Slot');assert len(s)==429 and len(ns) in (429,446) and nv[:len(v)]==v and ns[:429]==s,family
    for n in ['Classes/Data/CmfBlob.cpp','Classes/Data/CmfBlob.h','Classes/Data/CmfData.cpp','Classes/Data/CmfData.h']:shutil.copy2(base/n,ROOT/n)
    text=read(ROOT/'Classes/Text.h');old=read(base/'Classes/Text.h');names=[e['name'] for e in mapping];allowed=[line for line in text.splitlines() if any(n in line for n in names) or re.match(r'\s*"c(?:429|43\d|44[0-5])",\s*$',line) or ('전위병' in line)]
    changes=[]
    for tag,a,b,c,d in difflib.SequenceMatcher(None,old.splitlines(),text.splitlines()).get_opcodes():
        if tag in ('replace','insert'):changes+=text.splitlines()[c:d]
    assert all(line in allowed or not line.strip() for line in changes),'Text has unrelated changes; do not overwrite'
    shutil.copy2(base/'Classes/Text.h',ROOT/'Classes/Text.h')
    for n in ['Classes/Cmf.h','Classes/Def/CmfDef.h']:
        p=ROOT/n;t=read(p);lines=t.splitlines(keepends=True)
        if n.endswith('Cmf.h'):lines=[l for l in lines if not re.search(r'#include "Cmf/c(?:429|43\d|44[0-5])\.h"',l)]
        else:lines=[l for l in lines if not re.search(r'CMF_(?:NPC_IRON_VANGUARD|CREW_|LEGEND_)',l)]
        write(p,''.join(lines))
    enemy=ROOT/'Classes/Data/EnemyData.cpp';current=read(enemy);oldlines=read(base/'Classes/Data/EnemyData.cpp').splitlines()
    for e in mapping:
        marker=re.compile(r'//'+str(e['npc'])+r'\s+'+e['npc_enum']+r'\b');before=next(l for l in oldlines if marker.search(l) and l.strip().startswith('CMF_'));line=next(l for l in current.splitlines() if marker.search(l) and l.strip().startswith('CMF_'));symbol=before.strip().split(',')[0];pose=before.split(',')[4].strip();assert e['symbol'] in line or symbol in line;replacement=line.replace(e['symbol'],symbol);replacement=re.sub(r'PO_C\d+_N0',pose,replacement);current=current.replace(line,replacement,1)
    write(enemy,current)
    alter_tsv(ROOT/'content/enemy.tsv',base/'content/enemy.tsv','id',npcs,['label','cmf','add_hp']);alter_tsv(ROOT/'content/merge_tree.tsv',base/'content/merge_tree.tsv','crew',crew,['title'])
    profile=read(base/'Classes/Data/AllyBalanceData.h');oldprofiles={int(m[1]):re.findall(r'"(?:\\.|[^"\\])*"',m[0]) for m in re.finditer(r'^\s*\{(\d+),[^\n]+',profile,re.M)}
    ability_ids={6,17,22,61,47,41};p=ROOT/'content/hero_allies_balance.tsv';lines=read(p).splitlines(keepends=True);header=lines[0].rstrip().split('\t')
    for i,line in enumerate(lines[1:],1):
        row=line.rstrip('\r\n').split('\t');idx=int(row[0])
        if idx in ability_ids:row[header.index('ability')]=json.loads(oldprofiles[idx][1]);lines[i]='\t'.join(row)+'\n'
    write(p,''.join(lines))
    p=ROOT/'Classes/Data/AllyBalanceData.h';t=read(p)
    def restore_profile(m):
        idx=int(m[1]);line=m[0]
        if idx not in crew:return line
        values=re.findall(r'"(?:\\.|[^"\\])*"',line);source=oldprofiles[idx];positions=list(re.finditer(r'"(?:\\.|[^"\\])*"',line))
        for j in reversed([0,1] if idx in ability_ids else [0]):match=positions[j];line=line[:match.start()]+source[j]+line[match.end():]
        return line
    write(p,re.sub(r'^\s*\{(\d+),[^\n]+',restore_profile,t,flags=re.M))
    p=ROOT/'Classes/Func_System.cpp';t=read(p);t,n=re.subn(r'bool CrewMenuPreviewEnabled\(\)\{.*?\n\}\n?bool CrewMenuAccessible\(\)\{[^\n]*\}\n?','',t,flags=re.S);assert n==1;write(p,t)
    for n in ['Classes/EarlyProgression.h','Classes/Func_Input.cpp','Classes/Func_Menu.cpp','Classes/MergeCastleLobbyRebuild.inc']:
        p=ROOT/n;t=read(p);t=t.replace('bool CrewMenuPreviewEnabled();\n','').replace('bool CrewMenuAccessible();\n','').replace('bool CrewArtPreviewCommand(int command);\n','').replace('CrewArtPreviewCommand(func)||','').replace('#include "CrewArtPreview.inc"\n','').replace(' if(CrewMenuPreviewEnabled()){CrewArtPreview::draw(x,y,(int)WINX,(int)WINY,zoom);return;}\n','').replace('CrewMenuAccessible()','CrewFeatureUnlocked()');write(p,t)
    p=ROOT/'content/runtime-assets.json';data=json.loads(p.read_text());data['assets']=[a for a in data['assets'] if a['target'] not in {f'res/c{i}.png' for i in range(429,446)}];p.write_text(json.dumps(data,indent=2)+'\n')
    # Remove only verified, backed-up additions; authoring retirement is separate.
    backup=Path(plan['backup'])
    for n in [*['Classes/CrewArtPreview.inc','Classes/LegendCrewArtPreview.inc'],*[f'Classes/Cmf/c{i}.h' for i in range(429,446)],*[f'Resources/res/c{i}.png' for i in range(429,446)],*[f'proj.win32/Debug.win32/Resources/res/c{i}.png' for i in range(429,446)]]:
        p=safe(ROOT/n)
        if p.exists():assert n in plan['files_to_retire'] and sha(p)==sha(backup/'tree'/n);p.unlink()
    print('Restored original 429 CMFs, 9 native crew identities; removed preview override',flush=True)
def retire():
    plan=json.loads((OUT/'plan.json').read_text());backup=Path(plan['backup']);removed=0
    for n,digest in plan['files_to_retire'].items():
        p=safe(ROOT/n);saved=backup/'tree'/n;assert sha(saved)==digest,n
        if p.exists():assert sha(p)==digest,('Refuse changed file',n);p.unlink();removed+=1
    for path in plan['authoring_roots']:
        folder=safe(Path(path))
        if folder.exists():
            for d in sorted([p for p in folder.rglob('*') if p.is_dir()],key=lambda p:len(p.parts),reverse=True):
                if not any(d.iterdir()):d.rmdir()
            if not any(folder.iterdir()):folder.rmdir()
    print('Retired',removed,'verified art/preview files; all preserved under',backup,flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('phase',choices=['prepare','rollback','retire']);a=p.parse_args();globals()[a.phase]()
