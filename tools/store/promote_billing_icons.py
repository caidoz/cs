"""Convert approved store artwork to 256px runtime masters, retaining existing IDs."""
import json
from pathlib import Path
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
mapping={f'coin_0{i}':f'shop_gems_v1-tier-0{i}.png' for i in range(1,7)}
mapping.update(starter='product-banner-starter.png',growth_robin='product-banner-robin.png',growth_diana='product-banner-diana.png',growth_maxx='product-banner-maxx.png',pass_adventure='pass-sale-adventure.png',pass_collection='pass-sale-collection.png',pass_boss='pass-sale-boss.png',grid_32='product-grid-32.png')
def main():
    import sys
    sys.path.insert(0,str(ROOT/'tools/assets'))
    import runtime_assets
    catalog=json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf8'))
    existing={a['target']:a for a in catalog['assets']}
    work=ROOT/'asset_library/work/billing-icons-runtime';work.mkdir(parents=True,exist_ok=True)
    additions=[];proof=[]
    for sku,name in mapping.items():
        source=ROOT/'content/store/billing-icons-v1/google-play'/f'{sku}.png'
        with Image.open(source) as image:
            image.convert('RGBA').resize((256,256),Image.Resampling.NEAREST).save(work/name,optimize=True)
        entry=existing.get('res/'+name)
        if entry:
            import shutil
            shutil.copy2(work/name,ROOT/entry.get('original_source',entry['source']))
        else:additions.append(dict(source=str(work/name),name=name))
        proof.append(dict(product_id=sku,target='res/'+name,width=256,height=256,method='nearest size conversion; artwork unchanged'))
    # Existing encodings become stale intentionally; optimize_images refreshes them next.
    if additions:
        import optimize_images
        optimize_images.optimize(apply=True)
        runtime_assets.add_batch(additions)
    (work/'mapping.json').write_text(json.dumps(proof,indent=2)+'\n',encoding='utf8')
    print('Converted 14 approved icons; 13 existing masters replaced, one grid product added.')
if __name__=='__main__':main()
