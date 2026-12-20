"""Export opaque bounds for all225 board equipment images; never alter textures."""
from pathlib import Path
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
def main():
    rows=[]
    for n in range(225):
        im=Image.open(ROOT/f'Resources/res/grid_items-grid{n}.png').convert('RGBA')
        bounds=im.getchannel('A').point(lambda a:255 if a>32 else 0).getbbox()
        assert bounds
        rows.append('{'+','.join(map(str,bounds))+'}')
    (ROOT/'Classes/Data/WeaponCardBounds.h').write_text('// Generated opaque bounds for ALL225 equipment images; board alignment only.\n#pragma once\nnamespace WeaponCardBounds {\nstruct Bounds {int left,top,right,bottom;};\nstatic const Bounds Artwork[225]={\n'+',\n'.join(rows)+'\n};\n}\n')
    print('PASS225 source bounds; no texture or grip changes')
if __name__=='__main__':main()
