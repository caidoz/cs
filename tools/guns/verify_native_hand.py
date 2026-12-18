"""Capture the actual gun attachment and reject collapsed native hand offsets."""
from pathlib import Path
import re, sys, time

root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'tools/items'))
import verify_runtime
verify_runtime.EXE=root/'proj.win32/Debug.win32/cs.exe'
folder='gun-hand/'+str(time.time_ns())
out=root/'output/item-series/runtime'/folder
account=out/'isolated-account';account.mkdir(parents=True)
verify_runtime.run(850,{'CS_GUN_HAND_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE gun hand review',6)
groups={}
pattern=r'GUN motion=(\d+) detail=(\d+) dir=(\d+) part=(\d+) local=([\d.-]+),([\d.-]+) hand=([\d.-]+),([\d.-]+).*zoom=([\d.-]+)'
for line in (out/'gun-hand.log').read_text().splitlines():
    m=re.search(pattern,line)
    assert m,line
    motion,detail,direction,part=map(int,m.groups()[:4])
    lx,ly,hx,hy,zoom=map(float,m.groups()[4:])
    assert abs(abs(hx)-abs(lx*zoom))<.01 and abs(hy-ly*zoom)<.01,line
    assert abs(hx)+abs(hy)>1,line
    groups.setdefault((detail,direction),set()).add((hx,hy))
assert len(groups)==8,groups
assert all(len(positions)>1 for positions in groups.values()),groups
print('PASS four native guns in both directions retain changing CMF hand offsets:',out)
