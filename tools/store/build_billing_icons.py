"""Package dedicated, generated product artwork against the reviewed 14-SKU sheet."""
import argparse,csv,hashlib,json,shutil,zipfile
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2]
BASE=ROOT/'content/store/billing-icons-v1';FINAL=BASE/'google-play';MASTERS=BASE/'masters';REVIEW=BASE/'review'
SHEET=ROOT/'docs/store/play_products_20261206.csv'
def main():
 p=argparse.ArgumentParser();p.add_argument('--imports',type=Path,default=ROOT/'output/billing-icon-imports.json');p.add_argument('--reviewed',action='store_true');args=p.parse_args()
 for folder in (BASE,FINAL,MASTERS,REVIEW):folder.mkdir(parents=True,exist_ok=True)
 rows=[r for r in csv.DictReader(SHEET.open(encoding='utf-8-sig',newline='')) if r['status']=='active'];assert len(rows)==14
 jobs=json.loads((BASE/'source-prompts.json').read_text(encoding='utf8'))['products']
 assert {r['product_id'] for r in rows}=={r['product_id'] for r in jobs}
 imports=json.loads(args.imports.read_text(encoding='utf8')) if args.imports.exists() else {}
 output=[]
 for row in rows:
  sku=row['product_id'];master=MASTERS/f'{sku}.png'
  if sku in imports:
   source=Path(imports[sku]);assert source.exists()
   if source.resolve()!=master.resolve():shutil.copy2(source,master)
  assert master.exists(),sku
  with Image.open(master) as image:
   assert image.width==image.height and image.width>=512,(sku,image.size)
   # Only format/size conversion; generated artwork is not redrawn or composited.
   image.convert('RGBA').resize((512,512),Image.Resampling.NEAREST).save(FINAL/f'{sku}.png',optimize=True,compress_level=9)
  target=FINAL/f'{sku}.png'
  with Image.open(target) as check:
   check.verify()
  with Image.open(target) as check:
   assert check.mode=='RGBA' and check.size==(512,512) and check.getextrema()[3]==(255,255)
  assert target.stat().st_size<1024*1024
  # PNG IHDR colour type 6 means actual 8-bit RGBA, not indexed-palette export.
  assert target.read_bytes()[24:26]==bytes([8,6])
  output.append(dict(product_id=sku,title_ko=row['title_ko'],title_en=row['title_en'],price_krw=int(row['price_krw']),grant=row['server_grant'],file='google-play/'+target.name,master='masters/'+master.name,width=512,height=512,mode='RGBA',bytes=target.stat().st_size,sha256=hashlib.sha256(target.read_bytes()).hexdigest()))
 assert len({r['sha256'] for r in output})==14
 font_path=ROOT/'content/fonts/promotion/Pretendard-Bold.otf'
 font=lambda n:ImageFont.truetype(str(font_path),n)
 sheet=Image.new('RGB',(1120,1380),'#0b1328');d=ImageDraw.Draw(sheet)
 d.text((28,20),'Google Play · 전용 상품 아이콘 14종',font=font(31),fill='#fff0cb')
 d.text((28,59),'512×512 RGBA PNG · 상품 ID별 개별 파일 · 가격은 등록표 기준',font=font(18),fill='#b7c8df')
 small=Image.new('RGB',(840,276),'#0b1328');sd=ImageDraw.Draw(small)
 for i,row in enumerate(output):
  x=(i%4)*280;y=100+(i//4)*320
  icon=Image.open(BASE/row['file']).convert('RGB');sheet.paste(icon.resize((224,224),Image.Resampling.NEAREST),(x+28,y))
  d.text((x+28,y+231),row['title_ko'],font=font(19),fill='#fff0cb')
  d.text((x+28,y+257),row['product_id'],font=font(16),fill='#b7c8df')
  d.text((x+28,y+281),f"{row['price_krw']:,}원",font=font(17),fill='#ffda69')
  sx=(i%7)*120;sy=(i//7)*138;small.paste(icon.resize((64,64),Image.Resampling.NEAREST),(sx+28,sy+12));sd.text((sx+5,sy+86),row['product_id'],font=font(13),fill='white')
 sheet.save(REVIEW/'all-products.png');small.save(REVIEW/'at-64px.png')
 with (BASE/'index.csv').open('w',encoding='utf-8-sig',newline='') as f:
  writer=csv.DictWriter(f,fieldnames=['product_id','title_ko','price_krw','file']);writer.writeheader();writer.writerows({k:r[k] for k in writer.fieldnames} for r in output)
 with zipfile.ZipFile(BASE/'google-play-product-icons.zip','w',zipfile.ZIP_DEFLATED,compresslevel=9) as bundle:
  for row in output:bundle.write(BASE/row['file'],Path(row['file']).name)
 with zipfile.ZipFile(BASE/'google-play-product-icons.zip') as bundle:
  assert bundle.testzip() is None and len(bundle.namelist())==14
 manifest=dict(version=1,date_kst='2026-12-13',generator='built-in image_gen',catalog='docs/store/play_products_20261206.csv',catalog_sha256=hashlib.sha256(SHEET.read_bytes()).hexdigest(),price_reward_review='docs/store/product_review_20261213.json',image_specs_checked=True,visual_review='passed: product contents, no text/price/logo; grid 8x4 and four added cells' if args.reviewed else 'pending',live_console_uploaded=False,products=output)
 (BASE/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf8')
 print(f'PASS {len(output)} unique 512px RGBA PNGs under 1MB; PNG headers, hashes, active SKU mapping and ZIP CRC checked')
 print(BASE)
if __name__=='__main__':main()
