"""Generate offline target-language editorial candidates; never auto-publish."""
import json,time,sys
from pathlib import Path
import ctranslate2,sentencepiece
root=Path(__file__).resolve().parents[2]
directory=root/'output/localization-tools/madlad400'
sp=sentencepiece.SentencePieceProcessor(model_file=str(directory/'spiece.model'))
model=ctranslate2.Translator(str(directory),device='cpu',compute_type='int8',intra_threads=6,inter_threads=1)
stories=json.loads((root/'content/locales/english-story.json').read_text(encoding='utf-8'))
texts=list(dict.fromkeys(line for value in stories.values() for line in value.split('\n')))
languages=sys.argv[1:] or ['fr','th']
result={};started=time.time()
for language in languages:
 pending=texts[:6] if '--sample' in languages else texts
 if language=='--sample':continue
 translated={}
 for offset in range(0,len(pending),24):
  batch=pending[offset:offset+24]
  outputs=model.translate_batch([sp.encode('<2'+language+'> '+text,out_type=str)+['</s>'] for text in batch],beam_size=2,max_decoding_length=160,no_repeat_ngram_size=3)
  translated.update((text,sp.decode(output.hypotheses[0])) for text,output in zip(batch,outputs))
 result[language]=translated
 print(json.dumps(dict(language=language,rows=len(translated),seconds=time.time()-started)),flush=True)
 (root/'output/localization-tools/story-editorial-candidates.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
