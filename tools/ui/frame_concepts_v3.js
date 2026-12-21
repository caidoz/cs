// JRPG frame study. All ornament paths are newly authored for this prototype.
const jrpgStyle=document.createElement('style');
jrpgStyle.textContent=`
.phone,.phone.blue{--ink:#f0eee1;--muted:#acbbb8;--edge:#9f947a;--line:#686d66;--paper:rgba(17,32,40,.78);--paper2:rgba(15,31,40,.68);background:radial-gradient(ellipse at 45% 32%,#36505a88,transparent 65%),linear-gradient(135deg,#101d29,#1e3441 50%,#142631)}
.phone .pane{left:10px;width:620px;border:0;border-radius:9px;background:linear-gradient(150deg,#263f48e0,#142732ed 56%,#10222de8);box-shadow:0 8px 20px #0008;overflow:hidden}
.phone .ornament{position:absolute;inset:0;width:100%;height:100%;pointer-events:none;z-index:2;overflow:visible}
.phone .heading{height:64px;left:8px;right:8px;top:5px;border:0;background:linear-gradient(90deg,transparent,#48717b45 50%,transparent);font-size:29px;letter-spacing:3px;color:#f2e9cb;text-shadow:0 2px #071923;font-weight:700}
.phone .heading:after{content:'◆';position:absolute;left:50%;top:46px;transform:translateX(-50%);font-size:10px;color:#d5c19b;text-shadow:0 0 5px #d5c19b66}
.phone .back{left:14px;top:10px;border:1px solid #b1b29b66;border-radius:5px;background:linear-gradient(#52737a66,#112934aa);box-shadow:inset 0 1px #e9e4c366,0 3px #06151c77;font-family:system-ui;color:#fff3d1;text-shadow:0 2px #0009;letter-spacing:0}.phone .close{left:auto;right:14px}
.phone .plate,.phone .listrow{border:1px solid #9aa79544;background:linear-gradient(145deg,#4c65644d,#081b2966);box-shadow:inset 0 1px #e6d8ad22;border-radius:5px}
.phone .plate.stats{border-top:1px solid #bfb29399;border-bottom:1px solid #bfb29388;border-left:0;border-right:0;border-radius:0;background:linear-gradient(90deg,transparent,#54726e2b,transparent)}
.phone .stats strong{font-size:30px;color:#fff6df}.phone .stats small{font-size:17px;color:#b3c1be}.phone .section-label{color:#d7ccaa;letter-spacing:1px}
.phone .tabs{border:0;border-bottom:1px solid #b1ab8555;background:#0a1d282b;border-radius:0;padding:5px 2px;gap:6px}.phone .tab{border-radius:3px;background:linear-gradient(#52666522,#142c351c);border-bottom:2px solid #a69a7344;color:#aebcba;font-size:23px}.phone .tab.selected{border:1px solid #d0b990;box-shadow:inset 0 0 0 2px #13333f,inset 0 -3px #49656b,0 1px #0008;background:linear-gradient(#62838a88,#234c5a);color:#fff3ce}
.phone .card-ring{border:2px solid #9f9c7f;border-radius:5px;box-shadow:0 0 0 1px #0b2026,0 3px #08172088}
.phone .footer{height:128px;background:linear-gradient(#0a1e2999,#16303ae8);border-top:1px solid #b6a77a66;bottom:4px;left:6px;right:6px;border-radius:0 0 5px 5px}
.phone .btn,.phone .btn.cyan{font-family:'Malgun Gothic','Arial Black',sans-serif;font-weight:900;color:#fffdf2;font-size:30px;letter-spacing:-1px;line-height:1.12;text-align:center;paint-order:stroke fill;-webkit-text-stroke:3px #13374d;text-shadow:0 4px 0 #102f43,0 5px 0 #102f43;border:2px solid #075a96;border-radius:12px;background:linear-gradient(#5cdeff 0%,#29bef2 45%,#1bace8 46%,#0786ce 95%);box-shadow:inset 0 4px #d9faff,inset 4px 0 #6ddfff99,inset 0 -5px #0870ac,0 8px #064c7a,0 10px 0 #021f35,0 13px 12px #0005}
.phone .btn:after{content:'';position:absolute;left:9px;right:9px;top:7px;height:40%;border-radius:7px;background:linear-gradient(#ffffff24,#ffffff07);pointer-events:none;z-index:0}.phone .btn .caption{position:relative;z-index:1;white-space:nowrap;display:block}
.phone .btn.yellow{background:linear-gradient(#ffdf64,#ffd143 45%,#ffc32d 46%,#ffb20e);border-color:#bc7816;box-shadow:inset 0 4px #fff7b8,inset 4px 0 #ffe78caa,inset 0 -5px #e5990d,0 8px #9d5f0d,0 10px #593a0e,0 13px 12px #0005;-webkit-text-stroke:3px #6d3b10;text-shadow:0 4px #754215,0 5px #754215}
.phone .btn.secondary{background:linear-gradient(#9faeb8,#657d90 45%,#4c6a82 46%,#355a77);border-color:#24425a;box-shadow:inset 0 4px #d2dce2,inset 0 -5px #2b4a64,0 7px #17344b,0 9px #081c2d,0 12px 9px #0004;-webkit-text-stroke:2.5px #1c3448;text-shadow:0 4px #1c3448}
.phone .btn:active{transform:translateY(5px);box-shadow:inset 0 3px #ffffff88,0 3px #064c7a,0 5px #021f35}
.phone .btn small{font-size:20px;-webkit-text-stroke:2px #29442b;text-shadow:0 2px #0008;letter-spacing:0}
.phone>.surface{border:0;border-radius:9px;background:linear-gradient(#24404cb8,#0c2635d9);box-shadow:0 8px 15px #0005}
.phone .resource>div{border-color:#586c7777;box-shadow:inset 0 2px #0008,0 1px #b8d1d755}.phone .resource .tool{color:#e1e9e9}
.phone .dock{border-color:#8397a3;border-radius:8px;background:linear-gradient(#416a83,#15374e);box-shadow:inset 0 2px #c3cbbc99,0 5px #071a27,0 7px #0004}.phone .dock>div.active{border-color:#c4c8ae;border-radius:4px;background:linear-gradient(#4c94b8,#285e83);box-shadow:inset 0 2px #c6e4e299,0 3px #103047}
.phone .popup-tone{--ink:#514b40;--muted:#8c7b60;--paper2:#ddd0ae;background:radial-gradient(ellipse at 35% 15%,#fffbee,#eadcba 85%);border-radius:9px;border:0;box-shadow:0 9px 0 #10212bcc,0 18px 38px #0008}
.phone .popup-tone .heading{color:#594c32;text-shadow:0 1px #fff9dc;background:linear-gradient(90deg,transparent,#d5bf8855,transparent)}.phone .popup-tone .label{color:#514b40}.phone .popup-tone .minor{color:#8c7b60}.phone .popup-tone .plate{border:1px solid #ad936666;background:#d9c9a155;box-shadow:inset 0 1px #fff6dc99}.phone .popup-tone .section-label{color:#715c37}.phone .popup-tone .back{color:#786341;background:linear-gradient(#fff8df,#d3c19a);border:1px solid #a68a58;box-shadow:inset 0 1px white,0 2px #9d896977}
.phone .popup-tone .heading{position:absolute;display:flex;align-items:center;justify-content:center;left:8px;right:8px;top:5px;height:64px}
.phone[data-menu=lobby]>.surface>.section-label{left:74px!important;width:464px!important;text-align:center}
.phone .popup-tone .reward-label{font-size:22px;color:#66573a;display:block;text-align:center;margin-top:8px}.phone .popup-tone .reward-amount{font-size:25px;color:#433929;font-weight:bold;text-align:center;display:block;margin-top:6px}
.phone .popup-tone .loot-card{position:absolute;border:1px solid #b2a078;border-radius:7px;background:linear-gradient(#fff9e3aa,#d9c9a155);box-shadow:inset 0 1px #fffff3}
.component-strip{display:none}.notes .spec{line-height:2.1}
`;
document.head.appendChild(jrpgStyle);

