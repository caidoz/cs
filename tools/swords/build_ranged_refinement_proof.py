"""Arrange actual native captures; never redraw actors, weapons or gameplay."""
from pathlib import Path
import json
from PIL import Image,ImageDraw
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/ranged-refine-v2-20261219'
def main():
    report=json.loads((OUT/'native-review.json').read_text());source=ROOT/'output/item-series/runtime'/report['reviews'][0]['folder']
    sheet=Image.new('RGB',(1920,1720),'#263538');draw=ImageDraw.Draw(sheet)
    captures=[('01','GUN / EARLY'),('11','GUN / MIDDLE'),('18','GUN / FINAL'),('19','BOOMERANG / EARLY'),('30','BOOMERANG / MIDDLE'),('36','BOOMERANG / FINAL')]
    for i,(n,label) in enumerate(captures):
        x=i%3*640;y=i//3*860
        sheet.paste(Image.open(source/f'ranged-growth-{n}.png').convert('RGB'),(x,y+10));draw.text((x+12,y),label,fill='#ffdf7b')
    sheet.save(OUT/'native-grid-held.png')
    short=Image.new('RGB',(1600,400),'#263538');draw=ImageDraw.Draw(short)
    for row,family in enumerate(['GUN','BOOMERANG']):
        for col,detail in enumerate([1,9,20,29,35]):
            page=(detail-1)//2+1+row*18;im=Image.open(source/f'ranged-growth-{page:02d}.png').convert('RGB')
            top=45 if detail%2 else 405
            cut=im.crop((0,top,640,top+340)).resize((320,170),Image.Resampling.NEAREST)
            x=col*320;y=row*200
            short.paste(cut,(x,y+28));draw.text((x+12,y+8),f'{family} ID{detail:02d} / ACTUAL GAME',fill='#ffdf7b')
    short.save(OUT/'native-growth-samples.png')
    print(OUT/'native-grid-held.png')
if __name__=='__main__':main()
