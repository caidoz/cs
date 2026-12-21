// Revision 2: translucent detailed screens and resource tracks; cream popups only.
const revisionStyle=document.createElement('style');
revisionStyle.textContent=`
.phone[data-menu=lobby]>.bg-native{clip-path:inset(0 0 458px 0)}
.phone[data-menu=battle]>.bg-native{clip-path:inset(0 0 620px 0)}
.phone,.phone.blue{--paper:rgba(17,43,65,.72);--paper2:rgba(11,31,48,.67);--edge:#487692;--ink:#f4f4e9;--muted:#aac2d1;--tab:rgba(24,63,89,.75);--line:#3c627a;--blue:#34c9ed;--blue2:#1484bc;--orange:#ffcd3d;--orange2:#f3a20d;
background:linear-gradient(135deg,#071b2b66,#0a2c47aa),repeating-linear-gradient(45deg,transparent 0 76px,#86cfff09 77px 79px,transparent 80px 156px),repeating-linear-gradient(-45deg,#104568 0 76px,#0c3552 77px 156px)}
.phone .pane{border:1px solid #7aa7bd66;border-radius:14px;background:linear-gradient(180deg,#112f43b8,#091e2dcc);box-shadow:inset 0 1px #ffffff28,0 8px 16px #0002}
.phone .heading{background:linear-gradient(#37688777,#0b283d55);border-bottom:1px solid #87a8b455;text-shadow:0 2px #071c2b}
.phone .back{background:linear-gradient(#3a779555,#102f4666);border:1px solid #a4d0e266;box-shadow:inset 0 1px #ffffff26;color:#e6f7ff}
.phone .plate,.phone .listrow{background:linear-gradient(#274a614d,#091d2d6b);border:1px solid #7da8bd50;box-shadow:inset 0 1px #ffffff16;border-radius:12px}
.phone .tabs{background:#061d2e66;border:1px solid #7cacc53d}.phone .tab{background:#204e6c3d;color:#c1d5e0}.phone .tab.selected{background:linear-gradient(#269dd1,#0a5a8b);border:1px solid #8de2fb;box-shadow:inset 0 2px #ffffff55,0 3px #052943;color:white}
.phone .footer{background:linear-gradient(#173c5266,#0a2132cc);border-top:1px solid #8eb6cb44}
.phone>.surface{background:linear-gradient(#214359c4,#0c273bda);border:1px solid #80adc166;box-shadow:inset 0 1px #ffffff40,0 5px 10px #0003;border-radius:15px}
.phone .card-ring{border-color:#77a3ba;box-shadow:0 0 0 1px #071824,0 3px #04162499}
.phone .btn{border-radius:12px;border:2px solid #bd7d12;background:linear-gradient(#ffda57 0 46%,#ffc331 47%,#f6a20c);box-shadow:inset 0 4px #ffed9e,inset 0 -4px #df8c05,0 7px #91580c,0 10px 9px #0004;text-shadow:0 2px #ffeb99;color:#613805;font-weight:bold}
.phone .btn.cyan{background:linear-gradient(#61dbef 0 46%,#28b8db 47%,#118ac1);border-color:#0e6c95;box-shadow:inset 0 3px #c1f5ff,inset 0 -3px #0874a0,0 6px #075273,0 9px 8px #0003;color:white;text-shadow:0 2px #075879}
.phone .btn.secondary{background:linear-gradient(#4c7690,#254d69);color:#edf5fa;border-color:#183c56;box-shadow:inset 0 3px #92b5c7,0 5px #09283f;text-shadow:0 2px #173348}
.phone .resource{top:74px;left:12px;width:616px;height:56px;gap:9px;z-index:4;align-items:center;color:white}
.phone .resource>div{position:relative;flex:none;height:36px;padding:2px 23px 2px 27px;width:112px;border:1px solid #0008;border-radius:5px;background:linear-gradient(#020a12e0,#081725c4);box-shadow:inset 0 2px #0008,0 1px #d4f3ff55;font-size:23px;text-align:center;font-weight:bold;color:#fff;text-shadow:0 2px #000}
.phone .resource .account{width:128px;padding:0 0 0 41px;background:none;border:0;box-shadow:none}
.phone .resource .level-star{position:absolute;left:-1px;top:-10px;width:50px;height:56px;background:linear-gradient(#9de8f2,#4896b5);clip-path:polygon(50% 0,62% 14%,81% 8%,84% 29%,100% 37%,87% 54%,95% 75%,74% 79%,62% 100%,47% 88%,27% 96%,24% 76%,3% 67%,14% 49%,5% 30%,28% 24%,34% 4%);color:white;font-size:27px;line-height:51px;text-shadow:0 2px #174f6c}
.phone .resource .growth{position:relative;display:block;height:25px;top:5px;width:86px;border:2px solid #071b2d;background:#07111c;border-radius:3px;box-shadow:0 1px #b8eeff77;overflow:hidden;font-size:15px;line-height:21px;color:white}
.phone .resource .growth:before{content:'';position:absolute;inset:1px 30% 1px 1px;background:linear-gradient(#61cfec,#1576b5);z-index:0}.phone .resource .growth span{position:relative;z-index:1}
.phone .resource .account{width:116px}.phone .resource .growth{width:74px}.phone .resource .money{width:112px}.phone .resource .energy{width:126px;padding-right:4px}.phone .resource .glyph{position:absolute;left:-10px;top:-4px;display:block;font-size:33px;line-height:39px;filter:drop-shadow(0 2px 1px #0009)}
.phone .resource .plus{position:absolute;right:-1px;top:3px;width:26px;height:27px;background:linear-gradient(#8cdd56,#45a62d);border:2px solid #286c27;border-radius:5px;color:#174c19;text-shadow:0 1px #d4ffb5;box-shadow:inset 0 2px #b5ef8b;font-size:25px;line-height:22px}
.phone .resource .tool{width:48px;height:48px;padding:3px 0;font-size:30px;line-height:37px;border:1px solid #a4d2e77a;background:linear-gradient(#5493b344,#092b4666);box-shadow:inset 0 2px #b6e2f333,0 3px #03152366;border-radius:7px;margin-left:auto}
.phone .popup-tone{--paper:#f4efdf;--paper2:#e4dbc2;--edge:#a58d66;--ink:#514838;--muted:#8b806b;--line:#d7c9ad;background:linear-gradient(#fbf8ee,#eee5cf);border:3px solid #c4ac81;box-shadow:inset 0 3px #fff,0 8px #15212a66;border-radius:24px}
.phone .popup-tone .plate{background:#e5dcc5;border:1px solid #cdbb98}.phone .popup-tone .label{color:#514838}.phone .popup-tone .minor{color:#8b806b}.phone .popup-tone strong{color:#514838}
`;
document.head.appendChild(revisionStyle);
resources=function(){return `<div class="resource"><div class="account"><i class="level-star">1</i><span class="growth"><span>0 / 300</span></span></div><div class="money"><span class="glyph">🟡</span>2.2K<span class="plus">+</span></div><div class="money"><span class="glyph">💎</span>50<span class="plus">+</span></div><div class="energy"><span class="glyph">⚡</span>30/35</div><div class="tool">⚙</div></div>`};
const firstRender=render;
render=function(){
 firstRender();
 const phone=document.querySelector('#proposal .phone');
 if(selected==='reward')phone.querySelectorAll(':scope>.surface').forEach(el=>el.classList.add('popup-tone'));
 if(selected==='lobby'){
  const ground=document.createElement('div');ground.style.cssText='position:absolute;left:0;top:68px;width:640px;height:66px;background:#0b1326';
  phone.insertBefore(ground,phone.querySelector('.resource'));
 }
 document.querySelector('#notes').innerHTML=`<h3>수정안 · ${menus.find(m=>m.id===selected).name}</h3><p>상세 메뉴의 베이지 바탕을 걷어내고, 어두운 반투명 프레임과 얇은 구획선으로 정리했습니다.</p><p>상단은 배경이 드러나는 검정 자원 띠와 바깥으로 걸치는 아이콘으로 바꿨습니다. 밝은 베이지 창은 팝업에만 사용합니다.</p><div class="spec"><b>유지한 요소</b>큰 전투 시작 버튼 · 304 × 72<br>입체적인 노랑 / 청록 버튼<br>연결된 파란 하단 도크<br>기존 캐릭터·장비 원화와 안전 여백</div><p>프레임 수정 시안이며 실제 게임에는 아직 적용하지 않았습니다.</p>`;
};
document.querySelector('header h1').textContent='배경은 열어두고, 중요한 버튼만 선명하게.';
document.querySelector('header p').innerHTML='상세 메뉴는 어두운 반투명 프레임, 상단은 얇은 검정 자원 띠로 수정했습니다.<br>밝은 베이지는 팝업에만 남기고, 큰 전투 버튼과 입체적인 버튼 스타일을 유지했습니다.';
document.querySelector('.theme').style.display='none';
selected='lobby';render();
