"""Draw diagnostic silhouettes for consistent two-arm body mass, not final art."""
import json,math
from PIL import Image,ImageDraw,ImageFont
from build_ranged_dual_study import WORK,ROOT,OLD,FONT

def main():
    folder=WORK/'boomerangs/refined';folder.mkdir(exist_ok=True)
    targets=json.loads((WORK/'authoring-targets.json').read_text())
    bt=[t for t in targets if t['family']=='boomerangs']
    jobs=[];font=ImageFont.truetype(str(FONT),20)
    for row in range(5):
        sheet=Image.new('RGBA',(2800,800),'#314551');d=ImageDraw.Draw(sheet)
        for col in range(7):
            n=row*7+col+1;t=bt[n-1];ox=col*400+200;h=420+12*col;base=710
            # Give vertical blades more material and bent blades less. A common
            # physical mass density avoids repeatedly inflating the next type.
            if t['shape']=='open-bend':points=[(ox-h*.20,base-h*.08),(ox-h*.20,base-h*.73),(ox+h*.25,base-h*.92)]
            else:points=[(ox-h*.06,base-h*.08),(ox+h*.06,base-h*.50),(ox-h*.06,base-h*.92)]
            blank=Image.new('RGBA',(400,800));bd=ImageDraw.Draw(blank)
            pts=[(round(x-col*400),round(y)) for x,y in points]
            # All bodies use the same silhouette area / height squared (~0.20),
            # while keeping blade anatomy and an empty inner quadrant.
            target=.20;best=None
            for thickness in range(25,150):
                test=Image.new('RGBA',(400,800));td=ImageDraw.Draw(test)
                td.line(pts,fill='#b9c6cc',width=thickness,joint='curve')
                for x,y in pts:td.ellipse((x-thickness//2,y-thickness//2,x+thickness//2,y+thickness//2),fill='#b9c6cc')
                bbox=test.getbbox();im=test.crop(bbox);hist=im.getchannel('A').histogram();area=sum(hist[1:])
                err=abs(area/im.height**2-target)
                if best is None or err<best[0]:best=(err,test)
            sheet.alpha_composite(best[1],(col*400,0));d=ImageDraw.Draw(sheet)
            d.text((col*400+12,24),f'ID{n:02} / {t["shape"]}',font=font,fill='#ffe5a1')
        guide=folder/f'body-guide-{row+1}.png';sheet.save(guide)
        prompt='Production pixel-art game sprite edit. Make exactly seven complete isolated boomerangs in one horizontal strip, true transparent background, no labels. Image1 is the seven existing designs in exact order; retain each palette, material, unique edge details and motifs. Image2 is a CORRECTED physical BODY silhouette guide: closely match its filled area and width-to-height proportions, two-arm centerline and robust blade thickness. Keep all seven items isolated with huge gutters. Image3 provides native flat pixel-art shading: 2-3 broad shades, restrained colors, dark plum outline. No glossy gold, bloom, realistic metal or microdetail. CRITICAL: previous skinny vertical blades caused explosive size jumps after wide bent types. Redraw VERTICAL types with broader substantial actual blade surfaces, and BENT types with slimmer balanced blade surfaces. All seven must have nearly equal painted-area/height-squared density about0.20, not broad chunky bent versus skinny bow. Exactly TWO open arms joined at ONE solid bend; deflection 20-35deg for vertical types,60-75deg for bent types (inner angle over90deg). Long near-vertical lower arm and shorter upper-right arm on bent types. Keep large empty lower-right quadrant. No circles, discs, ring holes, U shapes or third arms. Small motif accents must hug the two arms, do not create wings sticking into the empty quadrant. Repaint/redraw to guide anatomy naturally, never just stretch old pixels. Each next ID subtly taller and heavier. IDs '+str(row*7+1)+' through '+str(row*7+7)+'.\n'+'\n'.join(f'ID{t["id"]}: {t["shape"]}; {t["motif"]}' for t in bt[row*7:row*7+7])
        jobs.append(dict(row=row+1,prompt=prompt,refs=[str(WORK/f'boomerangs/source-row-{row+1}.png'),str(guide),str(OLD/'actual-hero-style-reference.png')],destination=str(folder/f'source-row-{row+1}.png')))
    (folder/'generation-prompts.json').write_text(json.dumps(dict(tool='built-in image_gen',jobs=jobs),ensure_ascii=False,indent=2),encoding='utf-8')
    print(folder)

if __name__=='__main__':main()
