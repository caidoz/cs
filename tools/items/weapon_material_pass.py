"""Resolve a later authorized material-only layer over frozen base catalogs."""
from pathlib import Path
import json
from PIL import Image
import boomerang_volume_pass as boomerang
import body_volume_pass as body
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/material-volume-v2-20261220'
INSTALL=ROOT/'output/weapon-volume-v2-20261220/install.json'
def targets():return (set(json.loads(INSTALL.read_text())['targets']) if INSTALL.exists() else set())|boomerang.targets()|body.targets()
def expected(target,fallback):
    if target in body.targets():return body.expected(target,fallback)
    if target in boomerang.targets():return boomerang.expected(target,fallback)
    if target not in targets():return fallback
    entry=next(e for e in json.loads((WORK/'manifest.json').read_text())['targets'] if e['target']==target)
    return Image.open(ROOT/entry['source']).convert('RGBA')
