"""Remove unreferenced legacy event captions and their enum definitions together.
Catalog families indexed by item/monster/skill identity are not candidates.
Compiler-evaluated indices prove every remaining caption keeps its exact value.
"""
from pathlib import Path
import argparse,bisect,json,re,shutil,sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/content'))
import dump_ids as DI
import relayout_text as RT
p=argparse.ArgumentParser();p.add_argument('--apply',action='store_true');a=p.parse_args()
defs=ROOT/'Classes/Def/TextDef.h';texts=ROOT/'Classes/Text.h'
d=defs.read_text(encoding='utf-8-sig');t=texts.read_text(encoding='utf-8-sig')
names=sorted(set(re.findall(r'^\s*(TEXT_\w+)\s*(?:=|,)',DI.strip_comments(d),re.M)))
refs='\n'.join(DI.strip_comments(f.read_text(encoding='utf-8-sig',errors='replace')) for f in (ROOT/'Classes').rglob('*') if f.suffix in ('.cpp','.h','.inc','.mm','.c') and f not in (defs,texts))
used=set(re.findall(r'\bTEXT_\w+\b',refs))
pattern=r'^TEXT_(?:ACTIONCARD_.*|LOG_.*|USERCHECK_.*|MAILSAMPLE_.*|OPENING_[67]_.*|CAPTAIN_(?:WELCOME|SOLDIER|ARBEIT)|HELP(?:_.*)?|TUTORIAL_.*|IDLEHELP_.*|QUESTSTART|QUESTEND|MAINQUESTSTART|PVPQUESTSTART|GUILDEVENT|BEHINDSTORY|DAILYQUEST_.*|LVUPREWARD_.*)$'
selected={n for n in names if re.match(pattern,n) and n not in used}
# Exact-name searches alone miss base+index readers. Preserve their complete
# caption families (e.g. daily-quest and level-reward rows).
indexed_families={'_'.join(base.split('_')[:2])+'_' for base in re.findall(r'\b(TEXT_\w+)\s*\+',refs) if base.count('_')>=2}
selected={n for n in selected if not any(n.startswith(prefix) for prefix in indexed_families)}
selected|={n for n in ('TEXT_QUESTDESC0','TEXT_PVPQUESTDESC0') if n in names and n not in used}
if not selected:print('Already pruned');sys.exit()
values=DI.ask_compiler(names+['TOTALQUEST','TOTALPVPQUEST']);assert values
match=re.search(r'textId\s*\[\s*\]\s*=\s*\{',t)
starts,close=RT.elem_starts(RT.mask_untaken(t),match.end())
# Runtime artwork-name includes contribute real array entries without residing
# in Text.h. Count them, but never edit these identity-indexed families.
includes=[]
for m in re.finditer(r'^#include "([^"\n]+\.inc)"',t,re.M):
 fragment=(texts.parent/m.group(1)).read_text(encoding='utf-8-sig')
 entries,_=RT.elem_starts('{'+fragment+'}',1);includes.append((m.start(),len(entries)))
positions={i+sum(count for at,count in includes if at<start):start for i,start in enumerate(starts)}
old_count=len(starts)+sum(count for _,count in includes)
assert old_count==values['TEXT_LENGTH'],(old_count,values['TEXT_LENGTH'])
removed=set()
for n in selected:
 count=values['TOTALQUEST'] if n=='TEXT_QUESTDESC0' else values['TOTALPVPQUEST'] if n=='TEXT_PVPQUESTDESC0' else 1
 removed.update(range(values[n],values[n]+count))
# No deletion may erase an indexed or directly referenced name.
assert not any(values[n] in removed for n in used if n in values)
# Delete exactly each string expression and trailing comma; retain preprocessing
# and adjacent comments so localization branches do not change structure.
spans=[]
for i in sorted(removed):
 start=positions[i]
 # All selected narrative cells are unconditional one-line string literals.
 end=t.find('\n',start);line=t[start:end]
 assert '#' not in line and re.match(r'"(?:\\.|[^"\\])*"\s*,',line), (i,line)
 expression=re.match(r'"(?:\\.|[^"\\])*"\s*,',line);spans.append((start,start+expression.end()))
new=t
for start,end in reversed(spans):new=new[:start]+new[end:]
# Remove the associated definitions, including obsolete commented duplicates.
lines=[]
for line in d.splitlines(keepends=True):
 if any(re.match(r'\s*'+re.escape(n)+r'\s*(?:=|,)',line) for n in selected):continue
 lines.append(line)
newdefs=''.join(lines)
newdefs=newdefs.replace('TEXT_OPENING_0_0,','TEXT_OPENING_0_0 = TEXT_NICKNAME + 100,')
newdefs=newdefs.replace('TEXT_PVPQUESTNAME0 = TEXT_QUESTDESC0 + TOTALQUEST','TEXT_PVPQUESTNAME0 = TEXT_QUESTNAME0 + TOTALQUEST')
newdefs=newdefs.replace('TEXT_COLLECT = TEXT_PVPQUESTDESC0 + TOTALPVPQUEST','TEXT_COLLECT = TEXT_PVPQUESTNAME0 + TOTALPVPQUEST')
# Remove orphaned comments that contain the retired copy too.
new=re.sub(r'^\s*//TEXT_(?:QUESTDESC0|PVPQUESTDESC0)\s*\n','',new,flags=re.M)
for n in selected:
 new=re.sub(r'(?m)^\s*//[^\n]*\b'+re.escape(n)+r'\b[^\n]*\n','',new)
out=ROOT/'output/ios-cleanup-20261221';out.mkdir(parents=True,exist_ok=True)
report=dict(definitions=sorted(selected),strings_removed=len(removed),old_count=old_count,new_count=old_count-len(removed),indices=sorted(removed))
(out/'event-text-cleanup.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps({k:v for k,v in report.items() if k!='indices'},ensure_ascii=False,indent=2))
if not a.apply:sys.exit()
for f in (defs,texts):
 dest=out/'before'/f.name
 if not dest.exists():shutil.copy2(f,dest)
defs.write_text(newdefs,encoding='utf-8-sig');texts.write_text(new,encoding='utf-8-sig')
remaining=[n for n in names if n not in selected]
after=DI.ask_compiler(remaining);assert after
try:
 for n in remaining:
  assert after[n]==values[n]-bisect.bisect_left(sorted(removed),values[n]),(n,values[n],after[n])
 assert len(RT.elem_starts(RT.mask_untaken(new),match.end())[0])+sum(count for _,count in includes)==after['TEXT_LENGTH']
except BaseException:
 defs.write_text(d,encoding='utf-8-sig');texts.write_text(t,encoding='utf-8-sig');raise
report['retained_definitions_verified']=len(remaining);report['passed']=True
(out/'event-text-cleanup.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
print('PASS remaining text indices and strings retain exact pairing')
