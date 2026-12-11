"""Offline, resumable translation authoring. Models are never runtime assets.

English uses MADLAD-400 with an authored game glossary; the other languages
use M2M100 from that pivot. Exact authored settings translations take priority.
Every control marker, format conversion, number and line separator is retained.
"""
import argparse,json,re,time,os
from pathlib import Path
import ctranslate2,sentencepiece
from opencc import OpenCC
from authored_game import rows as authored_rows
from authored_social import ENGLISH as SOCIAL_ENGLISH
from authored_onboarding import numeric_source
ROOT=Path(__file__).resolve().parents[2];LOCALES=['ko','en','ja','zh-Hans','zh-Hant','es','pt','fr','de','th','id','vi']
CONTROL=re.compile(r"%[-+ #0']*(?:[0-9]+|\*)?(?:\.(?:[0-9]*|\*))?(?:hh|ll|[hljztL])?[diuoxXfFeEgGaAcsp%]|\|\s*[A-Za-z0-9]|[@\n\r\t★☆→←×÷≤≥✓⚡❤♦◇◆()%]")
NUMBER=re.compile(r'\d+(?:[.,]\d+)*')
IDENTITY=re.compile(r'(?:\d[\d,.]*\s*KRW|\bKRW\b|\b[A-F0-9]{4}-[A-F0-9]{4}\b)')
HANGUL=re.compile('[\uac00-\ud7a3\u3130-\u318f]')
def split(s):return CONTROL.split(s),[m.group() for m in CONTROL.finditer(s)]
def escaped(s):return s.replace('\\','\\\\').replace('\n','\\n').replace('\r','\\r').replace('\t','\\t')
def clean_span(value,source=''):
 # Model-added explanations/decorations must not become UI markup. All genuine
 # markup has already been split out and is reinserted from the source.
 without_notes=re.sub(r'\([^)]*\)','',value)
 value=without_notes if without_notes.strip() else value.replace('(','').replace(')','')
 value=CONTROL.sub('',value).strip()
 if source and not source.rstrip().endswith(('.', '!', '?')):value=value.rstrip('.。')
 return value
def numbers_kept(source,target):
 expected=[re.sub('[.,]','',m.group()) for m in NUMBER.finditer(source)]
 actual=iter(re.sub('[.,]','',m.group()) for m in NUMBER.finditer(target))
 return all(any(v==number for v in actual) for number in expected)
def mask_numbers(source):
 mapping={}
 def replace(m):
  key=str(874563210001+len(mapping)*113);mapping[key]=m.group();return key
 return NUMBER.sub(replace,source),mapping
def restore_numbers(value,mapping):
 found=set()
 def replace(m):
  key=re.sub('[.,]','',m.group())
  if key in mapping:found.add(key);return mapping[key]
  return m.group()
 value=NUMBER.sub(replace,value)
 if found!=set(mapping):raise ValueError('Numeric sentinel not retained: '+value)
 return value
def authored_spans(s):
 offset=0
 for m in IDENTITY.finditer(s):
  yield from NUMBER.split(s[offset:m.start()]);offset=m.end()
 yield from NUMBER.split(s[offset:])
def join(result,marker,following,language):
 if language in ('en','es','pt','fr','de','id','vi') and (marker[0].isdigit() or marker.startswith('%') and marker!='%%'):
  if result and result[-1].isalpha():result+=' '
  if following and following[0].isalpha():following=' '+following
 return result+marker+following
