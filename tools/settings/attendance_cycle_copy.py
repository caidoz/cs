"""Install authored sequential-attendance copy in all supported game locales."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
ROWS={
'30일 출석':'30-Day Attendance|30日出席|30天签到|30天簽到|Asistencia de 30 días|Presença de 30 dias|Présence sur 30 jours|30-Tage-Anmeldung|เช็กชื่อ 30 วัน|Kehadiran 30 Hari|Điểm danh 30 ngày',
'하루 한 칸 · 빠진 날에도 다음 보상부터':'One reward a day · Missed days keep your progress|1日1マス・休んでも続きから|每天一格 · 缺席不重置|每天一格 · 缺席不重置|Un premio al día · Sin perder progreso|Um prêmio por dia · Progresso mantido|Une case par jour · Progrès conservé|Ein Feld täglich · Fortschritt bleibt|วันละช่อง · ขาดวันก็เล่นต่อได้|Satu hadiah sehari · Progres tetap|Mỗi ngày một ô · Nghỉ vẫn giữ tiến độ',
'30일차 수령 다음 날 새 출석 시작':'New cycle the day after claiming Day 30|30日目受取の翌日に新しい周期開始|领取第30天奖励后的次日开启新一轮|領取第30天獎勵後的次日開啟新一輪|Nuevo ciclo al día siguiente del día 30|Novo ciclo no dia após receber o dia 30|Nouveau cycle après le gain du jour 30|Neuer Zyklus am Tag nach Belohnung 30|เริ่มรอบใหม่วันถัดจากรับรางวัลวันที่ 30|Siklus baru sehari setelah hadiah hari 30|Vòng mới vào ngày sau khi nhận ngày 30',
'30회 수령 후 반복':'Repeats after 30 claims|30回受取後に繰り返し|领取30次后循环|領取30次後循環|Se repite tras 30 premios|Repete após 30 prêmios|Recommence après 30 gains|Wiederholt nach 30 Belohnungen|วนใหม่หลังรับครบ 30 ครั้ง|Berulang setelah 30 klaim|Lặp lại sau 30 lần nhận',
'하루 한 칸씩 순서대로 수령':'Claim one step per day in order|1日1マスずつ順番に受取|每天按顺序领取一格|每天按順序領取一格|Recibe una casilla al día en orden|Receba uma etapa por dia em ordem|Recevez une case par jour dans l’ordre|Täglich ein Feld der Reihe nach|รับตามลำดับวันละช่อง|Klaim satu tahap per hari berurutan|Nhận lần lượt mỗi ngày một ô',
'골드 · 다이아 · 에너지 / 30일차 다이아 300':'Gold · Gems · Energy / Day 30: 300 gems|ゴールド・ダイヤ・エネルギー / 30日目ダイヤ300|金币 · 钻石 · 能量 / 第30天300钻石|金幣 · 鑽石 · 能量 / 第30天300鑽石|Oro · Gemas · Energía / Día 30: 300 gemas|Ouro · Gemas · Energia / Dia 30: 300 gemas|Or · Gemmes · Énergie / Jour 30 : 300 gemmes|Gold · Diamanten · Energie / Tag 30: 300 Diamanten|ทอง · เพชร · พลังงาน / วันที่ 30: เพชร 300|Emas · Permata · Energi / Hari 30: 300 permata|Vàng · Kim cương · Năng lượng / Ngày 30: 300 kim cương',
'빠진 날에도 유지 · 하루 1회 · KST 자정 초기화':'Progress retained · Once daily · Resets at midnight KST|休んでも維持・1日1回・韓国時間0時更新|缺席保留进度 · 每天一次 · 韩国时间午夜重置|缺席保留進度 · 每天一次 · 韓國時間午夜重置|Progreso guardado · Una vez al día · Medianoche KST|Progresso mantido · Uma vez por dia · Meia-noite KST|Progrès conservé · Une fois par jour · Minuit KST|Fortschritt bleibt · Einmal täglich · Mitternacht KST|เก็บความคืบหน้า · วันละครั้ง · รีเซ็ตเที่ยงคืนเกาหลี|Progres tetap · Sekali sehari · Reset tengah malam KST|Giữ tiến độ · Mỗi ngày một lần · Đặt lại nửa đêm KST',
}
for relative in ('content/locales/game.tsv','Resources/locales/game.tsv'):
 path=ROOT/relative
 lines=path.read_text(encoding='utf-8').splitlines()
 positions={line.split('\t')[0]:i for i,line in enumerate(lines) if not line.startswith('#')}
 for source,translations in ROWS.items():
  values=translations.split('|');assert len(values)==11
  row='\t'.join([source,source]+values)
  if source in positions:lines[positions[source]]=row
  else:lines.append(row)
 path.write_text('\n'.join(lines)+'\n',encoding='utf-8')
print('Updated 7 attendance strings in 12 locales')
