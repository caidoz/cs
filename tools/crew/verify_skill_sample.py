"""Run real attack-button, native hero-motion and ordered Inspire damage fixtures."""
from pathlib import Path
import argparse, importlib.util, json, re
ROOT=Path(__file__).resolve().parents[2]
def main():
 parser=argparse.ArgumentParser();parser.add_argument('--exe',default='proj.win32/Debug.win32/cs_crew_skill_sample_v2.exe');args=parser.parse_args()
 spec=importlib.util.spec_from_file_location('native_review',ROOT/'tools/items/verify_runtime.py');review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
 review.EXE=(ROOT/args.exe).resolve();results=[]
 for mode,height,reverse in [('hero',1408,False),('buff',1408,False),('combined',1408,False),('combined',1408,True),('combined',850,False)]:
  flags={'CS_CREW_SKILL_SAMPLE':mode,'CS_CREW_SKILL_SAMPLE_TEST':'1'}
  if reverse:flags['CS_CREW_SKILL_SAMPLE_REVERSE']='1'
  folder=f'crew-skill-{mode}-{height}'+('-reverse' if reverse else '')
  review.run(height,flags,folder,'DONE crew skill sample',3)
  trace=(ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf-8')
  row=re.search(r'SAMPLE mode=(\d+) buffer=(-?\d+) recipient=(-?\d+) cells=(\d+) multiplier=(\d+) baseline=(\d+) boosted=(\d+)',trace)
  assert row,trace
  values=list(map(int,row.groups()));expected=1 if mode=='hero' or reverse else 2 if mode=='buff' else 4
  assert values[4]==expected and values[6]==values[5]*expected,values
  if mode!='buff':assert 'PASS NPC requests full native hero skill motion' in trace
  results.append(dict(mode=mode,height=height,reversed_order=reverse,multiplier=values[4],baseline=values[5],recipient_damage=values[6],native_captures=3))
 dest=ROOT/'output/crew-skill-sample';dest.mkdir(parents=True,exist_ok=True)
 (dest/'validation.json').write_text(json.dumps({'status':'passed','results':results},indent=2),encoding='utf-8')
 print('PASS hero calls, 2x and4x native buffs, reverse-order control, complete impacts and both viewport heights')
if __name__=='__main__':main()
