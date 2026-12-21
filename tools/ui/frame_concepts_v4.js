// Corrected study: Odin Sphere and Legend of Mana, independently selectable.
let referenceFlavor='odin';
const correctedStyle=document.createElement('style');
correctedStyle.textContent=`
.phone.odin{background:radial-gradient(ellipse at 60% 20%,#49635b66,transparent 48%),linear-gradient(145deg,#18242d,#0c1824 65%,#182e32)}
.phone.odin .pane{background:linear-gradient(#172332aa,#0d1923dd);border-radius:22px;box-shadow:0 9px 20px #0006}
.phone.odin .heading{left:16px;right:16px;top:8px;height:55px;background:linear-gradient(90deg,transparent,#5a494b66,transparent);color:#f3dc9c;letter-spacing:4px}
.phone.odin .tab.selected{border-color:#ba9857;background:linear-gradient(#72655399,#342e3baa);box-shadow:inset 0 1px #e5c67d99,inset 0 -2px #a0864a55;color:#ffe9ab;border-radius:12px 4px 12px 4px}
.phone.odin .tabs{border-bottom:1px solid #ab91577a}.phone.odin .plate,.phone.odin .listrow{background:linear-gradient(#3f314a44,#10192877);border-color:#9a825955;border-radius:12px 2px 12px 2px}.phone.odin .plate.stats{background:linear-gradient(90deg,transparent,#57454c44,transparent)}
.phone.odin .footer{background:linear-gradient(#14212a55,#0c1727cc);border-color:#af975766;border-radius:0 0 18px 18px}
.phone.odin .card-ring{border-color:#aa955e;border-radius:9px 3px 9px 3px;box-shadow:0 0 0 1px #493c22,0 3px #0009}
.phone.mana{background:radial-gradient(ellipse at 45% 10%,#3c656466,transparent 65%),linear-gradient(#192d37,#142331)}
.phone.mana .pane{background:linear-gradient(150deg,#21444bee,#152c36f2);border-radius:24px;box-shadow:0 8px #10181e66,0 14px 22px #0005}
.phone.mana .heading{top:9px;left:17px;right:17px;height:52px;border-radius:22px;background:linear-gradient(#70807855,#243f4144);color:#ffebb7;text-shadow:0 2px #172423;letter-spacing:2px}
.phone.mana .back{border-radius:50%;background:linear-gradient(#a69059,#6d5935);border:2px solid #d3b97b;box-shadow:inset 0 1px #ffedbc,0 2px #33281c;color:#fff1bc}
.phone.mana .tabs{border-bottom:2px solid #ac925e88}.phone.mana .tab{border-radius:20px 20px 7px 7px;background:#1c343aaa}.phone.mana .tab.selected{border:2px solid #d1b36e;background:linear-gradient(#617b6d,#34504b);box-shadow:inset 0 2px #d9cd9a66,0 3px #152929;color:#fff3bd}
.phone.mana .plate,.phone.mana .listrow{border:1px solid #b4a16d66;background:linear-gradient(#4b645747,#172d3366);border-radius:12px}.phone.mana .plate.stats{border-top:2px solid #b6a16c88;border-bottom:2px solid #b6a16c88;background:#18323866}
.phone.mana .card-ring{border:3px solid #b39d62;border-radius:9px;box-shadow:0 0 0 1px #4c422d,0 3px #0a1b21}
.phone.mana .footer{background:linear-gradient(#28483e55,#172d32dd);border-top:2px solid #b79c6166;border-radius:0 0 18px 18px}
.phone.odin .popup-tone{--ink:#f5e7bf;--muted:#b6ad9a;background:radial-gradient(ellipse at 50% 0,#4b3e4c,#182431 75%);border-radius:24px}.phone.mana .popup-tone{--ink:#fff0c6;--muted:#c8bd99;background:linear-gradient(145deg,#304d50,#16313b 70%);border-radius:25px}
.phone.odin .popup-tone .heading,.phone.mana .popup-tone .heading{color:#ffe7ab;text-shadow:0 2px #142025;background:linear-gradient(90deg,transparent,#a58b4b22,transparent)}
.phone.odin .popup-tone .label,.phone.mana .popup-tone .label,.phone .popup-tone .reward-label,.phone .popup-tone .reward-amount{color:#f4e5b6}.phone.odin .popup-tone .minor,.phone.mana .popup-tone .minor{color:#bfb7a3}
.phone.odin .popup-tone .loot-card,.phone.mana .popup-tone .loot-card{border:1px solid #ae955b;background:linear-gradient(#bba5741c,#101b2444);box-shadow:inset 0 1px #e5c78a44;border-radius:10px}
.phone .popup-tone .close{background:linear-gradient(#927d50,#5a4c32);border-color:#c7ad72;color:#fff1c2;box-shadow:inset 0 1px #eed8a1,0 2px #251d19}
.phone.odin .section-label,.phone.mana .section-label{color:#ddc487}
`;
document.head.appendChild(correctedStyle);

