"""Render SteamPipe PREVIEW scripts; this tool never authenticates, uploads or sets a live branch."""
from pathlib import Path
import argparse
import json
import re
from package import verify

ROOT=Path(__file__).resolve().parents[2]

def render(config,content,output):
    if any(not isinstance(config.get(k),int) or config[k]<=0 for k in ('app_id','windows_depot_id')):
        raise ValueError('Set your assigned positive App ID and Windows Depot ID; example IDs are not uploadable')
    if not (content/'CastleSurvivor.exe').is_file():raise ValueError('Content root must be a verified package')
    verify(content)
    values=dict(APP_ID=str(config['app_id']),WINDOWS_DEPOT_ID=str(config['windows_depot_id']),
        DESCRIPTION=str(config.get('description','Castle Survivor preview')),CONTENT_ROOT=content.resolve().as_posix(),
        BUILD_OUTPUT=(output.resolve()/'cache').as_posix())
    for value in values.values():
        if any(c in value for c in ('"','\n','\r')):raise ValueError('Invalid VDF string')
    output.mkdir(parents=True,exist_ok=True)
    for source in (ROOT/'proj.steam/scripts').glob('*.vdf.in'):
        text=source.read_text()
        for key,value in values.items():text=text.replace('{{'+key+'}}',value)
        if re.search(r'{{[^}]+}}',text):raise ValueError('Unresolved VDF field')
        (output/source.name.removesuffix('.in')).write_text(text,encoding='utf8')
    print('PREVIEW scripts ready: '+str(output))

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--config',type=Path,required=True)
    p.add_argument('--content',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
    render(json.loads(a.config.read_text(encoding='utf8')),a.content,a.output)
