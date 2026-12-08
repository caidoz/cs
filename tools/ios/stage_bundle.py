"""Stage only catalog-approved runtime files into an Apple app resource folder.

Keep Xcode's Info.plist, asset catalog, launch storyboard and signature untouched.
Pruning is limited to the runtime-owned res/fonts/sounds/data directories.
"""
import argparse,hashlib,importlib.util,json,os,plistlib,re,shutil,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def stage(bundle,build_pack=True):
 bundle=bundle.resolve()
 if not any(p.suffix=='.app' for p in (bundle,*bundle.parents)):raise ValueError('Destination must be inside a generated .app bundle')
 if bundle==ROOT or bundle.is_relative_to(ROOT/'Resources') or bundle.is_relative_to(ROOT/'asset_library'):
  raise ValueError('Expected a generated Apple app resource directory, not an authoring/runtime source directory')
 subprocess.run([sys.executable,str(ROOT/'tools/store/apply_apple_tls_fix.py'),'--check'],cwd=ROOT,check=True)
 if build_pack:subprocess.run([sys.executable,str(ROOT/'tools/content/build_pack.py')],cwd=ROOT,check=True)
 spec=importlib.util.spec_from_file_location('runtime_assets',ROOT/'tools/assets/runtime_assets.py');assets=importlib.util.module_from_spec(spec);spec.loader.exec_module(assets)
 # Reuse the canonical stager, including its generated C++ image allowlist.
 identity=re.sub(r'[^A-Za-z0-9_.-]','_',os.environ.get('TARGET_NAME','package-test')+'-'+os.environ.get('CONFIGURATION','Debug')+'-'+os.environ.get('SDK_NAME','test'))
 staging=ROOT/'proj.ios_mac/build'/('approved-runtime-'+identity)
 assets.stage(staging,prune=True)
 catalog=assets.load();bundle.mkdir(parents=True,exist_ok=True)
 privacy=ROOT/'proj.ios_mac/ios/PrivacyInfo.xcprivacy'
 with privacy.open('rb') as stream:plistlib.load(stream)
 shutil.copy2(privacy,bundle/'PrivacyInfo.xcprivacy')
 allowed={a['target'] for a in catalog['assets']}
 for entry in catalog['assets']:
  source=staging/entry['target'];dest=bundle/entry['target']
  if not dest.resolve().is_relative_to(bundle):raise ValueError('Bundle path escape: '+entry['target'])
  dest.parent.mkdir(parents=True,exist_ok=True)
  if not dest.exists() or hashlib.sha256(source.read_bytes()).digest()!=hashlib.sha256(dest.read_bytes()).digest():shutil.copy2(source,dest)
 # Remove obsolete runtime files only; Xcode owns all other bundle contents.
 for name in ('res','fonts','sounds','data'):
  folder=bundle/name
  if not folder.resolve().is_relative_to(bundle):raise ValueError('Linked runtime folder escapes app bundle: '+name)
  for file in folder.rglob('*'):
   if file.is_file() and file.relative_to(bundle).as_posix() not in allowed:
    if not file.resolve().is_relative_to(bundle):raise ValueError('Linked file escapes bundle')
    file.unlink()
 # The copied pack/images may be newer than Resources/manifest.tsv. Fingerprint
 # the actual bundle, using the updater's existing FNV-1a format, not SHA/CRC.
 sys.path.insert(0,str(ROOT/'tools/content'));from make_manifest import fnv1a64
 cache_file=staging.with_name(staging.name+'.fnv-cache.json')
 cache=json.loads(cache_file.read_text()) if cache_file.exists() else {}
 manifest=ROOT/'Resources/manifest.tsv'
 headers=[line for line in manifest.read_text(encoding='utf-8').splitlines() if line.startswith(('#','version\t'))] if manifest.exists() else ['#content 1','version\t1']
 lines=[]
 for relative in sorted(allowed):
  if relative.split('/')[0] not in ('data','res','sounds'):continue
  data=(bundle/relative).read_bytes();sha=hashlib.sha256(data).hexdigest()
  if sha not in cache:cache[sha]=f'{fnv1a64(data):016x}'
  lines.append(f'{relative}\t{len(data)}\t{cache[sha]}')
 (bundle/'manifest.tsv').write_text('\n'.join(headers+lines)+'\n',encoding='utf-8')
 cache_file.write_text(json.dumps(cache,sort_keys=True),encoding='utf-8')
 for entry in catalog['assets']:
  if hashlib.sha256((ROOT/entry['source']).read_bytes()).digest()!=hashlib.sha256((bundle/entry['target']).read_bytes()).digest():raise RuntimeError('Stale bundle asset: '+entry['target'])
 print('PASS Apple bundle:',len(allowed),'approved runtime files; Xcode-owned files preserved')
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('--bundle',type=Path);ap.add_argument('--skip-pack',action='store_true',help='Isolated packaging test only');args=ap.parse_args()
 bundle=args.bundle
 if bundle is None:
  if not os.environ.get('TARGET_BUILD_DIR') or not os.environ.get('UNLOCALIZED_RESOURCES_FOLDER_PATH'):raise SystemExit('Run in an Xcode build phase, or supply --bundle for a packaging test')
  bundle=Path(os.environ['TARGET_BUILD_DIR'])/os.environ['UNLOCALIZED_RESOURCES_FOLDER_PATH']
 stage(bundle,not args.skip_pack)
