"""Download still-image UI references for local inspection, with attribution.

Reference images are never copied into game resources.
"""
from pathlib import Path
from html.parser import HTMLParser
from urllib.request import Request, urlopen
from urllib.parse import urljoin
from concurrent.futures import ThreadPoolExecutor
import io, json, re
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/menu-redesign-20261224/references'
SOURCES={
 'clash-royale':'https://support.clashroyale.com/hc/en-us/articles/49484889956251-Shop-Offers',
 'brawl-stars':'https://theriagames.com/brawl-stars/guides/catalog',
 'clash-of-clans':'https://sc-clashofclans.zendesk.com/hc/en-us/articles/49529083044123-The-Blacksmith-Hero-Equipment-Ore',
 'genshin-impact':'https://www.gameuidatabase.com/gameData.php?id=470',
 'honkai-star-rail':'https://clutchpoints.com/gaming/honkai-star-rail-guide-character-light-cones-relics',
 'nikke':'https://nikke.gg/march-2026-developers-note-summary/',
 'arknights':'https://arknights.wiki.gg/wiki/Store',
 'cookie-run-kingdom':'https://progameguides.com/cookie-run-kingdom/best-nutmeg-tiger-cookie-toppings-build-in-cookie-run-kingdom/',
 'afk-journey':'https://m-s-y.com/en/app/review/afk-journey/',
 'marvel-snap':'https://marvelsnapzone.com/custom-card/0/',
 'monster-hunter-wilds':'https://automaton-media.com/en/tips/monster-hunter-wilds-how-to-switch-between-female-and-male-armors-clothes/',
 'destiny-2':'https://www.windowscentral.com/everything-new-eververse-destiny-2-shadowkeep',
}

class Images(HTMLParser):
 def __init__(self):super().__init__();self.items=[]
 def handle_starttag(self,tag,attrs):
  d=dict(attrs)
  if tag=='img':
   for attr in ('src','data-src','data-lazy-src','srcset','data-srcset'):
    v=d.get(attr,'')
    if v:
     if 'srcset' in attr:v=v.split(',')[-1].strip().split(' ')[0]
     self.items.append((v,d.get('alt','')))
  if tag=='meta' and d.get('property')=='og:image':self.items.append((d.get('content',''),'Open Graph'))

def get(url):
 return urlopen(Request(url,headers={'User-Agent':'Mozilla/5.0'}),timeout=25).read()

def collect(pair):
 name,url=pair;folder=OUT/name;folder.mkdir(parents=True,exist_ok=True)
 result={'game':name,'source':url,'images':[]}
 try:
  html=get(url).decode('utf-8',errors='replace');(folder/'source.html').write_text(html,encoding='utf-8')
  parser=Images();parser.feed(html);seen=set()
  for link,alt in parser.items:
   link=urljoin(url,link)
   if link in seen or not link.startswith('http') or '.svg' in link or 'avatar' in link.lower():continue
   seen.add(link)
   try:
    data=get(link)
    with Image.open(io.BytesIO(data)) as im:
     w,h=im.size
     if w<380 or h<200:continue
     index=len(result['images']);file=folder/f'{index:02}.png'
     im.convert('RGB').save(file)
     result['images'].append({'path':file.relative_to(OUT).as_posix(),'url':link,'alt':alt,'size':[w,h]})
    if len(result['images'])>=16:break
   except Exception:continue
 except Exception as e:result['error']=str(e)
 (folder/'sources.json').write_text(json.dumps(result,indent=2,ensure_ascii=False),encoding='utf-8')
 print(name,len(result['images']),result.get('error',''),flush=True)
 return result

if __name__=='__main__':
 OUT.mkdir(parents=True,exist_ok=True)
 with ThreadPoolExecutor(max_workers=4) as pool:results=list(pool.map(collect,SOURCES.items()))
 (OUT/'sources.json').write_text(json.dumps(results,indent=2,ensure_ascii=False),encoding='utf-8')
 body=''.join('<section><h2>'+r['game']+'</h2><a href="'+r['source']+'">Source</a>'+''.join('<figure><img src="'+i['path']+'"><figcaption>'+i['alt']+'</figcaption></figure>' for i in r['images'])+'</section>' for r in results)
 (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>Still image reference desk</title><style>body{background:#101b2e;color:white;font:18px sans-serif;padding:24px}section{margin:40px 0}figure{display:inline-block;width:46%;vertical-align:top;margin:1%}img{width:100%;height:auto}a{color:#92d5ff}</style>'+body,encoding='utf-8')
