from pathlib import Path
import json,tarfile,hashlib,shutil
root=Path.cwd();cfg=json.loads((root/'reports/production-social-current-job.json').read_text());job=Path(cfg['path']);package=job/'package';package.mkdir(exist_ok=True)
shutil.copy2(root/'output/social-current-release/insamd',package/'insamd')
for name in ('schema.sql','catalog.sql'):shutil.copy2(root/'server'/name,package/name)
(package/'migrations').mkdir(exist_ok=True)
for p in (root/'server/migrations').glob('*.sql'):shutil.copy2(p,package/'migrations'/p.name)
manifest={'binary_sha256':hashlib.sha256((package/'insamd').read_bytes()).hexdigest(),'files':{p.relative_to(package).as_posix():hashlib.sha256(p.read_bytes()).hexdigest() for p in package.rglob('*') if p.is_file()},'schema':20}
(package/'manifest.json').write_text(json.dumps(manifest,indent=2),encoding='utf-8');(package/'deployment.json').write_text(json.dumps(cfg,indent=2),encoding='utf-8')
print(job)
