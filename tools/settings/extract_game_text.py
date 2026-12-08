"""Inventory compiled Korean literals without collecting comments or QA fixtures."""
import json,re
from collections import Counter
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
TOKEN=re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|(?:u8|[LuU])?R"(?P<delimiter>[^ ()\\\t\r\n]{0,16})\([\s\S]*?\)(?P=delimiter)"|(?:u8|[LuU])?"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')
HANGUL=re.compile('[\uac00-\ud7a3\u3130-\u318f]')
from authored_game import rows as authored_rows
EXTRA=set(authored_rows())
# Retain previously shipped dynamic/diagnostic lookup keys during source churn.
COMPATIBILITY_KEYS={'게스트 계정','Apple 계정','Google 계정','Iap(가짜): 소비 처리 order=%s','15전투와 마지막 보스 클리어 · 3개'}
if (ROOT/'content/locales/english-ui.json').exists():EXTRA.update(json.loads((ROOT/'content/locales/english-ui.json').read_text(encoding='utf-8')))
def literals(path):
 source=path.read_text(encoding='utf-8-sig',errors='replace')
 for m in TOKEN.finditer(source):
  token=m.group()
  if token.startswith(('//','/*',"'")):continue
  if re.match(r'(?:u8|[LuU])?R"',token):continue  # Shader/program payloads are not UI text.
  raw=token[token.index('"')+1:-1]
  # C++ string escapes without recoding already decoded Unicode.
  value=re.sub(r'\\(?:u[0-9a-fA-F]{4}|U[0-9a-fA-F]{8}|x[0-9a-fA-F]{2}|.)',lambda m: {'\\n':'\n','\\r':'\r','\\t':'\t','\\"':'"',"\\'":"'",'\\\\':'\\'}.get(m[0],chr(int(m[0][2:],16)) if m[0][1:2] in ('u','U','x') else m[0][1:]),raw)
  line=source.count('\n',0,m.start())+1
  if 'QA_LITERAL' in source.splitlines()[line-1]:continue
  if HANGUL.search(value) or value in EXTRA:yield value,line
def main():
 entries={}
 for p in sorted((ROOT/'Classes').rglob('*')):
  if p.suffix not in ('.cpp','.h','.inc'):continue
  if any(t in p.name.lower() for t in ('review','test','qa')):continue
  if p.name=='GameLocalization.inc':continue
  for value,line in literals(p):
   entries.setdefault(value,[]).append(dict(path=p.relative_to(ROOT).as_posix(),line=line))
 for value in authored_rows():
  entries.setdefault(value,[dict(path='tools/settings/authored_game.py',line=1)])
 for value in COMPATIBILITY_KEYS:
  entries.setdefault(value,[dict(path='tools/settings/extract_game_text.py',line=1)])
 out=ROOT/'content/locales/game-source.json'
 out.write_text(json.dumps(dict(version=1,entries=[dict(source=k,locations=v) for k,v in sorted(entries.items())]),ensure_ascii=False,indent=2),encoding='utf-8')
 print(json.dumps(dict(strings=len(entries),characters=sum(map(len,entries)),file=str(out)),ensure_ascii=True))
 print(json.dumps(Counter(x['path'] for locations in entries.values() for x in locations).most_common(16)))
if __name__=='__main__':main()
