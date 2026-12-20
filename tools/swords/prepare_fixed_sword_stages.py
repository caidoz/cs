"""Latest user-authored sword footprints; reference guides for necessary redraws."""
from pathlib import Path
import json
from PIL import Image,ImageDraw,ImageFont

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/swords/fixed-stages-v9-20261220'
OLD=ROOT/'content/swords/guided-dual-growth-v8-20261220'
FONT=ROOT/'Resources/fonts/Pretendard-Medium.otf'

def shape(n):
    if n<=10:c,r=1,2
    elif n<=15:c,r=1,3
    elif n==18:c,r=1,4
    elif n==21:return 3,3,[(0,0),(1,0),(2,0),(1,1),(1,2)]
    elif n<=22:c,r=2,2
    elif n==26:c,r=1,5
    elif n<=29:c,r=2,3
    else:c,r=2,4
    return c,r,[(x,y) for y in range(r) for x in range(c)]

TARGETS={16:(88,110),17:(100,114),18:(55,246),19:(108,118),20:(116,120),21:(184,186),22:(124,124),
23:(82,158),24:(90,164),25:(98,170),26:(58,310),27:(108,178),28:(116,183),29:(124,188),
30:(90,208),31:(97,216),32:(104,226),33:(112,236),34:(119,244),35:(124,252)}
MOTIFS={16:'black rune broadsword, red vertical runes and ochre gold guard',17:'rainbow helix blade, purple base and rainbow spiral steps',18:'BLUE blade-on-staff polearm, yellow edge and gold staff pommel, a real long shaft',19:'red black curved demon blade, round red inset jewel',20:'wide gray checker-scale leaf blade, purple short grip',21:'WHOLE TREE sword, flattened spreading green crown above a long twisted brown trunk handle',22:'ivory ochre gold rune tablet sword, silver sun-wheel guard',23:'holy gold triangular sword, blue inset tear motif',24:'dark black blade, red narrow outer rim and gold ornamental ends',25:'silver lion king sword, compact gold lion guard and blue inset',26:'orange-red flame spear blade on LONG gold brown staff, inset red gems near blade only',27:'gray-blue hooked crescent blade, blue dark rounded grip',28:'ivory gold toothed blade and purple dark grip',29:'tapered turquoise turquoise glass blade, gold frame and gold guard',30:'purple crescent-edged blade, gold trim and red guard jewel',31:'jade green sword, restrained gold organic hilt',32:'magenta black framed blade, small skull hilt',33:'substantial BLUE sword blade, two gold winding ribbons, tiny white feather accent ONLY',34:'black blue tech sword, broad blue edge, green recessed inset stripes, gold star grip',35:'black cosmic blade, pale purple silver frame, dark red demon guard'}

def main():
    WORK.mkdir(parents=True,exist_ok=True)
    for sub in ['references','guides','art','grid','extracted']:(WORK/sub).mkdir(exist_ok=True)
    jobs=[];font=ImageFont.truetype(str(FONT),24)
    for stage,ids in [(4,list(range(16,23))),(5,list(range(23,30))),(6,list(range(30,36)))]:
        reference=Image.new('RGBA',(440*len(ids),730),'#314551');guide=reference.copy();rd=ImageDraw.Draw(reference);gd=ImageDraw.Draw(guide)
        for i,n in enumerate(ids):
            old=Image.open(OLD/'art'/f'w0_{n}.png').convert('RGBA');factor=min(1,500/old.height)
            show=old.resize((round(old.width*factor),round(old.height*factor)),Image.Resampling.NEAREST)
            reference.alpha_composite(show,(i*440+(440-show.width)//2,650-show.height));rd=ImageDraw.Draw(reference);rd.text((i*440+16,20),f'ID {n:02}',font=font,fill='#ffe4a1')
            c,r,active=shape(n);x=i*440+(440-c*128)//2;y=650-r*128
            for cx,cy in active:gd.rectangle((x+cx*128,y+cy*128,x+(cx+1)*128-1,y+(cy+1)*128-1),outline='#d2b66f',width=3)
            gd.text((i*440+16,20),f'ID{n:02} {c}x{r} / {len(active)} cells',font=font,fill='#ffe4a1')
        ref=WORK/'references'/f'stage-{stage}.png';g=WORK/'guides'/f'stage-{stage}.png';reference.save(ref);guide.save(g)
        prompt='Production native pixel-art sword redraw for an existing game, exact existing identities in exact order. Make ONE transparent sprite strip, exactly '+str(len(ids))+' separate COMPLETE weapons, huge transparent gutters, one horizontal row, no labels or background. Image1 shows identities/colors to preserve. Image2 gives NEW physical footprint envelopes: this supersedes previous long-slim proportions. Image3 gives in-game restrained flat pixel shading, dark plum outlines,2-3 broad shades, not glossy icons. Uniform pixel grain. Redraw anatomy naturally; NEVER simply stretch or squash old art. Ordinary four-star swords must become naturally compact BROADSWORDS with usable short grips, not long needles shrunk into tiny empty squares. Five-star swords are taller and stronger than normal four-star swords. Six-star swords have fuller blades and more grandeur, increasing gradually. Preserve every identity, material and main color; no repeated recolors. No glow/bloom, detached sparkle or disconnected pieces. Each normal ID within its stage subtly grows in material area and total physical size toward its largest member. Special long polearms18/26 intentionally remain taller than the next ordinary sword. Tree21 is special and has wide crown. Stage envelopes are MAXIMUM bounds, not instructions to stretch/fill every cell.\n'
        for n in ids:
            w,h=TARGETS[n];c,r,a=shape(n)
            prompt+=f'ID{n}: {MOTIFS[n]}. Natural physical target width about{w},height about{h}; envelope {c*64}wide x{r*64}high. '
            if n==21:prompt+='CRITICAL tree silhouette is a T: the WHOLE spreading crown fits ONLY in the TOP horizontal band184wide x58high, twisted trunk HANDLE descends from its middle for126pixels, handle width at most52. Transparent lower left AND lower right quadrants. Top crown must NOT become a tall round ball. Keep crown leafy, not a hammer block. '
            if n in (18,26):prompt+='CRITICAL narrow elongated polearm: keep blade at upper end of a clearly long staff, total width under60, moderate sturdy shaft/grip, NOT an ordinary broad sword or wire hairline pole. '
            if n==33:prompt+='Tiny feathers follow the hilt, do not expand wings or reduce the BLUE central blade. '
            prompt+='\n'
        jobs.append(dict(stage=stage,ids=ids,prompt=prompt,refs=[str(ref),str(g),str(ROOT/'content/weapons/ranged-refine-v2-20261219/actual-hero-style-reference.png')],destination=str(WORK/f'source-stage-{stage}.png')))
    (WORK/'generation-prompts.json').write_text(json.dumps(dict(tool='built-in image_gen',jobs=jobs),ensure_ascii=False,indent=2),encoding='utf-8')
    print(WORK)

if __name__=='__main__':main()
