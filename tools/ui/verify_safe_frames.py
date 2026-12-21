"""Check actual native target translations, dimensions and menu footer margins."""
from pathlib import Path
import hashlib,json
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/ui-frame-review-20261220'
def read(path):return json.loads(path.read_text(encoding='utf-8'))
def main():
 checks=[]
 for height in (851,1069,1280,1408):
  t=max(0,min(1,(height/640-1.33)/.87));top=round(64*t);bottom=round(48*t)
  for scene in ('lobby','battle'):
   after=read(OUT/f'after-phone-{height}'/f'{scene}-touch.json')
   before=read(OUT/f'before-phone-{height}'/f'{scene}-touch.json')
   names=('battle-start','castle-supply','supply-expedition') if scene=='lobby' else ('cannon','formation-attack','roulette','pause')
   for name in names:
    a=next(v for v in after['targets'] if v['name']==name);b=next(v for v in before['targets'] if v['name']==name)
    expected=-top if name=='pause' else bottom
    assert a['w']==b['w'] and a['h']==b['h'] and a['x']==b['x'],(height,scene,name,a,b)
    assert abs(a['top']-b['top']-expected)<.01,(height,scene,name,a,b,expected)
    checks.append(dict(height=height,scene=scene,target=name,shift=expected,unchangedSize=True))
 for height in (851,1408):
  files=list((OUT/f'after-menus-{height}').glob('cycle-000-*.json'));assert len(files)==40
  trace=(OUT/f'after-menus-{height}'/'phases.log').read_text(encoding='utf-8')
  assert 'DONE all-menu native review' in trace and not any(s.startswith(('FAIL','FINDING')) for s in trace.splitlines())
  for path in files:
   data=read(path);assert not data['split']
   if data['case']=='equipment':
    footer=[v for v in data['buttons'] if '합성' in v['label'] or v['label']=='판매'];assert len(footer)==2
    for f in footer:assert f['top']-f['h']>=(0 if height==851 else 48)
 exe=ROOT/'proj.win32/Debug.win32/cs.safe-frame-review.exe'
 report=dict(passed=True,inputChecks=checks,menus=80,findings=0,exe=str(exe.relative_to(ROOT)),sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),knownExistingFailure='adaptive_layout_tests.cpp:164 header centering assertion; also reproduced with HEAD headers in output/adaptive-ui-tests/baseline-result.log',scope='Windows native rendering and Core pointer input; not physical-device notch certification')
 (OUT/'verification.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
 print('PASS 28 unchanged-size control translations, 80 menu navigations, protected footer clearance')
if __name__=='__main__':main()
