// Authoring prototype: navigation/selection only; no account, commerce or battle API.
profiles.splice(0,profiles.length,
 {id:'phone',name:'일반 세로폰 · 배치 기준 640×1387',w:640,h:1387,type:'phone'},
 {id:'flip-flat',name:'Z Flip6 · 펼침 · 1080×2640 비율',w:640,h:1564,type:'phone'},
 {id:'flip-half',name:'Z Flip6 · 반접힘 / 아래 조작',w:640,h:1564,type:'phone'},
 {id:'fold-book',name:'책형 Fold · 세로 펼침',w:884,h:981,type:'fold'},
 {id:'fold-wide',name:'책형 Fold · 가로 펼침',w:1024,h:923,type:'fold'},
 {id:'tablet-wide',name:'태블릿 · 가로',w:1280,h:900,type:'tablet'},
 {id:'tablet-portrait',name:'태블릿 · 세로',w:1024,h:1366,type:'tablet'});
if(!P.some(p=>p.id==='bigpixel'))P.unshift({id:'bigpixel',kind:'bigpixel',title:'BIGPIXEL 시작 로고',group:'start',groupLabel:'시작',native:'lobby'});
S.left=true;S.capacity=32;S.tone='brass';
if(!profiles.some(p=>p.id===S.device))S.device='flip-half';
const combatKinds=['battle','siege','raid','tutorial'];
const dialogKinds=['nickname','news','pause','victory','reward','raid-result','siege-result','gear-detail','merge','enhance','salvage','hero-growth','hero-unlock','crew-detail','room','expansion','repair','product','mail-detail','language','network','maintenance','delete'];
const spriteImage=(key,x,y,w,h,extra='')=>`<image href="${A[key]}" x="${Math.round(x)}" y="${Math.round(y)}" width="${Math.round(w)}" height="${Math.round(h)}" preserveAspectRatio="xMidYMid meet" ${extra}/>`;
function pixelHeader(){return `<header class="pixel-top"><div class="user">${img('hero')}<span>성주<small>Lv.25</small></span></div><div class="wallet"><span>${img('gold')}24,800</span><span>${img('gem')}3,000</span><span>${img('energy')}35</span></div><div class="tools"><button data-go="mail" aria-label="우편함">✉</button><button data-go="settings" aria-label="설정">⚙</button></div></header>`;}
function pixelDock(p){return `<nav class="pixel-dock">${[['shop','상점'],['equipment','장비'],['lobby','모험'],['companions','동료'],['castle','성']].map(([id,n],i)=>`<button data-go="${id}" class="${id===p.id?'selected':''}">${img('nav'+i)}${n}${i===0||i===3?'<i class="dot"></i>':''}</button>`).join('')}</nav>`;}
function pixelScene(p,w,h,home=false){
 const isRaid=p.kind==='raid',isSiege=p.kind==='siege';
 const floor=home?Math.round(Math.min(h*.70,w*1.1+120)):h-164;
 const top=home?140:132;
 const castleH=Math.min(floor-top,w*(home?.80:.92)*630/500),castleW=castleH*500/630;
 const castleX=home?(w-castleW)/2:Math.max(8,w*.025);
 const actor=home?86:96;
 const heroX=home?castleX+castleW*.69:Math.min(w-210,castleX+castleW-6);
 const foeX=w-(isRaid?210:112),foeW=isRaid?210:100,foeH=isRaid?190:76;
 let people='';
 if(isRaid)for(let n=0;n<10;n++)people+=spriteImage(['crew1','crew2','crew3'][n%3],castleX+22+(n%4)*48,floor-castleH+120+Math.floor(n/4)*92,38,58);
 if(!home)people+=spriteImage('crew1',heroX-48,floor-70,44,70)+spriteImage('crew2',heroX-22,floor-74,40,74);
 const castle=spriteImage('castle',castleX,floor-castleH,castleW,castleH);
 const enemy=home?spriteImage('fire',Math.min(w-90,castleX+castleW+10),floor-64,64,64):isSiege?spriteImage('castle',w-190,floor-230,180,230):spriteImage(isRaid?'boss':'enemy',foeX,floor-foeH,foeW,foeH);
 return `<div class="pixel-scene"><div class="scenery" style="height:${floor+24}px;bottom:auto"></div><svg viewBox="0 0 ${w} ${h}" role="img" aria-label="실제 게임 리소스를 사용한 ${home?'로비':'전장'} 구성"><g id="world-rig" transform="translate(${S.pan},0) scale(${S.zoom})">${castle}${people}${spriteImage('hero',heroX,floor-actor+4,actor,actor)}${enemy}${spriteImage('rail',0,floor,w,45)}</g></svg>${home?'<div class="stage-label">모험 지역 · 붕괴한 궤도 · 01 / 15</div>':''}</div>`;
}
function pixelBoard(side=false){
 const dev=profiles.find(x=>x.id===S.device),cols=S.capacity/4;
 const paneW=side?(dev.w-16)/2:dev.w;
 const usableH=side?dev.h-320:dev.h*.5-270;
 const rows=side?cols:4,displayCols=side?4:cols;
 const cell=Math.floor(Math.min((paneW-68-(displayCols-1)*4)/displayCols,(usableH-20-(rows-1)*4)/rows,96));
 const pose=(x,y,w,h)=>side?{x:y,y:cols-x-w,w:h,h:w}:{x,y,w,h};
 const blocks=[{x:0,y:0,w:1,h:2,key:'gear0'},{x:1,y:0,w:1,h:2,key:'gear1'},{x:2,y:0,w:1,h:2,key:'crew1'},{x:3,y:0,w:1,h:2,key:'crew2'},{x:0,y:2,w:1,h:2,key:'gear0'},{x:1,y:2,w:1,h:1,key:'gear8'}];
 return `<div class="pixel-board" style="--cols:${displayCols};--rows:${rows};--cell:${cell}px">${Array.from({length:S.capacity},(_,i)=>{const r=pose(i%cols,Math.floor(i/cols),1,1);return `<div class="cell ${i===S.selected?'active':''}" style="grid-column:${r.x+1};grid-row:${r.y+1}" data-cell="${i}"></div>`;}).join('')}${blocks.map((b,i)=>{const r=pose(b.x,b.y,b.w,b.h);return `<div class="block" data-cell="${b.y*cols+b.x}" draggable="true" style="grid-column:${r.x+1}/span ${r.w};grid-row:${r.y+1}/span ${r.h}">${img(b.key)}<b>★${i>2?2:1}</b></div>`;}).join('')}</div>`;
}
function pixelCombat(p,dev){
 const side=dev.type!=='phone',worldW=side?dev.w*.5:dev.w,worldH=side?dev.h:dev.h*.5-12;
 const heading=p.kind==='raid'?'보스 레이드':p.kind==='siege'?'공성전 · 내 차례':'전투 03 / 15';
 const vitals=`<div class="battle-vitals"><div class="vital"><div class="title"><span>우리 진형</span><span>421 / 421</span></div><span class="bar"><i></i></span><div class="sub">공격 513 · 방어 95</div></div><div class="vital enemy"><div class="title"><span>${p.kind==='raid'?'보스':'적'}</span><span>520 / 800</span></div><span class="bar"><i></i></span><div class="sub">${p.kind==='raid'?'공략 진행 중':'다음 반격 68'}</div></div></div>`;
 const offers=p.kind==='raid'?`<div class="raid-shop"><div class="offers">${['gear0','crew1','crew2'].map((k,i)=>`<article class="offer">${img(k)}<button class="action yellow" data-toast="전투 보급 선택">${[33,120,60][i]}</button></article>`).join('')}</div></div>`:'';
 return `<section class="pixel-combat"><div class="pixel-battleworld">${pixelScene(p,worldW,worldH)}<div class="battle-heading"><div class="counter">${heading}<div class="progress">${Array.from({length:15},(_,i)=>`<i class="${i<3?'on':''}"></i>`).join('')}</div></div><span>${img('gold')} 2,207</span><button data-back aria-label="일시정지">Ⅱ</button></div>${vitals}</div><div class="hinge-band" aria-hidden="true"></div><section class="pixel-console"><div class="console-label"><strong>${p.kind==='raid'?'레이드 진형':'전투 진형'}</strong><button data-capacity>${S.capacity}칸 ↔</button></div><div class="board-space">${pixelBoard(side)}</div>${p.kind==='raid'?offers:`<div class="pixel-reel">${img('gear0')}${img('crew1')}${img('gear0')}</div><div class="pixel-energy">⚡ ${Array.from({length:5},(_,i)=>`<i style="opacity:${i<S.energy?1:.2}"></i>`).join('')}<span>${S.energy}/5</span></div><div class="combat-actions"><button class="action blue" data-toast="대포 준비">대포</button><button class="action" data-toast="진형 공격 준비">공격</button><button class="action yellow" data-spin>룰렛</button></div>`}</section></section>`;
}
function inspection(p){
 let key='',name='',sub='',room='';
 if(p.group==='gear'){key=p.kind==='hero-unlock'?'crew2':'hero';name=p.kind==='hero-unlock'?'거너':'검사';sub='공격 513 · 방어 95';room='armory';}
 if(p.group==='crew'){key=['crew1','crew2','crew3'][S.selected%3];name='보유 동료';sub='스킬 · 성장 효과';room='crew-room';}
 if(p.group==='castle'){key='castle';name='사자왕의 성';sub='시설 · 화력 · 생산';}
 if(!key)return '';
 return `<div class="inspection" ${room?`style="--room:url('${A[room]}')"`:''}>${img(key,key==='castle'?'bigcastle':'')}<p>${name}<small>${sub}</small></p></div>`;
}
function menuContent(p,dev){
 let content=stateBody(p).replaceAll('선택한 장비는 왼쪽에서 크게 확인합니다.','장비를 선택하면 모습과 능력치를 확인합니다.').replaceAll('성 전체의 모습은 왼쪽에서 확인합니다.','다음 성의 전체 모습을 확인합니다.');
 const preview=inspection(p);
 if(preview&&dev.type!=='phone')return `<div class="panel-columns">${preview}<div>${content}</div></div>`;
 return preview+content;
}
function render(){
 const old=document.getElementById('panel-scroll');if(old&&lastRenderedPage)S.scroll[lastRenderedPage]=old.scrollTop;
 const p=P.find(p=>p.id===S.page)||P[0],dev=profiles.find(p=>p.id===S.device)||profiles[0];S.page=p.id;
 app.className=`app pixel ${p.kind} ${dev.id} ${dev.type==='phone'?'compact':''} ${S.tone==='steel'?'steel':''}`;
 app.style.setProperty('--w',dev.w+'px');app.style.setProperty('--h',dev.h+'px');
 let html='';
 if(p.kind==='bigpixel')html=`<div class="logo-screen"><div><img src="../../Resources/res/logo.png" alt=""><strong>BIGPIXEL</strong></div></div>`;
 else if(['title','login','prologue'].includes(p.kind)){
  html=pixelScene(p,dev.w,dev.h,true)+`<div class="pixel-title"><span class="version">ver 1.0.4</span><img class="brand" src="../../Resources/res/hybrid_sd3d-title-logo.png" alt="Castle Survivor"><div class="title-buttons">${p.kind==='prologue'?`<div class="notice">남은 보급품은 얼마 없다.<br>멈추면, 우리는 살아남지 못한다.</div>${action('성을 움직인다','tutorial')}`:`${action('게스트 로그인','nickname')}${action('Google 로그인','nickname','secondary')}${action('Apple 로그인','nickname','secondary')}`}</div></div>`;
 }else if(p.kind==='lobby'){
  html=pixelScene(p,dev.w,dev.h,true)+pixelHeader()+`<div class="event-rail left">${[['attendance','chest0','30일 출석'],['pass','gear1','모험 패스'],['journey','hero','성장 여정']].map(([id,k,n])=>`<button data-go="${id}">${img(k)}${n}</button>`).join('')}</div><div class="event-rail right">${[['packages','pack-starter','첫 출정'],['siege-home','nav4','공성전'],['raid-home','boss','보스 레이드']].map(([id,k,n])=>`<button data-go="${id}">${img(k)}${n}</button>`).join('')}</div><div class="home-start"><span class="castle-name">사자왕의 성</span>${action('전투 시작  ⚡5','prepare','','nav2')}<div class="secondary-row">${action('요새 보급','reward','yellow')}${action('보급 기습','expedition','blue')}</div></div>`+pixelDock(p);
 }else if(combatKinds.includes(p.kind))html=pixelCombat(p,dev);
 else{
  html=`<div class="pixel-backdrop"></div>${pixelHeader()}<section class="pixel-menu"><div class="panel-head"><button data-back aria-label="뒤로">‹</button><h2>${p.title}</h2><button class="x" data-go="lobby" aria-label="닫기">×</button></div><div class="panel-body" id="panel-scroll">${menuContent(p,dev)}</div></section>${pixelDock(p)}`;
 }
 app.innerHTML=html+'<div class="toast" id="toast" role="status"></div>';
 if(p.kind==='lobby'&&dev.type==='phone'){
  const floor=Math.min(dev.h*.70,dev.w*1.1+120);app.querySelector('.home-start').style.top=Math.round(floor+(dev.h-112-floor-220)/2)+'px';
 }
 app.querySelectorAll('.reward-tile').forEach(tile=>{
  const label=tile.querySelector('span').textContent;
  const key=label.includes('골드')?'gold':label.includes('다이아')?'gem':label.includes('재료')?'gear8':label.includes('망치')?'gear1':label.includes('조각')?'hero':label.includes('동료')?'crew1':'chest0';
  tile.innerHTML=`<div class="reward-icon">${img(key)}</div><span>${label}</span>`;
 });
 document.getElementById('page-title').textContent=p.groupLabel+' / '+p.title;
 document.getElementById('page-desc').textContent=dev.id==='flip-half'?'세로 Flip 반접힘: 전장은 위쪽, 전투 조작은 접힘선 아래. 일반 메뉴와 팝업은 중앙에서 넓게 열립니다.':dev.type==='phone'?'세로 화면의 공통 픽셀 UI. 전장은 위쪽, 조작은 아래쪽에 모읍니다.':'로비는 전체 장면, 메뉴·팝업은 중앙 대형 창, 전투는 왼쪽 조작·오른쪽 전장으로 구성합니다.';
 document.getElementById('index-count').textContent=(P.indexOf(p)+1)+' / '+P.length;
 document.querySelectorAll('#routes button').forEach(b=>b.classList.toggle('active',b.dataset.page===p.id));
 document.getElementById('notes').innerHTML=`<strong>검토용 웹 시안 · ${P.length}개 화면</strong><br>기존 게임 리소스와 Neo둥근모를 사용했습니다. 황동/철제 톤, 카드·선택 탭·주요 행동의 규칙을 전 화면에 공통 적용합니다. 글자에는 외곽선과 그림자를 사용하지 않습니다. Flip은 <a href="https://www.samsung.com/uk/business/smartphones/galaxy-z/galaxy-z-flip6-silver-shadow-256gb-sm-f741bzsgeub/">Z Flip6의 1080×2640 규격</a>을 640×1564 논리 좌표로 맞춘 시안입니다. 일반 세로폰 시안은 640×1387입니다. 노치·내비게이션 안전 영역의 실기기 검증 자료는 아닙니다.<br>게임 코드에는 반영하지 않았습니다. 표시된 수치·재화·보상은 배치를 위한 예시이며 구매·지급·전투는 실행하지 않습니다. Flip 반접힘의 게임 조작은 아래쪽에 모이고, 닫기·일시정지 및 일반 메뉴는 전체 화면을 사용합니다.`;
 document.getElementById('hand').textContent=S.tone==='steel'?'톤: 철제':'톤: 황동';document.getElementById('hinge').textContent='16 / 32칸 비교';
 if(old&&document.getElementById('panel-scroll'))document.getElementById('panel-scroll').scrollTop=S.scroll[p.id]||0;
 lastRenderedPage=p.id;fit();window.mockupReady=true;
 if(document.getElementById('gallery').dataset.profile!==dev.id){document.querySelectorAll('#gallery [data-gallery]').forEach(b=>b.querySelector('img').src=`previews/${dev.id}/${b.dataset.gallery}.png`);document.getElementById('gallery').dataset.profile=dev.id;}
}
function showConfirmation(t){S.confirmation=t;const div=document.createElement('div');div.className='modal-shade';div.innerHTML=`<div class="dialog" role="dialog" aria-modal="true"><h2>${t}</h2><p>구성과 필요한 비용을 확인해 주세요.</p><div class="actions"><button class="action secondary" data-dismiss>취소</button><button class="action" data-accept>확인</button></div></div>`;app.append(div);}
function fit(){
 const dev=profiles.find(p=>p.id===S.device)||profiles[0],desk=document.querySelector('.desk');
 const available=Math.max(420,innerHeight-document.querySelector('.review').offsetHeight-140);
 const scale=Math.min(1,(desk.clientWidth-48)/dev.w,S.actualSize?1:available/dev.h);
 const outer=document.getElementById('outer');outer.style.width=dev.w*scale+'px';outer.style.height=dev.h*scale+'px';
 document.getElementById('fit').style.transform=`scale(${scale})`;
}
document.getElementById('device').innerHTML=profiles.map(p=>`<option value="${p.id}">${p.name}</option>`).join('');document.getElementById('device').value=S.device;
document.getElementById('hand').onclick=()=>{S.tone=S.tone==='steel'?'brass':'steel';render();};
document.getElementById('hinge').onclick=()=>{S.capacity=S.capacity===32?16:32;render();};
app.addEventListener('click',e=>{if(e.target.closest('[data-capacity]')){S.capacity=S.capacity===32?16:32;render();}});
let group='';document.getElementById('routes').innerHTML=P.map(p=>{let h=p.group!==group?`<h3>${p.groupLabel}</h3>`:'';group=p.group;return h+`<button data-page="${p.id}">${p.title}</button>`;}).join('');
document.querySelector('.review strong').innerHTML='CASTLE SURVIVOR · 픽셀 UI 전체 시안<small>57개 화면 · 일반폰 / Flip 펼침·반접힘 / Fold / 태블릿 · 게임 코드 미적용</small>';
const zoomButton=document.createElement('button');zoomButton.textContent='화면에 맞춤';zoomButton.onclick=()=>{S.actualSize=!S.actualSize;zoomButton.textContent=S.actualSize?'100% 크기':'화면에 맞춤';fit();};document.querySelector('.review').append(zoomButton);
const catalogueLink=document.createElement('a');catalogueLink.href='all-pages.html';catalogueLink.textContent='전체 57개 모아보기';catalogueLink.style.color='#f0d29a';document.querySelector('.review').append(catalogueLink);
document.getElementById('gallery').innerHTML=P.map(p=>`<button data-gallery="${p.id}"><img loading="lazy" src="previews/${p.id}.png" alt="${p.title}"><b>${p.title}</b><small>${p.groupLabel} · 화면 열기</small></button>`).join('');
window.adaptiveMock={state:S,pages:P,profiles,go,render,setProfile(id){S.device=id;document.getElementById('device').value=id;render();}};
render();
