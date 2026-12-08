"""Promote the explicit December 8 score/ambience finals and Apple exports."""
from pathlib import Path
import importlib.util
import json
import shutil
import subprocess

ROOT=Path(__file__).resolve().parents[2]

def main():
    spec=importlib.util.spec_from_file_location('assets',ROOT/'tools/assets/runtime_assets.py')
    assets=importlib.util.module_from_spec(spec);spec.loader.exec_module(assets)
    score=json.loads((ROOT/'asset_library/work/fm-score-20261208/score.json').read_text())
    entries=[{'source':str(ROOT/'asset_library/work/fm-score-20261208'/(s['name']+'.ogg')),
              'name':s['name']+'.ogg'} for s in score]
    entries+=json.loads((ROOT/'asset_library/work/natural-ambience-20261208/import.json').read_text())
    catalog=assets.load(); approved={a['target']:a for a in catalog['assets']}
    additions=[]
    for entry in entries:
        source=Path(entry['source']); name=entry['name']; target='res/'+name
        if target not in approved:
            additions.append({'source':str(source),'name':name})
        else:
            shutil.copy2(source,ROOT/approved[target]['source'])
        effect=name.startswith('sfx-')
        apple=source.parent/('ios-'+source.stem+('.wav' if effect else '.m4a'))
        subprocess.run(['ffmpeg','-v','error','-y','-i',str(source),'-c:a',
                        'pcm_s16le' if effect else 'aac',*([] if effect else ['-b:a','160k']),str(apple)],check=True)
        target='res/'+apple.name
        if target not in approved:additions.append({'source':str(apple),'name':apple.name})
        else:shutil.copy2(apple,ROOT/approved[target]['source'])
    if additions:assets.add_batch(additions)
    metadata=[{k:v for k,v in s.items() if k!='notes'} for s in score]
    (ROOT/'content/retro-bgm-score.json').write_text(json.dumps(metadata,indent=2)+'\n',encoding='utf8')
    assets.stage(ROOT/'Resources')

if __name__=='__main__':main()
