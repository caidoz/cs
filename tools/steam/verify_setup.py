"""Validate the Steam depot guardrails and offline preview VDF generation."""
from pathlib import Path
import argparse
import json
import xml.etree.ElementTree as ET
from package import ROOT,pe_imports,verify,system_dll
from make_vdf import render

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('package',type=Path);a=p.parse_args();content=a.package.resolve()
    verify(content)
    ET.parse(ROOT/'proj.steam/SteamBuild.props');ET.parse(ROOT/'proj.win32/cs.vcxproj')
    imports=pe_imports(ROOT/'proj.steam/runtime/win32/uv.dll')
    assert not any(n.endswith(('140d.dll','based.dll')) for n in imports)
    try:system_dll('vcruntime140d.dll')
    except ValueError:pass
    else:raise AssertionError('Debug CRT must be rejected')
    output=ROOT/'output/steam/vdf-tests'
    example=json.loads((ROOT/'proj.steam/steam-config.example.json').read_text())
    try:render(example,content,output/'invalid')
    except ValueError:pass
    else:raise AssertionError('Unassigned example Steam IDs must be rejected')
    render(dict(app_id=123,windows_depot_id=124,description='Offline VDF test only'),content,output/'preview')
    app=(output/'preview/app_build.vdf').read_text()
    depot=(output/'preview/depot_build_windows.vdf').read_text()
    assert '"Preview" "1"' in app and 'SetLive' not in app and '{{' not in app
    assert '"124"' in app and '"DepotID" "124"' in depot
    assert 'steam_appid.txt' in depot and 'FileExclusion' in depot
    print('PASS Steam setup: opt-in build XML, release libuv, debug-CRT rejection, unassigned ID rejection and offline Preview-only VDF')

if __name__=='__main__':main()
