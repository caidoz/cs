"""Fork the read-only page catalogue; retain native artwork and source prototype."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'content/pixel-ui-review-20261214'
out.mkdir(exist_ok=True)
s=(ROOT/'content/adaptive-layout-v1/index.html').read_text(encoding='utf-8')
s=s.replace('assets/','../adaptive-layout-v1/assets/')
s=s.replace('</style>','</style><link rel="stylesheet" href="pixel.css">',1)
s=s.replace('</html>','<script src="pixel.js"></script></html>')
(out/'index.html').write_text(s,encoding='utf-8')
print(out/'index.html')
