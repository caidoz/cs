"""Browser QA with conspicuously labelled aggregate fixtures, not live metrics.

Serves only on loopback. No external URLs, real credentials or database writes.
"""
from pathlib import Path
from http.server import ThreadingHTTPServer,BaseHTTPRequestHandler
import base64,copy,csv,datetime,hashlib,json,re,threading,time,urllib.parse
from playwright.sync_api import sync_playwright

root=Path(__file__).resolve().parents[2]
out=root/'output/admin'/('browser-'+str(time.time_ns()));out.mkdir(parents=True)
html=(root/'server/go/kpi.html').read_text(encoding='utf-8-sig')
script=re.search(r'<script>([\s\S]*?)</script>',html).group(1)
csp="default-src 'none'; script-src 'sha256-"+base64.b64encode(hashlib.sha256(script.encode()).digest()).decode()+"'; connect-src 'self'; style-src 'unsafe-inline'; img-src 'self' data:; base-uri 'none'; frame-ancestors 'none'; form-action 'none'"
html=html.replace('<body>','<body><div style="padding:8px 18px;background:#614825;color:#fff;font:12px system-ui">QA 예시 데이터 · 운영 서버 / 실제 이용자 지표가 아닙니다.</div>',1)
catalog=[line.split('\t') for line in (root/'content/funnel-events.tsv').read_text(encoding='utf-8').splitlines() if line and not line.startswith('#')][1:]
groups=[('시작·등록',[0,4,5,1,2,3,6]),('전투 조작 습득',[6,7,8,9,10,11,13]),('장비 성장',[14,15]),('성 건설',[16,17,18,19]),('초기 정착',[0,6,11,20,21,22]),('상점·결제',[23,24,25,-1]),('모험 성장',[6,22,47,48,49,50]),('성 전체 확장',[16,17,18,51]),('거너 획득',[52,29,54]),('부메랑헌터 획득',[53,30,55]),('전투 진형 확장',[32,33]),('보스 레이드',[34,35,36]),('실제 공성전',[37,39]),('연습 공성전',[37,38])]
generated='2026-12-12T16:00:00+09:00'
def funnel(days,zero=False):
    size=0 if zero else {1:100,7:700,30:1200,90:2400}[days]
    result=[]
    for name,ids in groups:
        steps=[];prior=0
        for i,index in enumerate(ids):
            key,label=('verified_purchase','서버 검증 결제 완료') if index<0 else (catalog[index][2],catalog[index][3])
            count=int(size*.8*(.76**i))
            steps.append(dict(key=key,label=label,users=count,rate=-1 if i==0 or not prior else count/prior));prior=count
        result.append(dict(name=name,steps=steps))
    events=[dict(key=r[2],label=r[3],users=int(size*(.8-i*.008)),rate=.8-i*.008) for i,r in enumerate(catalog)]
    return dict(days=days,observed_accounts=size,generated=generated,groups=result,events=events,today=[dict(**{**e,'users':int(e['users']*.25)}) for e in events],scope='QA 예시 · 최초 관측 계정 기준 누적 도달. 선행 단계 교집합. 설치 수·동일 세션 퍼널 아님.')
daily=[]
for i in range(30):
    d=datetime.date(2026,11,13)+datetime.timedelta(days=i)
    daily.append(dict(day=d.isoformat(),new=30+i*2,dau=170+i*6+(i%4)*8,payers=5+i%7,orders=6+i%7,revenue=55000+i*1100,arpdau=160+i))
kpi=dict(generated=generated,today='2026-12-12',total_accounts=4200,dau=356,wau=1250,mau=2800,
 retention=[dict(day=d,rate=r,base=b) for d,r,b in [(1,.51,2200),(3,.37,1900),(7,.24,1500),(14,.15,900),(30,-1,0)]],
 retention_days=[1,3,7,14,30],windows=[dict(label='오늘',active=356,payers=8,revenue=86900,arpu=244.1,arppu=10862.5,conversion=8/356),dict(label='최근 7일',active=1250,payers=75,revenue=1180000,arpu=944,arppu=15733.3,conversion=.06),dict(label='최근 30일',active=2800,payers=170,revenue=3550000,arpu=1267.8,arppu=20882.3,conversion=170/2800)],daily=daily,
 cohorts=[dict(day=(datetime.date(2026,12,1)+datetime.timedelta(days=i)).isoformat(),size=60+i,ret=[.52,.38,.25 if i<5 else -1,-1,-1]) for i in range(12)],unpriced_products=[])
