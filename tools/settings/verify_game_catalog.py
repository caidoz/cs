"""Verify shipped game locale coverage, formats, literal amounts and font glyphs."""
from pathlib import Path
import json,re,hashlib
from fontTools.ttLib import TTFont
from authored_onboarding import rows as onboarding_rows,numeric_source
ROOT=Path(__file__).resolve().parents[2]
FORMAT=re.compile(r"%[-+ #0']*(?:\d+|\*)?(?:\.(?:\d*|\*))?(?:hh|ll|[hljztL])?[diuoxXfFeEgGaAcsp%]")
NUMBER=re.compile(r'\d+(?:[.,]\d+)*')
def decode(s):
 result=[];i=0
 while i<len(s):
  c=s[i];i+=1
  if c=='\\' and i<len(s):c={'n':'\n','r':'\r','t':'\t'}.get(s[i],s[i]);i+=1
  result.append(c)
 return ''.join(result)
def main():
 p=ROOT/'content/locales/game.tsv';rows={}
 for line in p.read_text(encoding='utf-8').splitlines():
  if not line or line.startswith('#'):continue
  fields=list(map(decode,line.split('\t')));assert len(fields)==13,len(fields)
  key,*values=fields;assert key not in rows,key;assert all(values),key;rows[key]=values
 sources=json.loads((ROOT/'content/locales/game-source.json').read_text(encoding='utf-8'))['entries']
 assert {x['source'] for x in sources}==set(rows),'Source coverage differs'
 fonts=[ROOT/'Resources/fonts'/name for name in ('neodgm.ttf','unifont-16.0.01.otf')]
 glyphs=set().union(*(set(TTFont(path).getBestCmap()) for path in fonts))
 missing=set();formats=0;fields=0
 ui={}
 for line in (ROOT/'content/locales/ui.tsv').read_text(encoding='utf-8').splitlines():
  if not line or line.startswith('#'):continue
  values=line.split('\t');assert len(values)==12 and all(values)
  assert values[0] not in ui;ui[values[0]]=values
  missing.update(ord(c) for value in values for c in value if ord(c)>31 and ord(c) not in glyphs)
 for source,values in rows.items():
  # A reviewed correction can retain its old runtime lookup key. Match all
  # twelve exact authored values before using the corrected numeric contract.
  if source in onboarding_rows():assert values==onboarding_rows()[source],(source,'reviewed display correction changed')
  expected=FORMAT.findall(source)
  numbers=[re.sub('[.,]','',n) for n in NUMBER.findall(FORMAT.sub('',numeric_source(source)))]
  for language,value in enumerate(values):
   assert FORMAT.findall(value)==expected,(source,language,'format conversion changed',value)
   actual=iter(re.sub('[.,]','',n) for n in NUMBER.findall(FORMAT.sub('',value)))
   assert all(any(v==n for v in actual) for n in numbers),(source,language,'literal amount changed',value)
   if language:assert not re.search('[\uac00-\ud7a3\u3130-\u318f]',value),(source,language,'untranslated Hangul')
   missing.update(ord(c) for c in value if ord(c)>31 and ord(c) not in glyphs)
   fields+=1
  formats+=bool(expected)
 out=ROOT/'output/localization-tools';out.mkdir(parents=True,exist_ok=True)
 result=dict(entries=len(rows),ui_entries=len(ui),runtime_expected_entries=len(set(rows)|set(ui)),locale_fields=fields,locales=12,formatted_sources=formats,missing_glyphs=[hex(c) for c in sorted(missing)],catalog_sha256=hashlib.sha256(p.read_bytes()).hexdigest(),catalog_bytes=p.stat().st_size,scope='Compiled authored game text, including legacy strings; does not activate retired content. Player input and IDs are not translated.')
 (out/'catalog-validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
 assert not missing,result['missing_glyphs']
 print('PASS '+json.dumps(result))
if __name__=='__main__':main()
