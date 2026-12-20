"""Resolve the latest authorized body material layer without geometry changes."""
import json
from pathlib import Path
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/equipment/body-volume-v2-20261220'
INSTALL=ROOT/'output/body-volume-v2-20261220/install.json'
def targets():return set(json.loads(INSTALL.read_text())['targets']) if INSTALL.exists() else set()
def expected(target,fallback):
    if target not in targets():return fallback
    name=target.removeprefix('res/').removeprefix('grid_items-')
    return Image.open(WORK/'runtime'/name).convert('RGBA')