mode='normal';requests=[]
class Handler(BaseHTTPRequestHandler):
    def log_message(self,*args):pass
    def do_GET(self):
        path=urllib.parse.urlparse(self.path);requests.append(self.path)
        if self.headers.get('Authorization')!='Basic '+base64.b64encode(b'admin:fixture-only-password').decode():
            self.send_response(401);self.send_header('WWW-Authenticate','Basic realm="admin-test"');self.end_headers();return
        code=200;content='application/json';current=mode
        if path.path in ('/admin/','/admin','/admin/kpi'):
            body=html.encode();content='text/html; charset=utf-8'
        elif current in ('error','unauthorized'):
            code=503 if current=='error' else 401;body=b'{}'
        elif path.path=='/admin/kpi.json':
            value=copy.deepcopy(kpi)
            if current=='empty':
                for key in ('total_accounts','dau','wau','mau'):value[key]=0
                value['daily']=[];value['cohorts']=[];value['retention']=[dict(day=d,rate=-1,base=0) for d in [1,3,7,14,30]]
                for w in value['windows']:
                    for key in ('active','payers','revenue','arpu','arppu','conversion'):w[key]=0
            body=json.dumps(value).encode()
        elif path.path=='/admin/status.json':
            body=json.dumps(dict(schema_ready=current!='schema',collection_enabled=current not in ('schema','disabled'),last_record_day='' if current in ('schema','empty') else '2026-12-12',generated=generated,report_cache_seconds=60,daily_retention_days=90,events=56,timezone='Asia/Seoul')).encode()
        elif path.path=='/admin/funnel.json':
            if current=='schema':code=503;body=b'{}'
            else:
                days=int(urllib.parse.parse_qs(path.query).get('days',['30'])[0])
                if current=='race' and days==7:time.sleep(.6)
                value=funnel(days,current=='empty')
                if current=='xss':value['events'][0]['label']='<img src=x onerror="window.bad=1">'
                body=json.dumps(value).encode()
        else:code=404;body=b'{}'
        self.send_response(code);self.send_header('Content-Type',content);self.send_header('Cache-Control','no-store')
        if content.startswith('text/html'):self.send_header('Content-Security-Policy',csp)
        try:self.end_headers();self.wfile.write(body)
        except ConnectionError:pass

