"""Review English UI literals separately from IDs, filenames and brand names."""
import json,re
from pathlib import Path
from extract_game_text import ROOT,TOKEN
KEEP={'HP','MP','SP','AP','EXP','ATK','DEF','DMG','DPS','PVP','PVE','PC','VIP','FPS','UI','RGB','PNG','OGG','UTF','GET','POST','Apple','Google','Steam','Castle Survivor','Sebastian'}
KEEP.update({'BR2','BR5','BR6','BR7','TOUCHED','Facebook','Google Play','Game Center','STR','VIT','AGI','INT','English','Japanese','Chinese','Chinese (T)','Espanol','Portugues','Francais','Deutsch','Thai','Bahasa Indonesia','Tieng Viet'})
result={}
for p in (ROOT/'Classes').rglob('*'):
 if p.suffix not in ('.cpp','.inc','.h') or any(s in p.name.lower() for s in ('review','test','qa')):continue
 if not (p.name=='Text.h' or 'Data' in p.parts or any(s in p.name for s in ('Menu','Ui','UI','Tutorial','Story','Draw','Detail','Shop','Progression','Reward'))):continue
 source=p.read_text(encoding='utf-8-sig',errors='replace')
 for m in TOKEN.finditer(source):
  token=m.group()
  if not token.startswith('"'):continue
  text=token[1:-1]
  if text in KEEP or text.startswith(('PASS ','FAIL ')) or re.fullmatch('[IVXLCDM]+',text) or not re.fullmatch(r'[A-Z][A-Za-z0-9 !?.,:+%/()\-]*',text):continue
  if re.fullmatch('[A-Z]{2}',text) and text not in {'ON','OK','NO'}:continue  # Native part/country codes.
  if re.fullmatch('[A-Z]{3}',text) and text not in {'END','NOW','NEW','OLD','BUY','USE','GUN','BOW','HAT','CAP','GEM','TOP','KEY','ALL','OFF','YES','WAR','RUN','WIN','MAP','AGE','DAY','HIT','SET'}:continue
  if re.fullmatch('[A-Z]+[0-9]+',text):continue  # Save/schema identifiers, never display copy.
  if '/' in text or re.search(r'\.(png|ogg|ttf|h|inc|json|cpp)$',text,re.I):continue
  if len(text)<2 or re.fullmatch('[A-Z][a-z]+[A-Z][A-Za-z]*',text):continue
  result.setdefault(text,[]).append(dict(path=p.relative_to(ROOT).as_posix(),line=source.count('\n',0,m.start())+1))
out=ROOT/'output/localization-tools/english-ui-candidates.json';out.write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
(ROOT/'content/locales/english-ui.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(list(result),ensure_ascii=True))
