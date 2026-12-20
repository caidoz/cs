"""Extend the user-selected B sprite treatment to the entire35-sword catalog."""
from pathlib import Path
import json,shutil
from PIL import Image,ImageDraw,ImageFont
from prepare_fixed_sword_stages import ROOT,FONT,MOTIFS,shape

OLD=ROOT/'content/swords/fixed-stages-v9-20261220'
WORK=ROOT/'content/swords/approved-b-v10-20261220'
EARLY={1:'brown wooden club with ochre gold top band',2:'plain SILVER straight sword with small gold guard and dark red grip',3:'curved brown BONE blade with ochre gold guard',4:'PURPLE twisting spiral blade with ochre gold guard',5:'slender pale BLUE lightning sword and gold blue guard',6:'ivory silver angular broad blade with gold edge and blue jewel',7:'pale blue jagged ICE sword and dark teal hilt',8:'silver icy broad sword with central blue yellow inset and gold guard',9:'pink red demonic pointed sword with ochre gold bottom outline',10:'deep purple straight tapered sword with RED inset lower gem',11:'orange yellow FIRE blade, rectangular ochre gold base',12:'blue CYBER crystal sword with blue facets and silver dark rim',13:'magenta violet undulating plasma blade, small purple gold gem guard',14:'orange red gold sword, gold leaf-pattern short guard and green base',15:'yellow rubber CHICKEN sword, chicken head at top and feet near lower handle'}

def main():
    WORK.mkdir(parents=True,exist_ok=True)
    for s in ['references','guides','art','grid','extracted']:(WORK/s).mkdir(exist_ok=True)
    shutil.copy2(OLD/'compact-five-broad-source.png',WORK/'approved-five-source.png')
    font=ImageFont.truetype(str(FONT),20);jobs=[]
    groups=[('early',list(range(1,16)),5),('special',[18,21],2),('five',list(range(23,30)),7),('six',list(range(30,36)),6)]
    for name,ids,cols in groups:
        rowcount=(len(ids)+cols-1)//cols
        reference=Image.new('RGBA',(cols*340,rowcount*470),'#314551')
        guide=reference.copy();d=ImageDraw.Draw(guide)
        for i,n in enumerate(ids):
            ox=(i%cols)*340;oy=i//cols*470;art=Image.open(OLD/'art'/f'w0_{n}.png').convert('RGBA')
            scale=280/art.height;shown=art.resize((round(art.width*scale),280),Image.Resampling.NEAREST)
            reference.alpha_composite(shown,(ox+(340-shown.width)//2,oy+420-shown.height));rd=ImageDraw.Draw(reference);rd.text((ox+14,oy+14),f'ID{n:02}',font=font,fill='#ffe4a1')
            c,r,active=shape(n);z=min(1.7,350/(r*64));left=ox+(340-c*64*z)/2;top=oy+420-r*64*z
            for x,y in active:d.rectangle((round(left+x*64*z),round(top+y*64*z),round(left+(x+1)*64*z)-1,round(top+(y+1)*64*z)-1),outline='#c6b176',width=2)
            d.text((ox+14,oy+14),f'ID{n:02} {c}x{r} / {len(active)}c',font=font,fill='#ffe4a1')
        ref=WORK/'references'/f'{name}.png';g=WORK/'guides'/f'{name}.png';reference.save(ref);guide.save(g)
        prompt='Production game pixel sprite repaint / precise-object-edit. The user APPROVED Image1 as the final style; extend that EXACT STYLE to all requested other swords. Image1 = approved five4-star sprite designs, copy coarse crisp pixel grain, broad2-3 FLAT shade blocks, dark plum chunky outline, restrained saturated palette, simple readable ornament marks and matte materials. Do not retain old glossy highlights, fine linework, rich metal bevels, noisy antialiasing or realistic gradients. Image2 = identities to preserve in exact ID order; retain each recognizable design, palette, material and weapon type, but simplify rendering like APPROVED Image1. Image3 = new authorized footprint reference, not something to squeeze old pixels into. Redraw naturally with native aspect. Give all sprites a single coherent pixel-art language. Exactly '+str(len(ids))+' complete separated items arranged in '+str(cols)+' columns and '+str(rowcount)+' rows, read left to right then top to bottom. Huge transparent gutters. TRUE transparent background, no labels, captions, frames, grid, shadows or extra objects. All material including black interiors must be opaque. Within ordinary rarity groups increase physical body size gradually across IDs toward the maximum allowed envelope. Smaller early members are allowed; do not make every sprite fill the same box. Long polearm and T-tree forms are explicit exceptions.\n'
        for n in ids:
            c,r,active=shape(n);motif=EARLY[n] if n<=15 else MOTIFS[n]
            prompt+=f'ID{n:02}: {motif}. Footprint maximum {c}x{r}, occupied{len(active)}. '
            if n<=10:prompt+='Slim early sword proportions, entire artwork at most60wide x124high; club starts short and later blades grow. '
            elif n<=15:prompt+='NARROW3-star silhouette: entire weapon width less than0.32 times total height, maximum60wide x188high. Chicken must still be a chicken, with narrow body and visibly long upright pose. '
            elif n==18:prompt+='BLUE and gold blade-on-staff polearm, MAX60wide x252high, long sturdy shaft and modest grip. Keep the blade-on-staff identity. '
            elif n==21:prompt+='Exact T silhouette: low spreading leafy crown184wide x58high; central twisted brown trunk handle at most52wide descends126pixels. Total envelope192x192. All lower side quadrants fully EMPTY; no tall round tree crown. This is a new review asset, never overwrite original runtime tree pixels. '
            elif n==26:prompt+='NARROW flame spear blade-on-staff, MAX60wide x316high, long moderate-width staff and strong orange-red spearhead; not an ordinary wide sword. '
            elif n<=29:prompt+='Natural heavier5-star blade, maximum124wide x188high, increasingly substantial material area, not a thin line. '
            else:prompt+='Tall grand6-star sword, maximum124wide x252high. Strong broad central blade surfaces grow toward final ID35, do not grow decorative wings instead of the blade. '
            if n==33:prompt+='Two gold winding ribbons stay; tiny feather accent hugs lower hilt only. '
            prompt+='\n'
        jobs.append(dict(name=name,ids=ids,columns=cols,prompt=prompt,refs=[str(WORK/'approved-five-source.png'),str(ref),str(g)],destination=str(WORK/f'source-{name}.png')))
    (WORK/'generation-prompts.json').write_text(json.dumps(dict(tool='built-in image_gen',approved_source=str(OLD/'compact-five-broad-source.png'),jobs=jobs),ensure_ascii=False,indent=2),encoding='utf-8')
    print(WORK)

if __name__=='__main__':main()