server=ThreadingHTTPServer(('127.0.0.1',0),Handler);threading.Thread(target=server.serve_forever,daemon=True).start()
base=f'http://127.0.0.1:{server.server_port}'
checks=[]
def passed(text):checks.append(text);print('PASS',text,flush=True)
try:
    with sync_playwright() as p:
        browser=p.chromium.launch(headless=True)
        context=browser.new_context(viewport=dict(width=1440,height=1000),http_credentials=dict(username='admin',password='fixture-only-password'),accept_downloads=True)
        page=context.new_page();errors=[];page.on('pageerror',lambda e:errors.append(str(e)))
        page.goto(base+'/admin/?case='+mode);page.wait_for_function("() => document.querySelector('#healthBadge').textContent==='수집 사용' && document.querySelector('#funnelGroup').options.length===14")
        assert page.locator('#overviewCards').inner_text().find('356')>=0
        assert page.locator('#refresh').is_disabled();page.screenshot(path=out/'overview-desktop.png',full_page=True)
        passed('authenticated page runs under hashed CSP and renders overview without external assets')
        before=len([x for x in requests if '.json' in x])
        page.locator('[data-nav=retention]').click();assert 'D30' in page.locator('#retentionCards').inner_text();assert '—' in page.locator('#retentionCards').inner_text()
        page.locator('[data-nav=commerce]').click();assert 'ARPU' in page.locator('#revenueTable').inner_text() and 'ARPPU' in page.locator('#revenueTable').inner_text()
        assert len([x for x in requests if '.json' in x])==before
        passed('retention/ARPU/ARPPU views switch locally; no polling or extra tab requests')
        page.locator('[data-nav=funnels]').click();page.locator('#funnelGroup').select_option(label='성 건설');assert page.locator('#funnelChart .funnel-row').count()==4
        page.screenshot(path=out/'funnel-desktop.png',full_page=True)
        with page.expect_download() as info:page.locator('#exportFunnel').click()
        info.value.save_as(out/'funnel.csv');rows=list(csv.reader((out/'funnel.csv').read_text(encoding='utf-8-sig').splitlines()));assert rows[1][1]=='성 건설' and len(rows)==5
        passed('funnel selection renders four stages and downloads matching aggregate CSV')
        mode='race';page.locator('#funnelDays').select_option('7');page.wait_for_timeout(80);page.locator('#funnelDays').select_option('90')
        page.wait_for_function("() => document.querySelector('#funnelCards').textContent.includes('2,400')");page.wait_for_timeout(700);assert '2,400' in page.locator('#funnelCards').inner_text()
        passed('rapid cohort changes ignore the delayed previous response')
        page.locator('[data-nav=growth]').click();page.locator('[data-open-group="거너 획득"]').click();assert page.locator('#funnelGroup').input_value()=='거너 획득'
        page.locator('[data-nav=collection]').click();page.locator('#signalSearch').fill('name_');assert page.locator('#signalTable tbody tr').count()==3
        passed('growth cards open the matching funnel and signal search filters the stable taxonomy')
        mode='empty';page.goto(base+'/admin/?case='+mode+'#funnels');page.wait_for_function("() => document.querySelector('#healthBadge').textContent.includes('기록 대기')");assert '처음 관측된 계정이 없습니다' in page.locator('#funnelEmpty').inner_text();assert page.locator('#exportFunnel').is_disabled();page.screenshot(path=out/'empty.png',full_page=True)
        mode='disabled';page.goto(base+'/admin/?case='+mode+'#collection');page.wait_for_function("() => document.querySelector('#healthBadge').textContent==='수집 중지'");assert '2026-12-12' in page.locator('#collectionStatus').inner_text();page.screenshot(path=out/'disabled.png',full_page=True)
        mode='schema';page.goto(base+'/admin/?case='+mode+'#funnels');page.wait_for_function("() => document.querySelector('#healthBadge').textContent==='수집 준비 필요'");page.wait_for_function("() => document.querySelector('#globalErrors').textContent.includes('퍼널')");assert page.locator('#exportFunnel').is_disabled()
        passed('no samples, collection disabled, and schema unavailable have distinct states')
        mode='error';page.goto(base+'/admin/?case='+mode)
        page.wait_for_function("() => document.querySelectorAll('#globalErrors .error').length===3")
        page.wait_for_function("() => document.querySelector('#generated').textContent.includes('확인 불가')")
        assert '—' in page.locator('#overviewCards').inner_text()
        page.screenshot(path=out/'error.png',full_page=True)
        mode='unauthorized';page.goto(base+'/admin/?case='+mode);page.wait_for_function("() => document.querySelector('#globalErrors').textContent.includes('인증')")
        passed('server/auth failures never masquerade as zero activity')
        mode='xss';page.goto(base+'/admin/?case='+mode+'#collection');page.wait_for_function("() => document.querySelector('#signalTable').textContent.includes('<img')");assert page.locator('#signalTable img').count()==0;assert page.evaluate('() => window.bad') is None
        passed('report labels render as text, including HTML-shaped input')
        mode='normal';page.set_viewport_size(dict(width=390,height=844));page.goto(base+'/admin/?case='+mode+'#funnels');page.wait_for_function("() => document.querySelector('#funnelGroup').options.length===14")
        for name in ('overview','funnels','growth','commerce','retention','collection'):
            page.locator(f'[data-nav={name}]').click()
            assert page.evaluate('() => document.documentElement.scrollWidth<=innerWidth+1'),name
        page.locator('[data-nav=funnels]').click();page.screenshot(path=out/'mobile.png',full_page=True)
        assert not errors,errors
        passed('all six views fit a 390px viewport with scrollable tables and no JS errors')
        browser.close()
finally:
    server.shutdown();server.server_close()
    (out/'summary.json').write_text(json.dumps(dict(scope=__doc__,checks=checks,fixture_data=True),ensure_ascii=False,indent=2),encoding='utf-8')
print(out)
