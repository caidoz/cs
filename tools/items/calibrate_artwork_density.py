"""One-time user-approved restoration calibration. Never run during normal builds."""
from pathlib import Path
import argparse, json
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser()
p.add_argument('--approved-reference-input', type=Path, required=True)
args = p.parse_args()
shapes = [list(map(int, line.split())) for line in args.approved_reference_input.read_text().splitlines()]
assert len(shapes) == 225
maxw = maxh = 0
rw = rh = -1
density, report = [], []
best = (1e9, -1, '')
for identity, (kind, detail, cols, rows, cells) in enumerate(shapes):
    im = Image.open(ROOT / f'Resources/res/grid_items-grid{identity}.png')
    width, height = im.size
    bounds = im.getchannel('A').point(lambda alpha: 255 if alpha > 32 else 0).getbbox()
    factor = 128 / max(width / cols, height / rows)
    density.append(factor)
    x0, y0, x1, y1 = bounds
    nx = 2 * max(width / 2 - x0, x1 - width / 2) * factor
    ny = 2 * max(height / 2 - y0, y1 - height / 2) * factor
    if nx / cols > maxw:
        maxw, rw = nx / cols, identity
    if ny / rows > maxh:
        maxh, rh = ny / rows, identity
    for available, span, axis in ((cols * 64 - 12, nx, 'width'), (rows * 64 - 12, ny, 'height')):
        if available / span < best[0]:
            best = available / span, identity, axis
    report.append(dict(id=identity, type=kind, detail=detail, columns=cols, rows=rows,
                       cells=cells, width=width, height=height, bounds=bounds, density_factor=factor))
path = ROOT / 'Classes/Data/NativeArtworkScaleReference.h'
text = path.read_text(encoding='utf-8-sig')
text = text[:text.index('// Canonical128')]
text += '// Canonical128 source pixels per authored cell. Export density only.\n'
text += '// Apply one common zoom afterwards. Recalibration requires user approval.\n'
text += f'constexpr float GearPixelsPerCellWidth={maxw:.9f}f,GearPixelsPerCellHeight={maxh:.9f}f;\n'
text += f'constexpr int GearWidthReference={rw},GearHeightReference={rh};\n'
text += f'constexpr float GearZoom={best[0]:.9f}f; // one6px inset at the footprint boundary\n'
text += 'constexpr float GearDensity[225]={' + ','.join(f'{v:.9f}f' for v in density) + '};\n}\n'
path.write_text(text, encoding='utf-8-sig')
out = ROOT / 'output/irregular-restore-baseline/artwork-density.json'
out.parent.mkdir(exist_ok=True)
out.write_text(json.dumps(dict(reference_width=rw, reference_height=rh, zoom=best[0],
                               limiting_item=best[1], limiting_axis=best[2], assets=report), indent=2))
print('Frozen approved reference', best)