function cornerScroll(){return `<path d="M12 52 V20 Q12 12 20 12 H55 M19 44 V26 Q19 19 27 19 H44 M12 34 C-1 28 5 7 19 11 C32 15 27 33 17 29 C9 25 16 17 21 22 M31 12 C29 1 49 3 45 14 C42 23 30 18 35 12 M29 35 Q29 24 40 27 Q48 30 44 38 Q39 45 33 40 M11 49 L16 43 L21 49 L16 55 Z M51 11 L57 16 L51 21 L45 16 Z"/>`}
function ornament(w,h,paper=false){const gold=paper?'#9f7f43':'#c1b392',shadow=paper?'#ead6a6':'#34464a';return `<svg class="ornament" viewBox="0 0 ${w} ${h}" preserveAspectRatio="none" aria-hidden="true"><g fill="none" stroke="${shadow}" stroke-width="4"><rect x="6" y="6" width="${w-12}" height="${h-12}" rx="5"/></g><g fill="none" stroke="${gold}" stroke-width="1.35" stroke-linecap="round" stroke-linejoin="round"><rect x="7" y="7" width="${w-14}" height="${h-14}" rx="5"/><path d="M51 13 H${w-51} M13 52 V${h-52} M${w-13} 52 V${h-52} M51 ${h-13} H${w-51}" opacity=".48"/>${cornerScroll()}<g transform="translate(${w} 0) scale(-1 1)">${cornerScroll()}</g><g transform="translate(0 ${h}) scale(1 -1)">${cornerScroll()}</g><g transform="translate(${w} ${h}) scale(-1 -1)">${cornerScroll()}</g><path d="M${w/2-94} 62 H${w/2-28} Q${w/2-14} 62 ${w/2-8} 57 M${w/2+94} 62 H${w/2+28} Q${w/2+14} 62 ${w/2+8} 57"/><path d="M${w/2} 53 L${w/2+7} 60 L${w/2} 67 L${w/2-7} 60 Z" fill="${shadow}"/><path d="M${w/2-28} ${h-12} q28 -15 56 0 M${w/2} ${h-22} l5 5 -5 5 -5 -5 Z"/></g></svg>`}

