"""Prove second-chance capture on a deliberately crashing disposable stub."""
from pathlib import Path
import json,subprocess,struct,time
root=Path(__file__).resolve().parents[2];base=root/'output/qa-autonomous-5h-20261207';fixture=base/'exception-fixture'
subprocess.run(['cmd','/c','tools\\lobby\\build_exception_fixture.cmd'],cwd=root,check=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
target=subprocess.Popen([str(fixture/'cs.qa5h.asan.exe')],startupinfo=si,creationflags=subprocess.CREATE_NO_WINDOW,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
with (fixture/'watch.log').open('w') as log:
 watcher=subprocess.Popen([str(base/'qa-exception-watch.exe'),str(target.pid),str(fixture)],startupinfo=si,creationflags=subprocess.CREATE_NO_WINDOW,stdout=log,stderr=log)
 try:
  assert watcher.wait(timeout=40)==1,'Watcher should report one deliberate second-chance exception'
  target.wait(timeout=10)
  trace=(fixture/'watch.log').read_text();assert 'SECOND_CHANCE code=e06d7363' in trace and 'dump=1 context=1' in trace,trace
  dumps=list(fixture.glob(f'second-chance-{target.pid}-*.dmp'));assert len(dumps)==1
  data=dumps[0].read_bytes();assert data[:4]==b'MDMP'
  count,directory=struct.unpack_from('<II',data,8);exceptions=[]
  for n in range(count):
   stream,size,offset=struct.unpack_from('<III',data,directory+12*n)
   if stream==6:exceptions.append(struct.unpack_from('<I',data,offset+8)[0])
  assert exceptions==[0xe06d7363],exceptions
  (fixture/'summary.json').write_text(json.dumps(dict(passed=True,synthetic=True,exception_hex='e06d7363',dump=str(dumps[0]),bytes=len(data),scope='Exception watcher self-test only; not a game defect or PVP result'),indent=2))
  print('PASS synthetic second-chance C++ exception produces a readable MDMP exception stream')
 finally:
  if watcher.poll() is None:watcher.terminate();watcher.wait(timeout=5)
  if target.poll() is None:target.terminate();target.wait(timeout=5)
