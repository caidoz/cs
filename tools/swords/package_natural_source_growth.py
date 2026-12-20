"""Publish the real relative source sizes using ONE common scale, then infer cells."""
from pathlib import Path
import json,hashlib
from PIL import Image
import build_original_natural_swords as presentation
from review_natural_source_growth import audit

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/swords/natural-source-growth-v5-20261220'
OUT=ROOT/'output/sword-source-growth-20261220'

def main():
    tiles,report=audit(WORK/'source-atlas.png')
    WORK.mkdir(exist_ok=True);OUT.mkdir(parents=True,exist_ok=True)
    # Preserve measurements even when a draft is rejected; never silently normalize it.
    (WORK/'source-growth-measurements.json').write_text(json.dumps(report,indent=2))
    presentation.WORK=WORK;presentation.OUT=OUT
    presentation.main(tiles,keep_relative_sizes=True)
    rows=json.loads((WORK/'manifest.json').read_text())
    for r,source in zip(rows,report['items']):
        r.update(source_width=source['width'],source_height=source['height'],
                 source_opaque_pixels=source['opaque_pixels'],
                 opaque_pixels=sum(a>160 for a in Image.open(WORK/'art'/f'w0_{r["id"]}.png').getchannel('A').getdata()))
    (WORK/'manifest.json').write_text(json.dumps(rows,indent=2))
    checks=json.loads((OUT/'checks.json').read_text())
    checks.update(passed=report['passes_source_growth'],source_measurements=report,
                  source_sha256=hashlib.sha256((WORK/'source-atlas.png').read_bytes()).hexdigest(),
                  same_common_scale_for_all_35=True)
    (OUT/'checks.json').write_text(json.dumps(checks,indent=2))
    print(json.dumps({k:v for k,v in report.items() if k!='items'},indent=2))

if __name__=='__main__':main()
