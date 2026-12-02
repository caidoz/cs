"""Build a self-contained PC layout preview using the game's existing approved artwork."""
from pathlib import Path
import base64
import io
import json
from PIL import Image
from fontTools import subset
from fontTools.ttLib import TTFont

ROOT=Path(__file__).resolve().parents[2]
OUTPUT=ROOT/'output/steam/pc-layout-sample.html'

def main():
    sources={a['target']:ROOT/a['source'] for a in json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf8'))['assets']}
    art={}
    def add(key,name,crop=None,size=None,cut_background=False):
        path=sources.get(name,ROOT/name)
        im=Image.open(path).convert('RGBA')
        if crop:im=im.crop(crop)
        if cut_background:
            # Isolated native audit captures use this exact flat panel colour; preserve subject pixels.
            import numpy as np
            pixels=np.array(im);background=pixels[0,0,:3]
            mask=np.all(pixels[:,:,:3]==background,axis=2);pixels[mask,3]=0
            im=Image.fromarray(pixels)
        if size:im.thumbnail(size,Image.Resampling.NEAREST)
        data=io.BytesIO();im.save(data,format='WEBP',lossless=True)
        art[key]='data:image/webp;base64,'+base64.b64encode(data.getvalue()).decode()
    add('castle','res/portrait-castle-01.png',size=(400,400))
    add('wheel','res/portrait-wheel-01.png')
    add('roulette','res/portrait-ui-05.png',size=(720,240))
    add('turret','res/castle_cannon_v2-atlas.png',(21,12,363,256),size=(128,128))
    add('night','res/portrait-night.png',size=(960,320))
    add('rail','res/portrait-rail-stone.png')
    for n,name in enumerate(('robin','diana','maxx')):add('hero'+str(n),'res/promo-'+name+'-illustration.png')
    add('fire','res/portrait-campfire.png',(0,0,64,64))
    add('card','res/cardBg.png',(0,0,256,332),size=(100,140))
    add('gold','res/portrait-icons.png',(783,437,988,646),size=(36,36))
    add('energy','res/portrait-icons.png',(1153,106,1333,322),size=(36,36))
    add('gem','output/equipment-stats/850/equipment-main.png',(305,14,345,54),size=(36,36),cut_background=True)
    # Native motion audit subjects, with only their flat review-panel backdrop removed for the mockup.
    add('enemy','output/raid-monster-audit/monster-003.png',(20,120,300,435),size=(220,250),cut_background=True)
    add('boss','output/raid-monster-audit/monster-004.png',(20,120,300,435),size=(260,300),cut_background=True)
    for i,column in enumerate((2,0,5,1,3)):
        add('nav'+str(i),'res/bottomMenu.png',(column*128+16,16,column*128+112,112),size=(64,64))
    template=(ROOT/'content/steam/pc-layout.html').read_text(encoding='utf8')
    font=TTFont(sources['fonts/neodgm.ttf']);options=subset.Options();s=subset.Subsetter(options=options)
    s.populate(text=template+'0123456789,./★+');s.subset(font);font.flavor='woff'
    buf=io.BytesIO();font.save(buf)
    html=template.replace('__ASSET_JSON__',json.dumps(art,separators=(',',':'))).replace('__FONT_URI__','data:font/woff;base64,'+base64.b64encode(buf.getvalue()).decode())
    if len(html.encode('utf8'))>=1000000:raise ValueError('Inline preview exceeded the 1 MB limit')
    OUTPUT.parent.mkdir(parents=True,exist_ok=True);OUTPUT.write_text(html,encoding='utf8')
    print(f'PC layout preview: {OUTPUT} ({len(html.encode("utf8")):,} bytes)')

if __name__=='__main__':main()
