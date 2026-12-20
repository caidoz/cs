"""Approved fixed sword stages and the unchanged seven-stage gun geometry."""
SWORD_ORDER = list(range(1,36))
from pathlib import Path
GUN_STAR_ENVELOPES_ACTIVE=(Path(__file__).resolve().parents[2]/'output/diana-flat-v1-20261220/install.json').exists()

def stage(n, sword=False):
    if not sword and GUN_STAR_ENVELOPES_ACTIVE:
        c,r,_=shape(n,False)
        return c*r
    if sword:
        c,r,mask=shape(n,True)
        return mask.bit_count() if mask else c*r
    rank = SWORD_ORDER.index(n) if sword else n-1
    return 2 + rank//5

def shape(n, sword=False):
    if not sword and GUN_STAR_ENVELOPES_ACTIVE:
        if n<=10:return 1,2,0
        if n<=15:return 1,3,0
        if n<=22:return 2,2,0x33
        if n<=29:return 2,3,0
        return 2,4,0
    if sword:
        if n<=10:return 1,2,0
        if n<=15:return 1,3,0
        if n==18:return 1,4,0
        if n==21:return 3,3,0x722
        if n<=22:return 2,2,0x33
        if n==26:return 1,5,0
        if n<=29:return 2,3,0
        return 2,4,0
    cells = stage(n, sword)
    if sword and n == 21:
        return 3,3,0x722
    return {2:(1,2,0x11),3:(1,3,0x111),4:(2,2,0x33),
            5:(2,3,0x133),6:(2,3,0x333),7:(2,4,0x1333),8:(2,4,0x3333)}[cells]

def place(item, cols, rows, mask, cell=37):
    """Author within real occupied cells, retaining aspect and all source pixels."""
    from PIL import Image
    import numpy as np
    import cv2
    width,height=cols*cell,rows*cell
    yy,xx=np.indices((height,width))
    forbidden=(1-((mask >> (((height-1-yy)//cell)*4+xx//cell))&1)).astype('float32')
    for reduction in range(100):
        scale=1-reduction*.01
        art=item.resize((max(1,round(item.width*scale)),max(1,round(item.height*scale))),Image.Resampling.NEAREST)
        if art.width>width or art.height>height:continue
        overlap=cv2.matchTemplate(forbidden,(np.array(art.getchannel('A'))>0).astype('float32'),cv2.TM_CCORR)
        ys,xs=np.where(overlap<.1)
        candidates=[((x+art.width/2-width/2)**2+(y+art.height/2-height/2)**2,int(x),int(y)) for y,x in zip(ys,xs)]
        if candidates:
            _,x,y=min(candidates)
            native=Image.new('RGBA',(width,height));native.alpha_composite(art,(x,y))
            return native,x,y,art.width,art.height
    raise ValueError('Cannot author silhouette within occupied cells')
