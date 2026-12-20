"""Prepare references and size diagrams for image-first ranged artwork authoring."""
from pathlib import Path
import json,math,shutil,sys
import numpy as np
from PIL import Image,ImageDraw,ImageFont

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/dual-growth-v3-20261220'
PREVIOUS=ROOT/'content/weapons/ranged-refine-v2-20261219'
MOTIFS=[
 'brown wood with brass bands','ivory bone tips and red leather binding',
 'dark steel blades with brown wrapped center','silver blades with blue and ochre gold inlays',
 'emerald jade blades with gold edging and teal gem','ochre gold feather-edged blades and blue jewel',
 'black steel with muted gold trim','silver axe-like tips, blue central jewel and gold spine',
 'ivory bat-bone blade edges, dark web texture and red gem','silver blades, blue edge inlays and gold binding',
 'purple obsidian with violet blade tips','orange-red phoenix feather edges with bright yellow core',
 'magenta purple blades with small gold studs','pale blue angular ice crystal blades and blue gem',
 'acid green chitin blades with small purple poison nodes','black steel blue inlay and small gold rivets',
 'red demonic blades with ivory skull clasp','royal blue blades, gold edging and blue diamond clasp',
 'gold spine with red alternating sawteeth','red-orange feathered phoenix blade tips',
 'green enamel gold spine and tiny dragon-head decoration at each of the TWO tips',
 'ochre gold claw-edge blades and bright blue small clasp','swept purple blades with gold edges and red clasp',
 'articulated ochre gold chain-link spine with chunky tip caps, OPEN single chain not an arch',
 'ivory feather-edged blades with gold spine and blue gem','purple obsidian broad blades with violet engraved lines',
 'orange fire-edged steel with gold center clasp','silver crescent-edged blades and purple gold center clasp',
 'cobalt blue crystalline blades with gold scroll edging','dark purple hooked edges and small violet central jewel',
 'ivory gold feather blades with small blue gem clasp','blue upper blade and green-red lower blade joined by gold clasp',
 'black volcanic blades with red lava fissures','blue gold mechanical etched blades with narrow gear details',
 'ivory gold ornate blade pair with small antler accents at center and ruby clasp',
]