def main():
 p=argparse.ArgumentParser();p.add_argument('--stage',choices=['english','targets','catalog','review'],required=True);p.add_argument('--batch',type=int,default=32);p.add_argument('--limit',type=int,default=0);p.add_argument('--threads',type=int,default=8);a=p.parse_args()
 assert 1 <= a.threads <= 16
 cache_dir=ROOT/'content/locales/generated';cache_dir.mkdir(parents=True,exist_ok=True)
 work=ROOT/'output/localization-tools';work.mkdir(parents=True,exist_ok=True)
 glossary=json.loads((ROOT/'content/locales/english-glossary.json').read_text(encoding='utf-8'))
 glossary.update(SOCIAL_ENGLISH)
 pattern=re.compile('|'.join(re.escape(k) for k in sorted((k for k in glossary if len(k)>=2),key=len,reverse=True)))
 def inject(s):return re.sub(' +',' ',pattern.sub(lambda m:' '+glossary[m.group()]+' ',s)).strip()
 rows=json.loads((ROOT/'content/locales/game-source.json').read_text(encoding='utf-8'))['entries'];sources=[x['source'] for x in rows]
 authored={r[0]:r for r in (line.split('\t') for line in (ROOT/'content/locales/ui.tsv').read_text(encoding='utf-8').splitlines() if line and not line.startswith('#'))}
 authored.update(authored_rows())
 def read(lang):
  f=cache_dir/(lang+'.json');return json.loads(f.read_text(encoding='utf-8')) if f.exists() else {}
 def save(lang,data):
  path=cache_dir/(lang+'.json');tmp=path.with_suffix('.tmp');tmp.write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n',encoding='utf-8');os.replace(tmp,path)
 def record(stage,done,total):
  result=dict(stage=stage,done=done,total=total,updated=time.time());(work/'progress.json').write_text(json.dumps(result));print(json.dumps(result),flush=True)
 if a.stage=='english':
  cache=read('en');cache.update(glossary);cache.update({k:v[1] for k,v in authored.items()})
  spans=sorted({s.strip() for source in sources for s in split(source)[0] if s.strip() and HANGUL.search(s)},key=lambda s:(len(s),s))
  for s in spans:
   numbered=re.fullmatch(r'(.+?)(\d+)',s)
   if numbered and numbered[1].strip() in cache:cache[s]=cache[numbered[1].strip()]+' '+numbered[2]
  pending=[s for s in spans if s not in cache or not numbers_kept(s,cache[s])]
  if a.limit:pending=pending[:a.limit]
  directory=work/'madlad400';sp=sentencepiece.SentencePieceProcessor(model_file=str(directory/'spiece.model'))
  model=ctranslate2.Translator(str(directory),device='cpu',compute_type='int8',intra_threads=a.threads,inter_threads=1)
  failures=[]
  for start in range(0,len(pending),a.batch):
   batch=pending[start:start+a.batch];masked=[mask_numbers(inject(s)) for s in batch];encoded=[s for s,_ in masked];todo=[i for i,s in enumerate(encoded) if HANGUL.search(s)]
   if todo:
    tokens=[sp.encode('<2en> '+encoded[i],out_type=str)+['</s>'] for i in todo]
    cap=min(512,max(40,max(map(len,tokens))*3+8))
    results=model.translate_batch(tokens,beam_size=1,max_decoding_length=cap,no_repeat_ngram_size=3,max_input_length=1024)
    for i,result in zip(todo,results):encoded[i]=sp.decode(result.hypotheses[0]).strip()
   for source,value,(_,mapping) in zip(batch,encoded,masked):
    try:value=restore_numbers(value,mapping)
    except ValueError:failures.append(dict(source=source,language='en',value=value));continue
    if not value:raise ValueError('Empty translation: '+source)
    cache[source]=value
   save('en',cache);record('en',start+len(batch),len(pending))
  (work/'numeric-english-retries.json').write_text(json.dumps(failures,ensure_ascii=False,indent=2),encoding='utf-8')
  if failures:print('REVIEW numeric English retries: '+str(len(failures)),flush=True)
  return
 english=read('en')
 code=(ROOT/'Classes/Func_Draw.cpp').read_text(encoding='utf-8-sig')
 def crew_titles(name):return re.findall(r'"([^"\\]*)"',re.search(name+r'\[64\]\s*=\s*\{(.*?)\};',code,re.S)[1])
 existing_titles=dict(zip(crew_titles('kCrewClassTitle'),crew_titles('kCrewClassTitleEn')))
 existing_korean={v:k for k,v in existing_titles.items()}
 reviewed=json.loads((ROOT/'content/locales/english-reviewed.json').read_text(encoding='utf-8'));reviewed.update(json.loads((ROOT/'content/locales/english-numbers.json').read_text(encoding='utf-8')));english.update(reviewed)
 story=json.loads((ROOT/'content/locales/english-story.json').read_text(encoding='utf-8'));english.update(story)
 english.update(glossary)
 english.update(existing_titles)
 english.update({k:v[1] for k,v in authored.items()})
 def canonical(s):
  price=re.fullmatch(r'([0-9][0-9,]*)원',s)
  if price:return price[1]+' KRW'
  numbered=re.fullmatch(r'(.+?)(\d+)',s)
  if numbered and numbered[1].strip() in english:return english[numbered[1].strip()]+' '+numbered[2]
  for suffix,color in [('레드','Red'),('블루','Blue'),('그린','Green'),('퍼플','Purple'),('블랙','Black'),('화이트','White')]:
   if s.endswith(suffix) and s[:-len(suffix)].strip() in english:return color+' '+english[s[:-len(suffix)].strip()]
  for suffix,word in [('동전','Coin'),('소환','Summon')]:
   if s.endswith(suffix) and s[:-len(suffix)].strip() in english:
    base=english[s[:-len(suffix)].strip()];return base+' Coin' if word=='Coin' else 'Summon '+base
  return english.get(s)
 def english_span(s):
  if not HANGUL.search(s):return s
  value=canonical(s.strip())
  if value is None:raise ValueError('Untranslated English span: '+s)
  leading=s[:len(s)-len(s.lstrip())];trailing=s[len(s.rstrip()):];return leading+clean_span(value,s.strip())+trailing
 def english_source(source):
  if source in authored:return authored[source][1]
  if source in reviewed:return reviewed[source]
  if source in story:return story[source]
  if source in glossary:return glossary[source]
  parts,markers=split(source);result=english_span(parts[0])
  for marker,part in zip(markers,parts[1:]):result=join(result,marker,english_span(part),'en')
  return result
 pivots={s:english_source(s) for s in sources}
 if a.stage=='review':
  (work/'english-pivots.json').write_text(json.dumps(pivots,ensure_ascii=False,indent=2),encoding='utf-8')
  issues=[dict(source=k,english=v) for k,v in pivots.items() if re.search(r'\b(?:fuck\w*|bitch\w*|asshole\w*|dick|pussy|shit\w*)\b',v,re.I) or HANGUL.search(v)]
  (work/'english-review-needed.json').write_text(json.dumps(issues,ensure_ascii=False,indent=2),encoding='utf-8')
  print(json.dumps(dict(english_entries=len(pivots),issues=len(issues),authored=len(authored),reviewed=len(english),existing_companion_titles=len(existing_titles))))
  return
 if a.stage=='targets':
  directory=work/'m2m100';sp=sentencepiece.SentencePieceProcessor(model_file=str(directory/'sentencepiece.bpe.model'))
  model=ctranslate2.Translator(str(directory),device='cpu',compute_type='int8',intra_threads=a.threads,inter_threads=1)
  spans=sorted({s.strip() for text in pivots.values() for part in split(text)[0] for s in authored_spans(part) if s.strip() and re.search('[A-Za-z]',s)},key=lambda s:(len(s),s))
  failures=[]
  for language in ['ja','zh-Hans','es','pt','fr','de','th','id','vi','ko']:
   cache=read(language)
   for key,row in authored.items():
    if '.' not in key:cache[row[1]]=row[LOCALES.index(language)]
   eligible=spans if language!='ko' else sorted({s.strip() for source in sources if source.isascii() for part in split(pivots[source])[0] for s in authored_spans(part) if re.search('[A-Za-z]',s)})
   pending=[s for s in eligible if s not in cache or not numbers_kept(s,cache[s])]
   if a.limit:pending=pending[:a.limit]
   lang='zh' if language=='zh-Hans' else language
   for start in range(0,len(pending),a.batch):
    batch=pending[start:start+a.batch];masked=[mask_numbers(s) for s in batch];tokens=[['__en__']+sp.encode(s,out_type=str)+['</s>'] for s,_ in masked]
    cap=min(512,max(40,max(map(len,tokens))*3+8))
    results=model.translate_batch(tokens,target_prefix=[['__'+lang+'__']]*len(batch),beam_size=1,max_decoding_length=cap,no_repeat_ngram_size=3,max_input_length=1024)
    for source,result,(_,mapping) in zip(batch,results,masked):
     value=sp.decode(result.hypotheses[0][1:]).strip()
     try:value=restore_numbers(value,mapping)
     except ValueError:failures.append(dict(source=source,language=language,value=value));continue
     if not value:raise ValueError('Empty '+language+': '+source)
     cache[source]=value
    save(language,cache);record(language,start+len(batch),len(pending))
  (work/'numeric-target-retries.json').write_text(json.dumps(failures,ensure_ascii=False,indent=2),encoding='utf-8')
  if failures:print('REVIEW numeric target retries: '+str(len(failures)),flush=True)
  return
 target={lang:read(lang) for lang in LOCALES if lang not in ('en','zh-Hant')};traditional=OpenCC('s2twp')
 def target_span(s,language):
  matches=list(IDENTITY.finditer(s))
  if matches:
   result='';offset=0
   for m in matches:result+=target_span(s[offset:m.start()],language)+m.group();offset=m.end()
   return result+target_span(s[offset:],language)
  matches=list(NUMBER.finditer(s))
  if matches:
   result='';offset=0
   for m in matches:result+=target_span(s[offset:m.start()],language)+m.group();offset=m.end()
   return result+target_span(s[offset:],language)
  if not re.search('[A-Za-z]',s):return s
  key=s.strip()
  if key not in target[language]:raise ValueError('Missing '+language+': '+key)
  return s[:len(s)-len(s.lstrip())]+clean_span(target[language][key],key)+s[len(s.rstrip()):]
 def translate(source,language):
  if source in authored:return authored[source][LOCALES.index(language)]
  if source in target_reviewed.get(language,{}):return target_reviewed[language][source]
  if language=='en':return pivots[source]
  if language=='zh-Hant':return traditional.convert(translate(source,'zh-Hans'))
  parts,markers=split(pivots[source]);result=target_span(parts[0],language)
  for marker,part in zip(markers,parts[1:]):result=join(result,marker,target_span(part,language),language)
  return result
 target_reviewed=json.loads((ROOT/'content/locales/reviewed-targets.json').read_text(encoding='utf-8'))
 lines=[];issues=[]
 for source in sources:
  values=[authored[source][0] if source in authored else existing_korean[source] if source in existing_korean else translate(source,'ko') if source.isascii() else source]+[translate(source,lang) for lang in LOCALES[1:]]
  values=[value.replace('\uf0b7','•') for value in values]
  if '%s%s' in source:values=[re.sub(r'%s\s+(?=%s)','%s',value) for value in values]
  for lang,value in zip(LOCALES[1:],values[1:]):
   original=split(source)[1]
   if '%' in original and not any(token.startswith('% ') for token in original):
    # A literal percent followed by prose ("% damage") is not a printf "% d".
    value=re.sub(r'% +(?=[A-Za-z])','%\u00a0',value);values[LOCALES.index(lang)]=value
   if not value:issues.append(dict(source=source,language=lang,value=value,issue='Empty translation'))
   if HANGUL.search(value):issues.append(dict(source=source,language=lang,value=value,issue='Hangul remains'))
   original=split(source)[1];translated=split(value)[1]
   if translated!=original:issues.append(dict(source=source,language=lang,value=value,issue='Control markers changed'))
   # Written ordinals may correctly become digits in another language. Every
   # original numeric literal still has to occur in its original order.
   normalize=lambda s:re.sub('[.,]','',s)
   numbers=iter(normalize(m.group()) for part in split(value)[0] for m in NUMBER.finditer(part))
   if not all(any(found==normalize(m.group()) for found in numbers) for part in split(numeric_source(source))[0] for m in NUMBER.finditer(part)):issues.append(dict(source=source,language=lang,value=value,issue='Original numeric literal lost'))
  lines.append('\t'.join(escaped(v) for v in [source]+values))
 (work/'translation-issues.json').write_text(json.dumps(issues,ensure_ascii=False,indent=2),encoding='utf-8')
 if issues:raise ValueError(str(len(issues))+' translation issues; review output/localization-tools/translation-issues.json')
 (ROOT/'content/locales/game.tsv').write_text('# source\t'+'\t'.join(LOCALES)+'\n'+'\n'.join(lines)+'\n',encoding='utf-8')
 record('catalog',len(sources),len(sources))
if __name__=='__main__':main()
