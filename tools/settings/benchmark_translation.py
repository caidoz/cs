from pathlib import Path
import json,time,sys
import ctranslate2,sentencepiece
root=Path(__file__).resolve().parents[2];kind=sys.argv[1]
directory=root/'output/localization-tools'/kind
sp=sentencepiece.SentencePieceProcessor(model_file=str(directory/('spiece.model' if kind=='madlad400' else 'sentencepiece.bpe.model')))
t=ctranslate2.Translator(str(directory),device='cpu',compute_type='int8',intra_threads=8,inter_threads=1)
texts=['나무 몽둥이','나무몽둥이','체력','공격력','피해 감소','철제 건틀렛','죽음의 협곡','에너지가 부족합니다.']
rows=json.loads((root/'content/locales/game-source.json').read_text(encoding='utf-8'))['entries'];texts += [x['source'] for x in rows[1700:1756]]
start=time.time()
if kind=='madlad400':r=t.translate_batch([sp.encode('<2en> '+x,out_type=str)+['</s>'] for x in texts],beam_size=1,max_decoding_length=128)
else:r=t.translate_batch([['__ko__']+sp.encode(x,out_type=str)+['</s>'] for x in texts],target_prefix=[['__en__']]*len(texts),beam_size=1,max_decoding_length=128)
output=[sp.decode(x.hypotheses[0][1:] if kind=='m2m100' else x.hypotheses[0]) for x in r]
print(json.dumps(dict(model=kind,seconds=time.time()-start,rows=len(texts),examples=list(zip(texts,output))[:12]),ensure_ascii=True))
