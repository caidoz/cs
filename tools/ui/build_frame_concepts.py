"""HTML design studies using native screenshot regions as unchanged artwork."""
from pathlib import Path
import json

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/ui-frame-review-20261220'

def main():
    captures=[]
    for p in sorted((OUT/'after-menus-1408').glob('cycle-000-*.json')):
        data=json.loads(p.read_text(encoding='utf-8'))
        captures.append(dict(name=data['case'],src=p.with_suffix('.png').relative_to(OUT).as_posix()))
    html=(Path(__file__).with_name('frame_concepts.html')).read_text(encoding='utf-8')
    revision=Path(__file__).with_name('frame_concepts_v2.js')
    if revision.exists():
        if (OUT/'index.html').exists() and not (OUT/'index-v1.html').exists():
            (OUT/'index-v1.html').write_bytes((OUT/'index.html').read_bytes())
        html=html.replace('</body>','<script>'+revision.read_text(encoding='utf-8')+'</script></body>')
    revision3=Path(__file__).with_name('frame_concepts_v3.js')
    if revision3.exists():
        if (OUT/'index.html').exists() and not (OUT/'index-v2.html').exists():
            (OUT/'index-v2.html').write_bytes((OUT/'index.html').read_bytes())
        html=html.replace('</body>','<script>'+revision3.read_text(encoding='utf-8')+'</script></body>')
    revision4=Path(__file__).with_name('frame_concepts_v4.js')
    if revision4.exists():
        if (OUT/'index.html').exists() and not (OUT/'index-v3.html').exists():
            (OUT/'index-v3.html').write_bytes((OUT/'index.html').read_bytes())
        html=html.replace('</body>','<script>'+revision4.read_text(encoding='utf-8')+'</script></body>')
    (OUT/'index.html').write_text(html.replace('__CAPTURES__',json.dumps(captures,ensure_ascii=False)),encoding='utf-8')
    print(OUT/'index.html')

if __name__=='__main__':main()
