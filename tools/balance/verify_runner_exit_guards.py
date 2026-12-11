"""Exercise signed Windows process exits against the guards in real QA batches."""
from pathlib import Path
import hashlib,json,re,subprocess,tempfile
root=Path(__file__).resolve().parents[2];out=root/'output/qa-balance-20261211';out.mkdir(exist_ok=True)
results=[]
with tempfile.TemporaryDirectory(prefix='exit-guard-',dir=out) as temporary:
 folder=Path(temporary).resolve();assert folder.is_relative_to(out.resolve()) and folder.name.startswith('exit-guard-')
 for name in ('tools/merge_roulette/test_strategy_balance.cmd','tools/balance/run.cmd'):
  source=root/name;text=source.read_text();assert 'EnableDelayedExpansion' in text
  assert not re.search(r'if\s+errorlevel\s+1\b',text,re.I)
  guard=next(line for line in text.splitlines() if 'if not "!errorlevel!"=="0"' in line)
  guard=re.sub(r'(?:goto failed|exit /b 1)$','exit /b 1',guard)
  for code in (0,1,3,-1073740791,-1073741819):
   child=folder/'child.cmd';child.write_text('@echo off\nexit /b '+str(code)+'\n')
   parent=folder/'parent.cmd';parent.write_text('@echo off\nsetlocal EnableDelayedExpansion\ncall "'+str(child)+'"\n'+guard+'\nexit /b 0\n')
   run=subprocess.run(['cmd','/d','/c',str(parent)],capture_output=True,timeout=10)
   assert run.returncode==(0 if code==0 else 1),(name,code,run.returncode)
   results.append(dict(runner=name,child_exit=code,guard_exit=run.returncode))
 report=dict(passed=True,cases=results,sources={name:hashlib.sha256((root/name).read_bytes()).hexdigest() for name in ('tools/merge_roulette/test_strategy_balance.cmd','tools/balance/run.cmd')},scope='Actual signed child process exits passed through the guards extracted from QA batch sources, including compiler-style failure, abort and access violation codes. No game process is crashed.')
 (out/'runner-exit-guards.json').write_text(json.dumps(report,indent=2))
print('PASS',len(results),'Windows batch exit guards, including signed abort/access violation codes')
