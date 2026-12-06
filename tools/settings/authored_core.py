"""Context-reviewed compact UI terminology, in the stable twelve-locale order."""
def core_rows():
 rows={}
 # Preserve the dynamic cash-price display key even when the authored SKU
 # definition supplies its price from the store catalog rather than a literal.
 rows['39,999원']=['39,999원']+['39,999 KRW']*11
 for value in ['Lv','Lv.','Lv%d','Lv.%d']:
  rows[value]=[value]*12
 rows['%s · Lv.%d']=['%s · Lv.%d']*12
 rows['강화 +%d']=['강화 +%d','+%d','+%d','+%d','+%d','+%d','+%d','+%d','+%d','+%d','+%d','+%d']
 rows['%lld시간 %lld분']=['%lld시간 %lld분','%lldh %lldm','%lld時間 %lld分','%lld小时 %lld分','%lld小時 %lld分','%lldh %lldmin','%lldh %lldmin','%lldh %lldmin','%lldStd %lldMin','%lldชม. %lldนาที','%lldj %lldm','%lldg %lldph']
 rows['%lld분 %lld초']=['%lld분 %lld초','%lldm %llds','%lld分 %lld秒','%lld分 %lld秒','%lld分 %lld秒','%lldmin %llds','%lldmin %llds','%lldmin %llds','%lldMin %lldSek','%lldนาที %lldวินาที','%lldm %lldd','%lldph %lldgi']
 rows['%lld초']=['%lld초','%llds','%lld秒','%lld秒','%lld秒','%llds','%llds','%llds','%lldSek','%lldวินาที','%lldd','%lldgi']
 rows['%.1f초']=[value.replace('%lld','%.1f') for value in rows['%lld초']]
 rows['소요 시간 ']=['소요 시간 ','Duration ','所要時間 ','所需时间 ','所需時間 ','Duración ','Duração ','Durée ','Dauer ','ระยะเวลา ','Durasi ','Thời gian ']
 rows['남은 시간 ']=['남은 시간 ','Remaining ','残り時間 ','剩余时间 ','剩餘時間 ','Tiempo restante ','Tempo restante ','Temps restant ','Restzeit ','เวลาที่เหลือ ','Sisa waktu ','Còn lại ']
 rows['수리 시간 ']=['수리 시간 ','Repair time ','修理時間 ','维修时间 ','維修時間 ','Reparación ','Reparo ','Réparation ','Reparatur ','เวลาซ่อม ','Waktu perbaikan ','Thời gian sửa ']
 for prefix in ['소요 시간 ','남은 시간 ','수리 시간 ']:
  for duration in ['%lld시간 %lld분','%lld분 %lld초','%lld초']:
   rows[prefix+duration]=[left+right for left,right in zip(rows[prefix],rows[duration])]
 rows['성 증축']=['성 증축','Expand','増築','扩建','擴建','Ampliar','Ampliar','Agrandir','Ausbauen','ขยาย','Perluas','Mở rộng']
 rows['판매']=['판매','Sell','売却','出售','出售','Vender','Vender','Vendre','Verkaufen','ขาย','Jual','Bán']
 rows['전투력']=['전투력','Power','戦力','战力','戰力','Poder','Poder','Puissance','Kraft','พลังรบ','Kekuatan','Lực chiến']
 rows['투석실']=['투석실','Catapult Room','投石室','投石室','投石室','Sala de catapulta','Sala de catapulta','Salle des catapultes','Katapultraum','ห้องเครื่องยิงหิน','Ruang Ketapel','Phòng máy bắn đá']
 rows['무기고']=['무기고','Armory','武器庫','武器库','武器庫','Armería','Arsenal','Armurerie','Waffenkammer','คลังอาวุธ','Gudang Senjata','Kho vũ khí']
 rows['연금 실험실']=['연금 실험실','Alchemy Lab','錬金研究室','炼金实验室','鍊金實驗室','Laboratorio alquímico','Laboratório de alquimia','Laboratoire d’alchimie','Alchemielabor','ห้องทดลองเล่นแร่แปรธาตุ','Lab Alkimia','Phòng giả kim']
 rows['서고']=['서고','Library','書庫','书库','書庫','Biblioteca','Biblioteca','Bibliothèque','Bibliothek','ห้องสมุด','Perpustakaan','Thư viện']
 rows['새싹 마차']=['새싹 마차','Seedling Carriage','若芽の馬車','新芽马车','新芽馬車','Carruaje Brote','Carruagem Broto','Carrosse Bourgeon','Keimlingswagen','รถม้าต้นกล้า','Kereta Tunas','Xe ngựa Mầm Non']
 rows['투석기']=['투석기','Catapult','投石機','投石机','投石機','Catapulta','Catapulta','Catapulte','Katapult','เครื่องยิงหิน','Ketapel','Máy bắn đá']
 rows['일괄 합성']=['일괄 합성','Batch Merge','一括合成','批量合成','批次合成','Fusión múltiple','Fusão em lote','Fusion groupée','Mehrfachfusion','รวมหลายชิ้น','Gabung Massal','Ghép hàng loạt']
 rows['일괄 합성 · 골드']=[value+' · '+gold for value,gold in zip(rows['일괄 합성'],['골드','Gold','ゴールド','金币','金幣','Oro','Ouro','Or','Gold','ทอง','Emas','Vàng'])]
 rows['시설 강화']=['시설 강화','Facility Upgrades','施設強化','设施升级','設施升級','Mejorar instalaciones','Melhorar instalações','Améliorer les salles','Räume ausbauen','อัปเกรดห้อง','Tingkatkan Fasilitas','Nâng cấp phòng']
 rows['HP DRAIN']=['체력 흡수','HP Drain','HP吸収','生命吸取','生命吸取','Robo de vida','Roubo de vida','Vol de vie','Lebensraub','ดูดพลังชีวิต','Serap HP','Hút máu']
 rows['한 방 %lld · 특성 %s%s']=['한 방 %lld · 특성 %s%s','Shot %lld · Trait %s%s','一撃 %lld · 特性 %s%s','单发 %lld · 特性 %s%s','單發 %lld · 特性 %s%s','Disparo %lld · Rasgo %s%s','Disparo %lld · Traço %s%s','Tir %lld · Trait %s%s','Schuss %lld · Merkmal %s%s','ยิง %lld · คุณสมบัติ %s%s','Tembakan %lld · Sifat %s%s','Phát bắn %lld · Đặc tính %s%s']
 return rows