def main():
 WORK.mkdir(parents=True,exist_ok=True)
 font=ImageFont.truetype(str(ROOT/'Resources/fonts/Pretendard-Medium.otf'),19)
 sw=json.loads((ROOT/'content/swords/guided-dual-growth-v8-20261220/manifest.json').read_text())
 jobs=[];targets=[]
 oldjobs=json.loads((PREVIOUS/'generation-prompts.json').read_text())['jobs']
 for family in ['guns','boomerangs']:
  folder=WORK/family;folder.mkdir(exist_ok=True)
  for sub in ['references','guides','art','grid','extracted']:(folder/sub).mkdir(exist_ok=True)
  for row in range(5):
   if family=='guns':
    ref=folder/'references'/f'row-{row+1}.png'
    shutil.copy2(PREVIOUS/'references'/f'gun-row-{row+1}.png',ref)
   else:
    old=Image.open(ROOT/'output/ranged-refine-v2-20261219/native-original-w2.png')
    ref=folder/'references'/f'row-{row+1}.png';old.crop((0,row*160,1120,(row+1)*160)).save(ref)
   diagram=Image.new('RGB',(2800,1000),'#243740');d=ImageDraw.Draw(diagram)
   instructions=[]
   for col in range(7):
    n=row*7+col+1;s=sw[n-1];ox=col*400+200;base=900
    if family=='guns':
     old=Image.open(PREVIOUS/'guns/extracted'/f'w1_{n}.png').convert('RGBA');old=old.crop(old.getchannel('A').getbbox())
     opaque=int(np.count_nonzero(np.array(old.getchannel('A'))>160));fill=opaque/(old.width*old.height)
     h=round(s['height']*(.60+.33*(n-1)/34));area=round(s['opaque_pixels']*.68)
     width=round(area/(h*fill));factor=1.15
     dh=round(h*factor);dw=round(width*factor)
     d.rectangle((ox-dw//2,base-dh,ox+dw//2,base),outline='#f0cc80',width=3)
     d.text((col*400+12,28),f'ID {n:02} | H{h} | W~{width}',font=font,fill='#ffe4a1')
     d.text((col*400+12,58),f'painted target {area:,}',font=font,fill='#d4e1ea')
     instructions.append(f'ID{n}: approximate visible height {h}, bounding width {width}, opaque body target {area} (guide envelope only, redraw natural gun anatomy).')
     target=dict(id=n,height_hint=h,area_hint=area,width_hint=width)
    else:
     # Two long arms only. Deflection is less than 90 degrees in BOTH variants.
     bent=n%3==0 or n in (5,8,14,20,26,32,35)
     h=90+8*(n-1)+6*((n-1)//7);factor=1.65;dh=round(h*factor)
     if bent:
      pts=[(ox-round(dh*.2),base),(ox-round(dh*.2),base-round(dh*.78)),(ox+round(dh*.28),base-dh)]
      turn=65.4;mode='open-bend'
     else:
      pts=[(ox-round(dh*.07),base),(ox+round(dh*.07),base-dh//2),(ox-round(dh*.07),base-dh)]
      turn=31.3;mode='vertical'
     d.line(pts,fill='#dbb66d',width=max(10,round(dh*.075)),joint='curve')
     d.text((col*400+12,28),f'ID {n:02} | {mode}',font=font,fill='#ffe4a1')
     d.text((col*400+12,58),f'OPEN / bend {turn:.0f} deg',font=font,fill='#d4e1ea')
     instructions.append(f'ID{n}: {mode}; {MOTIFS[n-1]}; relative height {h}. Follow guide two-arm centerline, no circular/third arm.')
     target=dict(id=n,height_hint=h,shape=mode,centerline_turn_degrees=turn,motif=MOTIFS[n-1])
    targets.append(dict(family=family,**target))
   guide=folder/'guides'/f'row-{row+1}.png';diagram.save(guide)
   common='Use case: precise-object-edit / production game sprite repaint. Make ONE transparent sprite-strip asset, exactly SEVEN separate complete weapons in ONE horizontal row, in exact input order, huge transparent gutters, no text or drawn grid. Crisp native pixel-art clusters with 2-3 flat shades per material, dark plum outlines, restrained ochre gold, no glossy bevels/bloom/realistic metal. Reference 1 is the existing identity/color reference, reference 2 is a size/centerline diagram, reference 3 is mandatory in-game shading. Keep every weapon distinct, not seven recolors. All sources fully opaque inside material, transparent outside; black material must stay opaque. Read all seven silhouettes clearly, no cropping or overlap. '
   if family=='guns':
    prompt=common+'Redraw these original guns preserving each exact barrel count, characteristic receiver, grip, colors and ornaments. Barrels aim upward and handles remain at lower right. Early guns remain compact practical pistols; late guns have longer ornate barrels. The diagram gives physical relative heights and width envelopes; redraw proportions naturally to approach them rather than stretching. Each weapon must grow both actual silhouette height and opaque material area from left to right; do not leave a weak narrow successor. Guns should look somewhat smaller in painted area than corresponding swords. Keep chunky usable receivers but never huge inflated vats or hairline rifles. '+oldjobs[row]['prompt'].split('Order must be exact. ')[-1]+'\n'+ '\n'.join(instructions)
   else:
    prompt=common+'CRITICAL STRUCTURAL REPLACEMENT: Existing reference ring/star/U/crescent body shapes are REJECTED. Keep their materials, motifs and palette, but redesign ALL into TWO-ARM elongated OPEN boomerangs following the diagram. No circles, rings, discs, spirals, closed center holes, U shapes, three/four/six arms or compact round silhouettes. Each has only two elongated blades joined at one solid elbow. Deflection angle between arm centerlines is only 20-35 degrees for vertical type, or 60-75 degrees for bent type (inner angle >90 degrees, more open than a right-angle L). Bent type has a LONG near-vertical lower arm and shorter upper-right sloped arm, leaves a LARGE EMPTY lower-right quadrant. Vertical type fits a tall narrow footprint. Front view without perspective; natural robust blade thickness, no wire-thin stalks. Decoration follows the TWO blade surfaces; wings/antlers stay compact so they never create a radial star or close the gap. Relative physical height and total opaque body area must increase across the seven IDs. '+ '\n'.join(instructions)
   jobs.append(dict(family=family,row=row+1,prompt=prompt,refs=[str(ref),str(guide),str(PREVIOUS/'actual-hero-style-reference.png')],destination=str(folder/f'source-row-{row+1}.png')))
 (WORK/'generation-prompts.json').write_text(json.dumps(dict(tool='built-in image_gen',jobs=jobs),ensure_ascii=False,indent=2),encoding='utf-8')
 (WORK/'authoring-targets.json').write_text(json.dumps(targets,indent=2),encoding='utf-8')
 print(WORK)

if __name__=='__main__':main()
