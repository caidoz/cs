"""Reviewed game terminology; columns use the stable 12-locale save order."""
DATA='''체력|HP|HP|生命值|生命值|PV|PV|PV|LP|พลังชีวิต|HP|HP
최대 체력|Max HP|最大HP|最大生命值|最大生命值|PV máximos|PV máximos|PV max|Max. LP|พลังชีวิตสูงสุด|HP maksimum|HP tối đa
공격력|Attack|攻撃力|攻击力|攻擊力|Ataque|Ataque|Attaque|Angriff|พลังโจมตี|Serangan|Tấn công
방어력|Defense|防御力|防御力|防禦力|Defensa|Defesa|Défense|Verteidigung|พลังป้องกัน|Pertahanan|Phòng thủ
피해 감소|Damage reduction|ダメージ軽減|伤害减免|傷害減免|Reducción de daño|Redução de dano|Réduction des dégâts|Schadensreduktion|ลดความเสียหาย|Pengurangan kerusakan|Giảm sát thương
치명타 확률|Critical rate|クリティカル率|暴击率|暴擊率|Probabilidad crítica|Chance crítica|Taux critique|Kritische Trefferchance|โอกาสคริติคอล|Peluang kritis|Tỷ lệ chí mạng
치명타 피해|Critical damage|クリティカルダメージ|暴击伤害|暴擊傷害|Daño crítico|Dano crítico|Dégâts critiques|Kritischer Schaden|ความเสียหายคริติคอล|Kerusakan kritis|Sát thương chí mạng
공격 속도|Attack speed|攻撃速度|攻击速度|攻擊速度|Velocidad de ataque|Velocidade de ataque|Vitesse d'attaque|Angriffstempo|ความเร็วโจมตี|Kecepatan serangan|Tốc độ đánh
이동 속도|Movement speed|移動速度|移动速度|移動速度|Velocidad de movimiento|Velocidade de movimento|Vitesse de déplacement|Bewegungstempo|ความเร็วเคลื่อนที่|Kecepatan gerak|Tốc độ di chuyển
경험치|EXP|経験値|经验值|經驗值|EXP|EXP|EXP|EP|ค่าประสบการณ์|EXP|Kinh nghiệm
레벨|Level|レベル|等级|等級|Nivel|Nível|Niveau|Stufe|เลเวล|Level|Cấp
골드|Gold|ゴールド|金币|金幣|Oro|Ouro|Or|Gold|ทอง|Emas|Vàng
다이아몬드|Diamonds|ダイヤ|钻石|鑽石|Diamantes|Diamantes|Diamants|Diamanten|เพชร|Berlian|Kim cương
에너지|Energy|エネルギー|能量|能量|Energía|Energia|Énergie|Energie|พลังงาน|Energi|Năng lượng
나무몽둥이|Wooden Club|木のこん棒|木棒|木棒|Garrote de madera|Clava de madeira|Gourdin en bois|Holzkeule|กระบองไม้|Gada kayu|Chùy gỗ
나무 몽둥이|Wooden Club|木のこん棒|木棒|木棒|Garrote de madera|Clava de madeira|Gourdin en bois|Holzkeule|กระบองไม้|Gada kayu|Chùy gỗ
철제 건틀렛|Iron Gauntlets|鉄のこて|铁护手|鐵護手|Guanteletes de hierro|Manoplas de ferro|Gantelets en fer|Eisenhandschuhe|ถุงมือเหล็ก|Sarung tangan besi|Găng tay sắt
전투 진형 확장|Battle Formation Expansion|戦闘陣形拡張|战斗阵型扩展|戰鬥陣型擴充|Ampliar formación|Expandir formação|Agrandir la formation|Kampfformation erweitern|ขยายรูปขบวนรบ|Perluasan formasi tempur|Mở rộng đội hình
룰렛|Roulette|ルーレット|轮盘|輪盤|Ruleta|Roleta|Roulette|Roulette|รูเล็ต|Rolet|Vòng quay
진형 공격|Formation attack|陣形攻撃|阵型攻击|陣型攻擊|Ataque de formación|Ataque de formação|Attaque de formation|Formationsangriff|โจมตีด้วยรูปขบวน|Serangan formasi|Đội hình tấn công
대포|Cannon|大砲|大炮|大砲|Cañón|Canhão|Canon|Kanone|ปืนใหญ่|Meriam|Đại bác
포탑|Turret|砲塔|炮塔|砲塔|Torreta|Torreta|Tourelle|Geschützturm|ป้อมปืน|Menara meriam|Tháp pháo
강화|Enhance|強化|强化|強化|Mejorar|Aprimorar|Améliorer|Verstärken|เสริมพลัง|Tingkatkan|Cường hóa
합성|Merge|合成|合成|合成|Fusionar|Fundir|Fusionner|Fusionieren|รวม|Gabungkan|Hợp thành
분해|Salvage|分解|分解|分解|Desmontar|Desmontar|Recycler|Zerlegen|แยกชิ้นส่วน|Bongkar|Phân giải
승급|Promote|昇級|升阶|升階|Ascender|Promover|Promouvoir|Aufwerten|เลื่อนขั้น|Naikkan peringkat|Thăng bậc
보상|Rewards|報酬|奖励|獎勵|Recompensas|Recompensas|Récompenses|Belohnungen|รางวัล|Hadiah|Phần thưởng
무료|Free|無料|免费|免費|Gratis|Grátis|Gratuit|Kostenlos|ฟรี|Gratis|Miễn phí
보유|Owned|所持|已拥有|已擁有|En posesión|Possuído|Possédé|Im Besitz|มีอยู่|Dimiliki|Đã có
구매|Purchase|購入|购买|購買|Comprar|Comprar|Acheter|Kaufen|ซื้อ|Beli|Mua
착용|Equip|装備|装备|裝備|Equipar|Equipar|Équiper|Anlegen|สวมใส่|Kenakan|Trang bị
해제|Unequip|外す|卸下|卸下|Desequipar|Desequipar|Retirer|Ablegen|ถอด|Lepas|Tháo
승리|Victory|勝利|胜利|勝利|Victoria|Vitória|Victoire|Sieg|ชนะ|Menang|Chiến thắng
패배|Defeat|敗北|失败|失敗|Derrota|Derrota|Défaite|Niederlage|แพ้|Kalah|Thất bại
연습 대전|Practice match|練習対戦|练习对战|練習對戰|Combate de práctica|Partida de treino|Match d'entraînement|Übungskampf|การต่อสู้ฝึกซ้อม|Pertandingan latihan|Trận luyện tập
에너지가 부족합니다.|Not enough energy.|エネルギーが足りません。|能量不足。|能量不足。|No tienes suficiente energía.|Energia insuficiente.|Énergie insuffisante.|Nicht genug Energie.|พลังงานไม่เพียงพอ|Energi tidak cukup.|Không đủ năng lượng.
골드가 부족합니다.|Not enough gold.|ゴールドが足りません。|金币不足。|金幣不足。|No tienes suficiente oro.|Ouro insuficiente.|Or insuffisant.|Nicht genug Gold.|ทองไม่เพียงพอ|Emas tidak cukup.|Không đủ vàng.
다이아가 부족합니다.|Not enough diamonds.|ダイヤが足りません。|钻石不足。|鑽石不足。|No tienes suficientes diamantes.|Diamantes insuficientes.|Diamants insuffisants.|Nicht genug Diamanten.|เพชรไม่เพียงพอ|Berlian tidak cukup.|Không đủ kim cương.
재료가 부족합니다.|Not enough materials.|素材が足りません。|材料不足。|材料不足。|No tienes suficientes materiales.|Materiais insuficientes.|Matériaux insuffisants.|Nicht genug Materialien.|วัสดุไม่เพียงพอ|Bahan tidak cukup.|Không đủ nguyên liệu.
이전 단계 구매가 필요합니다.|Purchase the previous upgrade first.|前の段階を先に購入してください。|请先购买上一阶段。|請先購買上一階段。|Compra primero la mejora anterior.|Compre a melhoria anterior primeiro.|Achetez d'abord l'amélioration précédente.|Zuerst die vorherige Erweiterung kaufen.|ต้องซื้อขั้นก่อนหน้านี้ก่อน|Beli peningkatan sebelumnya dahulu.|Hãy mua cấp nâng trước.
일반|Normal|ノーマル|普通|普通|Normal|Normal|Normal|Normal|ทั่วไป|Normal|Thường
고급|Uncommon|アンコモン|高级|高級|Poco común|Incomum|Peu commun|Ungewöhnlich|ไม่ธรรมดา|Tidak umum|Cao cấp
희귀|Rare|レア|稀有|稀有|Raro|Raro|Rare|Selten|หายาก|Langka|Hiếm
전설|Legendary|レジェンド|传说|傳說|Legendario|Lendário|Légendaire|Legendär|ตำนาน|Legendaris|Truyền thuyết
미리보기|Preview|プレビュー|预览|預覽|Vista previa|Prévia|Aperçu|Vorschau|ดูตัวอย่าง|Pratinjau|Xem trước
남은 시간|Time remaining|残り時間|剩余时间|剩餘時間|Tiempo restante|Tempo restante|Temps restant|Restzeit|เวลาที่เหลือ|Waktu tersisa|Thời gian còn lại
공사 중|Under construction|建設中|建造中|建造中|En construcción|Em construção|En construction|Im Bau|กำลังก่อสร้าง|Sedang dibangun|Đang xây dựng
성 확장|Expand castle|城を拡張|扩建城堡|擴建城堡|Ampliar castillo|Expandir castelo|Agrandir le château|Burg erweitern|ขยายปราสาท|Perluas kastel|Mở rộng lâu đài
다시 시도|Retry|再試行|重试|重試|Reintentar|Tentar novamente|Réessayer|Erneut versuchen|ลองอีกครั้ง|Coba lagi|Thử lại
계속하기|Continue|続ける|继续|繼續|Continuar|Continuar|Continuer|Fortsetzen|ดำเนินต่อ|Lanjutkan|Tiếp tục
로비로|To lobby|ロビーへ|返回大厅|返回大廳|Ir al vestíbulo|Ir ao lobby|Vers le hall|Zur Lobby|กลับล็อบบี้|Ke lobi|Về sảnh'''
def rows():
 result=[line.split('|') for line in DATA.splitlines()]
 assert all(len(r)==12 and all(r) for r in result)
 values={r[0]:r for r in result}
 values.update({
  'Reset':['초기화','Reset','リセット','重置','重設','Restablecer','Redefinir','Réinitialiser','Zurücksetzen','รีเซ็ต','Atur ulang','Đặt lại'],
  'NEW HERO':['새 영웅','NEW HERO','新しい英雄','新英雄','新英雄','NUEVO HÉROE','NOVO HERÓI','NOUVEAU HÉROS','NEUER HELD','ฮีโร่ใหม่','PAHLAWAN BARU','ANH HÙNG MỚI'],
  'Loading...':['불러오는 중...','Loading...','読み込み中...','加载中...','載入中...','Cargando...','Carregando...','Chargement...','Laden...','กำลังโหลด...','Memuat...','Đang tải...'],
  'OK':['확인','OK','確認','确定','確定','Aceptar','OK','OK','OK','ตกลง','OK','Đồng ý'],
  'Cancel':['취소','Cancel','キャンセル','取消','取消','Cancelar','Cancelar','Annuler','Abbrechen','ยกเลิก','Batal','Hủy'],
  'Retry':['다시 시도','Retry','再試行','重试','重試','Reintentar','Tentar novamente','Réessayer','Erneut versuchen','ลองอีกครั้ง','Coba lagi','Thử lại'],
  'FREE':['무료','FREE','無料','免费','免費','GRATIS','GRÁTIS','GRATUIT','KOSTENLOS','ฟรี','GRATIS','MIỄN PHÍ'],
  'MAX':['최대','MAX','最大','最大','最大','MÁX','MÁX','MAX','MAX','สูงสุด','MAKS','TỐI ĐA']
 })
 values.update({
  'ON':['켬','ON','入','开','開','SÍ','SIM','OUI','AN','เปิด','YA','BẬT'],
  'OFF':['끔','OFF','切','关','關','NO','NÃO','NON','AUS','ปิด','TIDAK','TẮT'],
  'Guest':['게스트','Guest','ゲスト','游客','訪客','Invitado','Visitante','Invité','Gast','ผู้เยี่ยมชม','Tamu','Khách'],
  'PAUSE':['일시정지','PAUSE','一時停止','暂停','暫停','PAUSA','PAUSA','PAUSE','PAUSE','หยุดชั่วคราว','JEDA','TẠM DỪNG'],
  'GAME OVER':['게임 종료','GAME OVER','ゲームオーバー','游戏结束','遊戲結束','FIN DE PARTIDA','FIM DE JOGO','PARTIE TERMINÉE','SPIEL VORBEI','จบเกม','PERMAINAN SELESAI','TRÒ CHƠI KẾT THÚC'],
  'GUNTLET':['건틀렛','GAUNTLETS','こて','护手','護手','GUANTELETES','MANOPLAS','GANTELETS','PANZERHANDSCHUHE','ถุงมือเกราะ','SARUNG TANGAN ZIRAH','GĂNG TAY GIÁP'],
  'Remained':['남은 시간','Remaining','残り','剩余','剩餘','Restante','Restante','Restant','Verbleibend','คงเหลือ','Tersisa','Còn lại']
 })
 values.update({
  '표식':['표식','Mark','標的','标记','標記','Marca','Marca','Marque','Markierung','ทำเครื่องหมาย','Tanda','Đánh dấu'],
  '고무':['고무','Inspire','鼓舞','鼓舞','鼓舞','Inspirar','Inspirar','Inspiration','Ansporn','ปลุกใจ','Semangat','Cổ vũ'],
  '강타':['강타','Smash','強打','重击','重擊','Golpe potente','Golpe forte','Frappe puissante','Wuchtiger Schlag','โจมตีหนัก','Pukulan kuat','Đòn mạnh'],
  '연타':['연타','Combo','連撃','连击','連擊','Golpes consecutivos','Golpes consecutivos','Enchaînement','Schlagfolge','โจมตีต่อเนื่อง','Serangan beruntun','Liên kích'],
  '빙결':['빙결','Freeze','凍結','冻结','凍結','Congelar','Congelar','Gel','Einfrieren','แช่แข็ง','Bekukan','Đóng băng'],
  '지속':['지속','DoT','継続ダメージ','持续伤害','持續傷害','Daño continuo','Dano contínuo','Dégâts continus','Schaden über Zeit','ความเสียหายต่อเนื่อง','Kerusakan berkala','Sát thương theo thời gian']
 })
 values['resource.battle_energy']=['번개','Battle energy','戦闘エネルギー','战斗能量','戰鬥能量','Energía de batalla','Energia de batalha','Énergie de combat','Kampfenergie','พลังงานต่อสู้','Energi pertempuran','Năng lượng chiến đấu']
 values.update({
  '성':['성','Castle','城','城堡','城堡','Castillo','Castelo','Château','Burg','ปราสาท','Kastel','Lâu đài'],
  '수령':['수령','Claim','受取','领取','領取','Recoger','Resgatar','Récupérer','Abholen','รับ','Klaim','Nhận'],
  '받기':['받기','Claim','受取','领取','領取','Recoger','Resgatar','Récupérer','Abholen','รับ','Klaim','Nhận'],
  '미수령':['미수령','Unclaimed','未受取','未领取','未領取','Sin recoger','Não resgatado','Non récupéré','Nicht abgeholt','ยังไม่รับ','Belum diklaim','Chưa nhận'],
  '수령 완료':['수령 완료','Claimed','受取済み','已领取','已領取','Recogido','Resgatado','Récupéré','Abgeholt','รับแล้ว','Sudah diklaim','Đã nhận'],
  '보스':['보스','Boss','ボス','首领','首領','Jefe','Chefe','Boss','Boss','บอส','Bos','Trùm'],
  'BOSS':['보스','BOSS','ボス','首领','首領','JEFE','CHEFE','BOSS','BOSS','บอส','BOS','TRÙM']
 })
 values.update({
  'weekday.sun':['일','Sun','日','周日','週日','dom.','dom.','dim.','So','อา.','Min','CN'],
  'weekday.mon':['월','Mon','月','周一','週一','lun.','seg.','lun.','Mo','จ.','Sen','T2'],
  'weekday.tue':['화','Tue','火','周二','週二','mar.','ter.','mar.','Di','อ.','Sel','T3'],
  'weekday.wed':['수','Wed','水','周三','週三','mié.','qua.','mer.','Mi','พ.','Rab','T4'],
  'weekday.thu':['목','Thu','木','周四','週四','jue.','qui.','jeu.','Do','พฤ.','Kam','T5'],
  'weekday.fri':['금','Fri','金','周五','週五','vie.','sex.','ven.','Fr','ศ.','Jum','T6'],
  'weekday.sat':['토','Sat','土','周六','週六','sáb.','sáb.','sam.','Sa','ส.','Sab','T7'],
  '입장 가능':['입장 가능','Available','入場可能','可以进入','可以進入','Disponible','Disponível','Disponible','Verfügbar','เข้าได้','Tersedia','Có thể vào'],
  '중독':['중독','Poison','毒','中毒','中毒','Veneno','Veneno','Poison','Vergiftung','พิษ','Racun','Độc'],
  '핵':['핵','Core','中核','核心','核心','Núcleo','Núcleo','Cœur','Kern','แกน','Inti','Lõi'],
  '해금 조건':['해금 조건','Unlock requirements','解放条件','解锁条件','解鎖條件','Requisitos de desbloqueo','Requisitos para desbloquear','Conditions de déblocage','Freischaltbedingungen','เงื่อนไขปลดล็อก','Syarat membuka','Điều kiện mở khóa']
 })
 values['%d년 %d월']=['%d년 %d월','%d / %d','%d年%d月','%d年%d月','%d年%d月','%d / %d','%d / %d','%d / %d','%d / %d','%d / %d','%d / %d','%d / %d']
 for alias,current in [('장착 해제','해제')]:values[alias]=[alias]+values[current][1:]
 from pathlib import Path
 ui=Path(__file__).resolve().parents[2]/'content/locales/ui.tsv'
 names={r[0]:r for r in (line.split('\t') for line in ui.read_text(encoding='utf-8').splitlines() if line and not line.startswith('#'))}
 for old,current in [('ROBIN','검사'),('DIANA','거너'),('MAXX','부메랑헌터')]:values[old]=names[current]
 from authored_core import core_rows
 values.update(core_rows())
 for percent in ['%','%%']:
  key='HP |i%d'+percent+'|b 회복!'
  values[key]=[key]+['HP |i%d'+percent+'|b '+word for word in ['restored!','回復！','恢复！','恢復！','recuperados!','recuperados!','récupérés !','wiederhergestellt!','ฟื้นฟู!','dipulihkan!','được hồi phục!']]
 from authored_early import rows as early_rows
 values.update(early_rows())
 from authored_growth_journey import rows as journey_rows
 values.update(journey_rows())
 from authored_async_siege import rows as async_siege_rows
 values.update(async_siege_rows())
 from authored_store_review import rows as store_review_rows
 values.update(store_review_rows())
 from authored_nickname import DATA as nickname_data
 values.update({row[0]:row for row in (line.split('|') for line in nickname_data.splitlines())})
 from authored_nickname import RULE_ROWS
 values.update({row[0]:row for row in RULE_ROWS})
 # Store quantities are product names, not a new translation of the currency.
 store_names={r[0]:r[1:] for r in (line.split('\t') for line in (Path(__file__).resolve().parents[2]/'content/locales/game.tsv').read_text(encoding='utf-8').splitlines() if line and not line.startswith('#'))}
 for old,new in [('220','240'),('600','750'),('2,500','3,500'),('6,500','10,000'),('14,000','25,000')]:
  source='다이아 '+old
  values['다이아 '+new]=[text.replace(old,new).replace(old.replace(',',''),new.replace(',','')) for text in store_names.get(source,store_names.get('다이아 '+new,[]))]
 values['다이아가 부족합니다']=['다이아가 부족합니다']+values['다이아가 부족합니다.'][1:]
 from authored_grid_catalog import rows as grid_catalog_rows
 values.update(grid_catalog_rows())
 from authored_social import rows as social_rows
 values.update(social_rows())
 from authored_onboarding import rows as onboarding_rows
 values.update(onboarding_rows())
 return values
