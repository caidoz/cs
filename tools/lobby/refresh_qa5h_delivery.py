"""Read-only final executable/archive provenance and packaged resource equality."""
from pathlib import Path
import datetime,hashlib,json,zipfile
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
artifacts=['proj.win32/Debug.win32/cs.exe','proj.win32/Debug.win32/cs.qa5h.asan-final.exe','proj.win32/Debug.win32/cs.qa5h.asan-fallen.exe','proj.android/app/build/outputs/apk/debug/cs-debug.apk','proj.android/app/build/outputs/bundle/debug/cs-debug.aab']
records=[]
for relative in artifacts:
 path=root/relative;records.append(dict(path=relative,bytes=path.stat().st_size,sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
with zipfile.ZipFile(root/artifacts[-2]) as apk:
 base_apk_assets=sum(name.startswith('assets/') and not name.endswith('/') for name in apk.namelist())
with zipfile.ZipFile(root/artifacts[-1]) as archive:
 catalog=json.loads((root/'content/runtime-assets.json').read_text())['assets'];verified=0
 for asset in catalog:
  target=asset['target'];assert archive.read('assets_base/assets/'+target)==(root/'Resources'/target).read_bytes(),target;verified+=1
 assert archive.read('assets_base/assets/locales/game.tsv')==(root/'content/locales/game.tsv').read_bytes()
 abis=sorted({name.split('/')[2] for name in archive.namelist() if name.startswith('base/lib/') and name.endswith('.so')});assert abis==['arm64-v8a'],abis
sources=['Classes/Core.h','Classes/EarlyProgression.h','Classes/HeroRegionFragmentLedger.h','Classes/Func_Item.cpp','Classes/Func_Net.cpp','Classes/Func_MergeRoulette.cpp','Classes/Func_System.cpp','Classes/SiegeOpponentPolicy.h','Classes/MergeSiege.inc','Classes/SiegeOpponentReview.inc','Classes/NativeSkillReplay.inc','Classes/QAPartyProjectiles.inc','content/runtime-assets.json','content/archived-runtime-assets.json','Resources/manifest.tsv','content/locales/game.tsv']
report=dict(updated_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),artifacts=records,all_packaged_resources_equal_local=True,verified_assets=verified,aab_abis=abis,source_sha256={p:hashlib.sha256((root/p).read_bytes()).hexdigest() for p in sources},scope='Debug build/package evidence only. No emulator, physical device, Apple build, signing/release validation, store upload or CDN publication. Fallen-guard fix is instrumented in asan-fallen; asan-final is its earlier comparison. Authored normal rail-boss collision bounds were added later and have direct native functional coverage, not the PVP ASAN soak. Review blocks are debug QA additions only.')
report['packaging']=dict(build_type='debug',base_apk_embedded_assets=base_apk_assets,install_time_asset_pack='assets_base',standalone_apk_install_verified=False,store_release_signing_verified=False)
(out/'delivery-artifacts.json').write_text(json.dumps(report,indent=2));print('PASS source-equal AAB resources',verified,'ABI',abis)