function leafyCorner(){return `<path d="M14 88 C13 67 18 48 37 34 C59 18 78 17 93 14 M17 62 C-4 45 3 17 26 16 C47 16 54 41 37 46 C20 51 13 30 27 26 C36 23 42 34 34 37 M28 39 C14 14 46 1 59 18 C69 32 53 43 46 33 M42 28 C47 4 72 6 76 19"/><path d="M18 72 Q31 48 43 55 Q37 74 18 72 M37 48 Q48 25 65 32 Q58 52 37 48 M63 27 Q76 14 88 21 Q77 35 63 27 M10 45 Q-1 32 5 21 Q20 31 10 45" fill="url(#leafGold)"/><path d="M18 72 36 58 M38 47 58 35 M65 27 81 23" stroke="#53422d" stroke-width="1"/>`}
function manaCorner(){return `<path d="M15 80 V35 Q15 15 35 15 H83 M24 70 V37 Q24 24 38 24 H70 M13 44 C-2 32 7 10 25 14 C40 17 40 38 27 40 C16 40 15 26 25 24 M38 16 C37 -1 63 4 61 20 C58 34 40 28 45 17"/><path d="M15 64 C32 42 46 45 48 60 C50 74 30 79 25 67 C22 59 34 54 37 62"/><circle cx="15" cy="80" r="5" fill="url(#leafGold)"/><circle cx="80" cy="15" r="5" fill="url(#leafGold)"/><path d="M24 33 Q34 16 46 28 Q38 44 24 33 M45 20 Q59 10 68 20 Q57 32 45 20" fill="url(#leafGold)"/>`}
ornament=function(w,h){const mana=referenceFlavor==='mana',c=mana?manaCorner():leafyCorner();return `<svg class="ornament" viewBox="0 0 ${w} ${h}" preserveAspectRatio="none" aria-hidden="true"><defs><linearGradient id="leafGold" x2="0.3" y2="1"><stop stop-color="#f7e4a3"/><stop offset=".45" stop-color="#bea265"/><stop offset="1" stop-color="#705934"/></linearGradient></defs><rect x="8" y="8" width="${w-16}" height="${h-16}" rx="${mana?24:20}" fill="none" stroke="#43392d" stroke-width="8"/><rect x="8" y="8" width="${w-16}" height="${h-16}" rx="${mana?24:20}" fill="none" stroke="url(#leafGold)" stroke-width="${mana?4:2.4}"/><rect x="15" y="15" width="${w-30}" height="${h-30}" rx="${mana?17:14}" fill="none" stroke="#e8cc8588" stroke-width="1"/><g fill="none" stroke="url(#leafGold)" stroke-width="2.2" stroke-linecap="round">${c}<g transform="translate(${w} 0) scale(-1 1)">${c}</g><g transform="translate(0 ${h}) scale(1 -1)">${c}</g><g transform="translate(${w} ${h}) scale(-1 -1)">${c}</g><path d="M${w/2-110} 65 Q${w/2-56} 76 ${w/2-18} 65 Q${w/2} 40 ${w/2+18} 65 Q${w/2+56} 76 ${w/2+110} 65"/><path d="M${w/2-65} ${h-15} Q${w/2} ${h-41} ${w/2+65} ${h-15}"/></g><path d="M${w/2} 52 Q${w/2+14} 60 ${w/2} 73 Q${w/2-14} 60 ${w/2} 52" fill="url(#leafGold)" stroke="#58452d"/></svg>`};
const renderBeforeCorrection=render;
render=function(){
 renderBeforeCorrection();
 const phone=document.querySelector('#proposal .phone');phone.classList.add(referenceFlavor);
 const name=referenceFlavor==='odin'?'오딘 스피어':'성검전설 레전드 오브 마나';
 document.querySelector('#notes').innerHTML=`<h3>${name} 계열 시안</h3><p>${referenceFlavor==='odin'?'어두운 보랏빛·청록색 면 위에 식물처럼 뻗는 금빛 장식을 두었습니다. 목록은 배경과 이어지고 제목·모서리에 장식을 집중했습니다.':'짙은 청록색 창과 두툼한 금빛 곡선 테두리, 둥근 탭으로 동화풍 인상을 잡았습니다. 팝업도 같은 계열의 창으로 연결했습니다.'}</p><div class="spec"><b>버튼 공통 기준</b>클래시 로얄식 비율·입체감 유지<br>굵은 흰 글자·외곽선·아래 그림자<br>전투 시작 304 × 128<br>확인 208 × 88</div><p>두 작품을 각각 참고해 새로 그린 해석 시안입니다. 실제 게임 UI에는 적용하지 않았습니다.</p>`;
 document.querySelectorAll('.theme button').forEach(el=>el.classList.toggle('active',el.dataset.reference===referenceFlavor));
};
document.querySelector('.theme').style.display='flex';
document.querySelector('.theme').innerHTML='<button data-reference="odin" class="active">오딘 스피어 계열</button><button data-reference="mana">성검전설 계열</button>';
document.querySelectorAll('[data-reference]').forEach(el=>el.onclick=()=>{referenceFlavor=el.dataset.reference;render()});
document.querySelector('header h1').textContent='오딘 스피어와 성검전설을 각각 기준으로.';
document.querySelector('header p').innerHTML='식물처럼 뻗는 금빛 장식과 어두운 겹침창 / 동화풍 곡선 테두리와 짙은 청록색 창.<br>두 프레임 안을 같은 화면에서 비교하고, 버튼은 합의한 클래시 로얄식 기준을 유지했습니다.';
selected='equipment';render();
