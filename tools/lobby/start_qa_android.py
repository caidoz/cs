"""Start a private headless AVD under output; never boot the user's AVD data."""
from pathlib import Path
import hashlib,json,os,subprocess,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207/android'
sdk=Path(os.environ['LOCALAPPDATA'])/'Android/Sdk';original=Path.home()/'.android/avd/Medium_Phone.avd/config.ini'
assert original.is_file();digest=hashlib.sha256(original.read_bytes()).hexdigest()
avds=out/'avd';data=avds/'QA_Medium.avd';data.mkdir(parents=True,exist_ok=True)
config=original.read_text(encoding='utf-8');lines=[]
overrides={'AvdId':'QA_Medium','avd.ini.displayname':'QA Five Hour','hw.cpu.ncore':'2','hw.ramSize':'1536','fastboot.forceColdBoot':'yes','fastboot.forceFastBoot':'no'}
for line in config.splitlines():
 key=line.split('=',1)[0]
 if key in overrides:line=key+'='+overrides.pop(key)
 lines.append(line)
lines += [k+'='+v for k,v in overrides.items()]
(data/'config.ini').write_text('\n'.join(lines)+'\n',encoding='utf-8')
(avds/'QA_Medium.ini').write_text('avd.ini.encoding=UTF-8\npath='+str(data)+'\ntarget=android-36.1\n',encoding='utf-8')
env=os.environ.copy();env['ANDROID_AVD_HOME']=str(avds);env['ANDROID_SDK_ROOT']=str(sdk)
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
args=[str(sdk/'emulator/emulator.exe'),'-avd','QA_Medium','-port','5568','-no-window','-no-audio','-no-snapshot','-no-boot-anim','-gpu','swiftshader_indirect','-cores','2','-memory','1536','-dns-server','127.0.0.1']
with (out/'emulator.log').open('w') as log:proc=subprocess.Popen(args,env=env,stdout=log,stderr=log,startupinfo=si)
meta=dict(pid=proc.pid,serial='emulator-5568',command=args,original_config=str(original),original_sha256=digest,status='booting',scope='Isolated emulator, not a physical-device certification')
(out/'runtime.json').write_text(json.dumps(meta,indent=2))
adb=str(sdk/'platform-tools/adb.exe')
try:
 for n in range(180):
  if proc.poll() is not None:raise RuntimeError('Emulator exited '+str(proc.returncode))
  r=subprocess.run([adb,'-s','emulator-5568','shell','getprop','sys.boot_completed'],capture_output=True,text=True,timeout=10)
  if r.returncode==0 and r.stdout.strip()=='1':break
  time.sleep(1)
 else:raise TimeoutError('Private emulator boot')
 for command in (['settings','put','global','airplane_mode_on','1'],['svc','wifi','disable'],['svc','data','disable']):
  subprocess.run([adb,'-s','emulator-5568','shell',*command],capture_output=True,check=True,timeout=15)
 for prop in ('ro.product.cpu.abilist','ro.build.version.sdk','ro.build.version.release'):
  meta[prop]=subprocess.check_output([adb,'-s','emulator-5568','shell','getprop',prop],text=True,timeout=10).strip()
 meta['status']='ready-offline';assert hashlib.sha256(original.read_bytes()).hexdigest()==digest
 print(json.dumps(meta),flush=True)
except Exception:
 meta['status']='failed';raise
finally:(out/'runtime.json').write_text(json.dumps(meta,indent=2))
