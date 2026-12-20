"""Resolve the latest explicitly approved open-boomerang catalog over old layers."""
from pathlib import Path
import json
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/boomerang-volume-v3-20261220'
INSTALL=ROOT/'output/boomerang-volume-v3-20261220/install.json'
def targets():return set(json.loads(INSTALL.read_text())['selected_targets']) if INSTALL.exists() else set()
def expected(target,fallback):
    if target not in targets():return fallback
    name=target.removeprefix('res/').removeprefix('grid_items-')
    return Image.open(WORK/'runtime'/name).convert('RGBA')