// New button geometry is part of this review, not a runtime size calibration.
const royalButton=(label,x,y,w=176,h=68,type='')=>`<button class="btn ${type}" style="${pos(x,y,w,h)}"><span class="caption" style="${label==='전투 시작'?'font-size:44px':label==='확인'||label==='공격'?'font-size:36px':''}">${label}</span></button>`;
pane=function(title,body,footer=''){return `<div class="surface pane"><div class="heading"><span class="back">‹</span>${title}<span class="back close">×</span></div>${body}${footer}${ornament(620,1224)}</div>`};

equipment=function(s){let body=`<div class="tabs hero-tabs">${['검사','거너','부메랑헌터'].map((n,i)=>`<div class="tab ${i===0?'selected':''}"><div>${n}<small>${i?'잠김':'Lv.1'}</small></div></div>`).join('')}</div>`;
 body+=crop(s,12,276,616,276,2,142)+div('plate stats',20,424,578,110,'<div><small>전투력</small><strong>956</strong></div><div><small>공격</small><strong>15</strong></div><div><small>방어</small><strong>60</strong></div><div><small>체력</small><strong>60</strong></div>')+text('보유 장비',22,554,350,'section-label')+text('최근 획득 순 ▾',420,557,170,'minor');
 for(let r=0;r<4;r++)for(let c=0;c<6;c++)body+=crop(s,16+c*102,680+r*126,94,116,5+c*102,596+r*124,'card-ring');
 return pane('장비 편성',body,`<div class="footer">${royalButton('일괄 합성',32,16,232,88)}${royalButton('판매',386,28,176,68,'secondary')}</div>`)
};
crew=function(s){let body=crop(s,12,236,616,124,2,72)+text('출전 동료  ·  2 / 3칸',24,244,560,'section-label');
 for(let i=0;i<3;i++)body+=royalButton(i===2?'잠김':'동료 선택',16+i*198,292,176,68,i===2?'secondary':'cyan');
 body+=text('보유 동료',22,390,560,'section-label');for(let r=0;r<4;r++)for(let c=0;c<4;c++)body+=crop(s,27+c*148,430+r*190,122,178,19+c*148,436+r*186,'card-ring');return pane('동료 편성',body)
};
lobby=function(s){let body=`<img class="bg-native" src="${s}" style="clip-path:inset(0 0 478px 0)">`;
 body+=div('surface',14,930,612,306,text('새싹 마차',24,20,550,'section-label')+royalButton('자원 수령',26,72,176,68)+royalButton('원정',406,72,176,68)+text('보급 준비 완료',26,154,250,'minor')+text('⚡ 10',464,154,100,'minor')+ornament(612,306));
 return body+royalButton('전투 시작',168,1096,304,128,'yellow')+dock(2)
};
battle=function(s){return `<img class="bg-native" src="${s}" style="clip-path:inset(0 0 620px 0)">`+div('surface',12,788,616,570,ornament(616,570))+div('plate stats',28,800,584,42,'<div>⚔ 100</div><div>🛡 60</div><div>♥ 60/60</div>')+crop(s,160,852,320,256,160,850,'card-ring')+crop(s,140,1120,360,124,140,1112)+div('plate',176,1242,288,14,'<div style="height:100%;border-radius:6px;background:#ffce3f"></div>')+royalButton('대포',24,1276,176,72)+royalButton('공격',216,1264,208,84,'yellow')+royalButton('룰렛',440,1276,176,72)};

