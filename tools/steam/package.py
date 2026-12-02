"""Stage an isolated Windows depot from the release EXE, PE imports and approved assets."""
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import struct
import sys
from datetime import datetime

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/assets'))
import runtime_assets

def pe_imports(path):
    data=path.read_bytes();pe=struct.unpack_from('<I',data,0x3c)[0]
    if data[pe:pe+4]!=b'PE\0\0':raise ValueError(f'Not a PE executable: {path}')
    machine,sections=struct.unpack_from('<HH',data,pe+4)
    size=struct.unpack_from('<H',data,pe+20)[0];opt=pe+24
    magic=struct.unpack_from('<H',data,opt)[0]
    if machine!=0x14c or magic!=0x10b:raise ValueError(f'Expected x86 release binary: {path.name}')
    def offset(rva):
        for n in range(sections):
            at=opt+size+n*40;virtual,va,raw,ptr=struct.unpack_from('<IIII',data,at+8)
            if va<=rva<va+max(virtual,raw):return ptr+rva-va
        raise ValueError(f'Invalid PE RVA {rva} in {path}')
    rva=struct.unpack_from('<I',data,opt+96+8)[0]
    if not rva:return []
    at=offset(rva);names=[]
    while any(data[at:at+20]):
        name=offset(struct.unpack_from('<I',data,at+12)[0]);end=data.index(0,name)
        names.append(data[name:end].decode('ascii').lower());at+=20
    return names

def system_dll(name):
    if name.startswith(('api-ms-win-','ext-ms-win-')):return True
    if name.startswith(('vcruntime','msvcp','concrt')) and name.endswith('.dll'):
        if name.endswith('d.dll'):raise ValueError(f'Debug CRT is forbidden in the Steam depot: {name}')
        return True
    if name=='ucrtbased.dll':raise ValueError('Debug UCRT is forbidden')
    win=Path(os.environ.get('WINDIR','C:/Windows'))
    return any((win/folder/name).is_file() for folder in ('System32','SysWOW64'))

def package(build_dir,output):
    build_dir=build_dir.resolve();output=output.resolve()
    if not output.is_relative_to(ROOT/'output/steam'):
        raise ValueError('Package destination must be under output/steam')
    exe=build_dir/'CastleSurvivor.exe'
    if not exe.is_file():raise FileNotFoundError('Build the Steam Release profile first: '+str(exe))
    if output.exists():raise FileExistsError('Use a fresh package destination; existing depots are never deleted')
    output.mkdir(parents=True)
    shutil.copy2(exe,output/exe.name)
    fallbacks=[ROOT/'proj.steam/runtime/win32',build_dir,ROOT/'proj.win32/Release.win32']
    queue=[output/exe.name];visited=set();external=set()
    while queue:
        binary=queue.pop();visited.add(binary.name.lower())
        for dependency in pe_imports(binary):
            if dependency in visited:continue
            source=next((folder/dependency for folder in fallbacks if (folder/dependency).is_file()),None)
            if source:
                dest=output/dependency
                if not dest.exists():shutil.copy2(source,dest);queue.append(dest)
            elif system_dll(dependency):external.add(dependency)
            else:raise FileNotFoundError(f'Unresolved native dependency: {dependency} imported by {binary.name}')
    runtime_assets.stage(output/'Resources',False)
    runtime_assets.check(output/'Resources')
    state=output/'Resources.runtime-assets-state.json'
    if state.exists():state.unlink()
    notices=output/'licenses';notices.mkdir()
    for source in sorted((ROOT/'cocos2d/licenses').glob('LICENSE*.txt')):shutil.copy2(source,notices/source.name)
    for source in (ROOT/'proj.steam/runtime/win32').glob('LICENSE*.txt'):shutil.copy2(source,notices/source.name)
    output.with_suffix('.build-info.json').write_text(json.dumps(dict(profile='Steam PC preview',architecture='x86',
        configuration='Release',steam_api_integrated=False,layout='portrait-compatible 1280x720 viewport',
        system_dependencies=sorted(external)),indent=2)+'\n')
    files=[]
    for file in sorted(output.rglob('*')):
        if file.is_file():files.append(dict(path=file.relative_to(output).as_posix(),bytes=file.stat().st_size,
            sha256=hashlib.sha256(file.read_bytes()).hexdigest()))
    output.with_suffix('.manifest.json').write_text(json.dumps(files,indent=2)+'\n')
    verify(output)
    print('PACKAGE '+str(output),flush=True)
    return output

def verify(output):
    output=output.resolve()
    manifest=json.loads(output.with_suffix('.manifest.json').read_text())
    expected={entry['path'] for entry in manifest}
    actual={p.relative_to(output).as_posix() for p in output.rglob('*') if p.is_file()}
    if expected!=actual:raise ValueError(f'Unexpected package files: {actual^expected}')
    for entry in manifest:
        path=output/entry['path']
        if path.name.lower()=='steam_appid.txt' or path.suffix.lower() in ('.pdb','.obj','.ilk','.log','.sqlite','.dat'):
            raise ValueError('Development/save file must not ship: '+entry['path'])
        if hashlib.sha256(path.read_bytes()).hexdigest()!=entry['sha256']:raise ValueError('Package hash mismatch: '+entry['path'])
    for file in [output/'CastleSurvivor.exe']+list(output.glob('*.dll')):
        for name in pe_imports(file):
            if not (output/name).is_file() and not system_dll(name):raise ValueError('Missing DLL: '+name)
    runtime_assets.check(output/'Resources')
    print(f'PASS Steam PC package: {len(actual)} files, x86 release imports, exact allowlist and no test App ID/save/debug files',flush=True)

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build-dir',type=Path,default=ROOT/'output/steam/build/win32/bin')
    parser.add_argument('--output',type=Path)
    parser.add_argument('--verify',type=Path)
    args=parser.parse_args()
    if args.verify:verify(args.verify);return
    package(args.build_dir,args.output or ROOT/'output/steam/packages'/datetime.now().strftime('windows-x86-%Y%m%d-%H%M%S'))

if __name__=='__main__':main()
