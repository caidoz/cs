"""Compare release source hashes; changes require an explicit per-file allowlist."""
from pathlib import Path
import argparse,hashlib,json

ROOT=Path(__file__).resolve().parents[2]

def changes(expected,actual,allowed=()):
    allowed=set(allowed)
    return sorted(path for path in expected.keys()|actual.keys()
                  if expected.get(path)!=actual.get(path) and path not in allowed)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--baseline',type=Path,required=True)
    p.add_argument('--allow',action='append',default=[],help='One explicitly authorized repository-relative file; no globs')
    args=p.parse_args();baseline=json.loads(args.baseline.read_text(encoding='utf-8'))
    expected=baseline['files'];paths=set(expected)
    paths.update(path.relative_to(ROOT).as_posix() for path in (ROOT/'Classes').rglob('*') if path.is_file())
    actual={}
    for name in paths:
        file=(ROOT/name).resolve()
        if not file.is_relative_to(ROOT):raise ValueError('Manifest path escapes workspace')
        if file.is_file():actual[name]=hashlib.sha256(file.read_bytes()).hexdigest()
    unexpected=changes(expected,actual,args.allow)
    if unexpected:raise SystemExit('FAIL changes outside release scope:\n'+'\n'.join(unexpected))
    print(f'PASS release source scope: {len(expected)} recorded files; no unapproved changes')

if __name__=='__main__':main()
