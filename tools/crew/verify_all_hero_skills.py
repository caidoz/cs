"""Exercise every native hero active and every NPC hero request across all3 heroes."""
from pathlib import Path
import argparse, csv, json, os, subprocess, time
from collections import Counter
ROOT=Path(__file__).resolve().parents[2]
def table(name):
 return list(csv.DictReader((line for line in (ROOT/name).read_text(encoding='utf-8-sig').splitlines() if not line.startswith('#')),delimiter='\t'))
def main():
 parser=argparse.ArgumentParser();parser.add_argument('--exe',default='proj.win32/Debug.win32/cs_all_hero_skills.exe');args=parser.parse_args()
 dest=ROOT/'output/crew-skill-matrix';dest.mkdir(parents=True,exist_ok=True)
 children=[];complete=set();last_counts={};last_print=0
 try:
  for hero in range(3):
   folder=dest/f'hero-{hero}';folder.mkdir(exist_ok=True)
   for filename in ('checks.log','matrix.tsv'):(folder/filename).unlink(missing_ok=True)
   env=os.environ.copy()
   for key in list(env):
    if key.startswith('CS_') and ('REVIEW' in key or 'SAMPLE' in key or key.endswith('_TRACE')):env.pop(key)
   env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='1408',CS_MERGE_REVIEW_PATH=folder.as_posix()+'/',CS_CREW_SKILL_MATRIX='1',CS_CREW_SKILL_MATRIX_HERO=str(hero))
   startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
   log=(folder/'stdout.log').open('w');process=subprocess.Popen([str((ROOT/args.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
   children.append((hero,folder,process,log))
  deadline=time.monotonic()+900
  while len(complete)<3:
   for hero,folder,process,log in children:
    if hero in complete:continue
    trace=(folder/'checks.log').read_text(encoding='utf-8') if (folder/'checks.log').exists() else ''
    count=trace.count('MATRIX_CASE ');last_counts[hero]=count
    if 'DONE crew hero skill matrix' in trace:
     complete.add(hero);print(f'Completed hero{hero}: {count} cases',flush=True)
    elif process.poll() is not None:raise RuntimeError(f'hero{hero} exited early: see {folder}')
   if time.monotonic()-last_print>20:
    print('Progress '+str(last_counts),flush=True);last_print=time.monotonic()
   if time.monotonic()>deadline:raise RuntimeError('All-hero matrix timed out')
   time.sleep(.2)
 finally:
  for _,_,process,log in children:
   if process.poll() is None:process.terminate()
   try:process.wait(timeout=10)
   except subprocess.TimeoutExpired:
    process.kill()
    try:process.wait(timeout=30)
    except subprocess.TimeoutExpired:print('Warning: process cleanup delayed for PID '+str(process.pid),flush=True)
   log.close()
 skills={int(row['id']):row for row in table('content/skill.tsv')}
 crew={int(row['crew']):row for row in table('content/merge_tree.tsv')}
 rows=[];hero_totals={}
 for hero,folder,_,_ in children:
  native=list(csv.DictReader((folder/'matrix.tsv').open(encoding='utf-8'),delimiter='\t'))
  expected=42 if hero<2 else 41
  assert len(native)==expected,(hero,len(native),expected)
  captures=[line for line in (folder/'checks.log').read_text(encoding='utf-8').splitlines() if line.startswith('PASS capture ')]
  assert len(captures)==expected,(hero,len(captures),expected)
  hero_totals[hero]=dict(Counter(row['status'] for row in native))
  for row in native:
   for key in row:
    if key!='status':row[key]=int(row[key])
   request=skills[row['request']];resolved=skills.get(row['resolved_skill'],{})
   row.update(request_name=request['enum_name'],resolved_name=resolved.get('enum_name'),resolved_label=resolved.get('label'),npc=crew[row['crew']]['title'],forced_band=row['band']!=(0 if int(crew[row['crew']]['star'])<=2 else 1 if int(crew[row['crew']]['star'])<=4 else 2))
   row['source']='hero_active' if row['direct']>=0 else 'npc_request'
   animation_id=(18 if row['actual_actor']==0 else 48 if row['actual_actor']==1 else 79)+row['attack_type']-11
   animation_skill=skills.get(animation_id,{}) if row['attack_type']>=11 and not(row['actual_actor']==2 and row['attack_type']>=22) else {}
   row.update(native_animation_skill=animation_skill.get('enum_name'),native_animation_label=animation_skill.get('label'))
   if row['status']=='unsupported_attack_slot':row['problem_reason']='selected hero has no matching active slot'
   elif row['status']=='issue' and row['motion_frames']==1:row['problem_reason']='native skill motion is empty; idle fallback used'
   elif row['status']=='issue' and row.get('native_objects',0)>0 and row.get('native_contacts',0)==0:row['problem_reason']='native object spawned but missed the ground-target fixture'
   elif row['status']=='issue':row['problem_reason']='caster, motion bounds or net damage mismatch'
   elif row['status']=='motion_only_effect_unverified':row['problem_reason']='native event and queued impact checked; persistent buff balance/expiry not certified by this matrix; rendered healing is covered by verify_native_skill_objects.py'

   rows.append(row)
 counts=dict(Counter(row['status'] for row in rows))
 result=dict(cases=len(rows),heroes=['Robin','Diana','Maxx'],direct_actives=sum(row['source']=='hero_active' for row in rows),npc_requests=sum(row['source']=='npc_request' for row in rows),counts=counts,hero_totals=hero_totals,scope='Native motion, caster identity, bounds, positive offensive payload, object spawn/contact counts and one queued model resolution. Rendered projectile/healing feedback is checked separately by verify_native_skill_objects.py; persistent buff balance/expiry remains unverified.',results=rows)
 (dest/'results.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
 print(json.dumps({k:result[k] for k in ('cases','direct_actives','npc_requests','counts','hero_totals')},indent=2),flush=True)
 if counts.get('issue',0):raise SystemExit(1)
if __name__=='__main__':main()