function coinIcon(){return `<svg width="74" height="74" viewBox="0 0 74 74"><defs><linearGradient id="gold" x2=".2" y2="1"><stop stop-color="#ffeab1"/><stop offset=".4" stop-color="#f9c243"/><stop offset="1" stop-color="#bd7b19"/></linearGradient></defs><circle cx="37" cy="39" r="29" fill="#95601d"/><circle cx="37" cy="35" r="29" fill="url(#gold)" stroke="#8d5e23" stroke-width="2"/><circle cx="37" cy="35" r="23" fill="none" stroke="#ffe19b" stroke-width="2"/><path d="M37 16 41 28 54 29 44 38 47 52 37 44 26 52 30 38 20 29 33 28Z" fill="#b77d27" stroke="#ffdfa1"/></svg>`}
reward=function(){let s=phoneSrc('lobby');let body=`<img class="bg-native" src="${s}">`+div('',0,0,640,1408,'<div style="position:absolute;inset:0;background:#06121ac9"></div>');
 let inside=`<div class="heading">모험의 보상<span class="back close">×</span></div>`+text('획득한 보상을 확인하세요',64,98,440,'minor');
 inside+=`<div class="loot-card" style="${pos(34,162,150,230)}"><div style="text-align:center;margin-top:34px">${coinIcon()}</div><span class="reward-label">골드</span><span class="reward-amount">2,200</span></div>`;
 inside+=div('loot-card',200,162,150,230,crop(src('equipment'),16,680,94,116,27,16,'card-ring')+`<span class="reward-label" style="margin-top:148px">장비</span><span class="reward-amount">1개</span>`);
 inside+=div('loot-card',366,162,150,230,crop(src('shop-treasure'),28,394,168,152,-10,2)+`<span class="reward-label" style="margin-top:148px">보물상자</span><span class="reward-amount">1개</span>`);
 inside+=royalButton('확인',176,452,208,88)+ornament(560,606,true);
 return body+div('surface popup-tone',40,414,560,606,inside)
};

const renderBeforeJrpg=render;
render=function(){
 renderBeforeJrpg();
 const phone=document.querySelector('#proposal .phone');
 phone.querySelectorAll('.btn').forEach(el=>{
  const w=parseFloat(el.style.width),h=parseFloat(el.style.height);
  if(h<68){
   if(w<=176){el.style.height='68px';el.style.top=(parseFloat(el.style.top)-10)+'px'}
   else{el.style.left=(parseFloat(el.style.left)+(w-208)/2)+'px';el.style.width='208px';el.style.height='80px';el.style.top=(parseFloat(el.style.top)-12)+'px'}
  }
 });
 // The remaining menu templates share the same decorated outer shell.
 phone.querySelectorAll('.btn:not(:has(.caption))').forEach(el=>{
  const caption=document.createElement('span');caption.className='caption';caption.innerHTML=el.innerHTML;el.innerHTML='';el.appendChild(caption);
 });
 phone.querySelectorAll('.footer').forEach(footer=>{
  const buttons=footer.querySelectorAll('.btn');
  if(buttons.length===1){buttons[0].style.cssText=pos(200,16,208,88)}
 });
 document.querySelector('#notes').innerHTML=`<h3>JRPG 프레임 시안</h3><p>편성 화면은 유니콘 오버로드를 참고해 샴페인색 장식선·모서리 스크롤·제목 구획으로 묶었습니다. 원화가 있는 구역과 목록은 어두운 바탕을 유지합니다.</p><p>팝업은 레전드 오브 마나의 동화책 같은 인상을 참고해 밝은 종이색과 장식 테두리를 적용했습니다.</p><div class="spec"><b>버튼도 함께 수정</b>전투 시작 · 304 × 128 (2.38:1)<br>확인 · 208 × 88 (2.36:1)<br>보조 · 176 × 68 (2.59:1)<br>굵은 흰 글자 + 어두운 외곽선<br>아래 방향 글자 그림자와 버튼 측면</div><p class="muted">치수는 이번 시안의 제안값이며 원작의 공식 규격은 아닙니다. 실제 게임 UI는 변경하지 않았습니다. 장식선은 이 시안용으로 새로 그렸습니다.</p>`;
};
document.querySelector('header h1').textContent='JRPG의 장식 프레임, 클래시 로얄식 버튼.';
document.querySelector('header p').innerHTML='편성창은 섬세한 금속 장식과 어두운 본문, 팝업은 동화풍 종이와 스크롤 테두리로 구성했습니다.<br>버튼은 비율·글자 두께·외곽선·그림자까지 함께 바꾼 검토용 시안입니다.';
document.querySelector('#menu').insertAdjacentHTML('afterbegin','<a href="../ui-reference-search-20261220/jrpg.html" style="display:block;padding:8px 12px;margin-bottom:14px;font-size:13px;color:#356b62">참고한 JRPG 화면 ↗</a>');
selected='equipment';render();
