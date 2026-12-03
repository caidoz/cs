"""Inspect real Mach-O slices in bundled iOS static archives, without a Mac."""
import argparse,json,struct
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
CPUS={7:'i386',12:'armv7',0x1000007:'x86_64',0x100000c:'arm64'}
def object_info(buf):
 if buf[:4] not in (b'\xcf\xfa\xed\xfe',b'\xce\xfa\xed\xfe'):return None
 wide=buf[0]==0xcf;header=struct.unpack_from('<7I',buf);cpu=header[1];at=32 if wide else 28;platform='unknown'
 for _ in range(header[4]):
  cmd,size=struct.unpack_from('<II',buf,at)
  if size<8 or at+size>len(buf):break
  if cmd==0x32:platform={1:'macOS',2:'iOS',7:'iOS-simulator'}.get(struct.unpack_from('<I',buf,at+8)[0],'other')
  if cmd==0x25:platform='iOS-simulator' if cpu in (7,0x1000007) else 'iOS'
  at+=size
 return {'arch':CPUS.get(cpu,hex(cpu)),'platform':platform}
def archive_info(buf):
 if not buf.startswith(b'!<arch>\n'):return object_info(buf)
 at=8
 while at+60<=len(buf):
  header=buf[at:at+60];size=int(header[48:58].strip());start=at+60
  name=header[:16].decode('ascii',errors='replace').strip()
  skip=int(name[3:]) if name.startswith('#1/') else 0
  found=object_info(buf[start+skip:start+size])
  if found:return found
  at=start+size+(size%2)
 return None
def inspect(path):
 data=path.read_bytes();slices=[]
 magic=struct.unpack_from('>I',data)[0]
 if magic in (0xcafebabe,0xcafebabf):
  n=struct.unpack_from('>I',data,4)[0];at=8
  for _ in range(n):
   if magic==0xcafebabe:cpu,sub,offset,size,align=struct.unpack_from('>5I',data,at);at+=20
   else:cpu,sub,offset,size,align,reserved=struct.unpack_from('>IIQQII',data,at);at+=32
   slices.append(archive_info(data[offset:offset+size]) or {'arch':CPUS.get(cpu,hex(cpu)),'platform':'unknown'})
 else:slices.append(archive_info(data) or {'arch':'unknown','platform':'unknown'})
 return {'library':path.relative_to(ROOT).as_posix(),'slices':slices}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--json',type=Path,default=ROOT/'output/ios-audit/libraries.json');p.add_argument('--require-arm64-simulator',action='store_true');a=p.parse_args()
 libs=[inspect(f) for f in (ROOT/'cocos2d/external').rglob('*.a') if f.parent.name=='ios']
 a.json.parent.mkdir(parents=True,exist_ok=True);a.json.write_text(json.dumps(libs,indent=2),encoding='utf-8')
 for info in libs:print(info['library']+': '+', '.join(s['arch']+'/'+s['platform'] for s in info['slices']))
 print('Arm64 slices present:',sum(any(s['arch']=='arm64' for s in l['slices']) for l in libs),'/',len(libs))
 print('Identified arm64 device platform:',sum(any(s=={'arch':'arm64','platform':'iOS'} for s in l['slices']) for l in libs),'/',len(libs))
 print('Arm64 simulator libraries:',sum(any(s=={'arch':'arm64','platform':'iOS-simulator'} for s in l['slices']) for l in libs),'/',len(libs))
 if a.require_arm64_simulator and any(not any(s=={'arch':'arm64','platform':'iOS-simulator'} for s in l['slices']) for l in libs):raise SystemExit('BLOCKED: rebuild the external libraries for the Apple Silicon iOS Simulator SDK; device arm64 slices cannot be substituted.')
