from pathlib import Path
import hashlib,json,zipfile
root=Path(__file__).resolve().parents[2];folder=root/'content/onboarding/content-cadence-v2'
data=json.loads((folder/'simulation.json').read_text(encoding='utf8'))
note='\n2026-12-07 추가 QA: 실제 지역 클리어 조각 보상의 하루 3회 제한을 모델에도 반영하고 출처 해시·시나리오·워크북·화면을 재생성했다. 신규 일지/모드/보상량은 계속 미구현 제안이다.\n'
path=folder/'validation.txt';text=path.read_text(encoding='utf8')
if note not in text:path.write_text(text+note,encoding='utf8')
dest=folder/'content-cadence-v2.zip'
with zipfile.ZipFile(dest,'w',zipfile.ZIP_DEFLATED) as archive:
 for file in sorted(folder.rglob('*')):
  if file.is_file() and file!=dest:archive.write(file,file.relative_to(folder))
print('PASS refreshed design archive',hashlib.sha256(dest.read_bytes()).hexdigest())
