"""Initial protection and unlock copy, in the stable twelve-language order."""
def rows():
    result={}
    for minutes,wins in ((20,15),(45,30),(90,45)):
        ko=f'기본 안내 완료 후 {minutes}분 플레이 또는 {wins}전투 승리'
        result[ko]=[ko,
            f'After the guide: play {minutes} min or win {wins} battles',
            f'基本案内後に{minutes}分プレイまたは{wins}戦勝利',
            f'完成指引后游玩{minutes}分钟或赢得{wins}场战斗',
            f'完成指引後遊玩{minutes}分鐘或贏得{wins}場戰鬥',
            f'Tras la guía: juega {minutes} min o gana {wins} batallas',
            f'Após o guia: jogue {minutes} min ou vença {wins} batalhas',
            f'Après le guide : jouer {minutes} min ou gagner {wins} combats',
            f'Nach Einführung: {minutes} Min. spielen oder {wins} Kämpfe gewinnen',
            f'หลังจบบทแนะนำ เล่น {minutes} นาที หรือชนะ {wins} ครั้ง',
            f'Setelah panduan: main {minutes} menit atau menang {wins} pertempuran',
            f'Sau hướng dẫn: chơi {minutes} phút hoặc thắng {wins} trận']
    ko='초보 원정 지원 · 입장 무료 %d분 남음'
    result[ko]=[ko,'Beginner support · Free entry: %d min left',
        '初心者支援 · 無料入場あと%d分','新手支援 · 免费入场剩余%d分钟','新手支援 · 免費入場剩餘%d分鐘',
        'Apoyo inicial · Entrada gratis: quedan %d min','Apoio inicial · Entrada grátis: restam %d min',
        'Aide de départ · Entrée gratuite : %d min restantes','Starthilfe · Freier Eintritt: noch %d Min.',
        'ช่วยผู้เล่นใหม่ · เข้าเล่นฟรีเหลือ %d นาที','Bantuan pemula · Masuk gratis: sisa %d menit',
        'Hỗ trợ tân thủ · Vào miễn phí: còn %d phút']
    data='''에너지 · 다이아로 충전|Energy · Recharge with diamonds|エネルギー・ダイヤで回復|能量·使用钻石补充|能量·使用鑽石補充|Energía · Recarga con diamantes|Energia · Recarregue com diamantes|Énergie · Recharger avec des diamants|Energie · Mit Diamanten auffüllen|พลังงาน · เติมด้วยเพชร|Energi · Isi dengan berlian|Năng lượng · Nạp bằng kim cương
에너지 충전 완료|Energy recharged|エネルギー回復完了|能量补充完成|能量補充完成|Energía recargada|Energia recarregada|Énergie rechargée|Energie aufgefüllt|เติมพลังงานแล้ว|Energi terisi|Đã nạp năng lượng
에너지 상한을 넘어 충전할 수 없습니다|Cannot recharge beyond the energy cap|エネルギー上限を超えて回復できません|无法超过能量上限补充|無法超過能量上限補充|No puedes superar el límite de energía|Não é possível exceder o limite de energia|Impossible de dépasser la limite d'énergie|Auffüllen über das Energielimit ist nicht möglich|เติมเกินขีดจำกัดพลังงานไม่ได้|Tidak bisa mengisi melebihi batas energi|Không thể nạp vượt giới hạn năng lượng
지원하는 문자와 숫자, 밑줄만 사용할 수 있습니다.|Use supported letters, numbers and underscores only.|対応する文字・数字・下線のみ使用できます。|仅支持允许的文字、数字和下划线。|僅支援允許的文字、數字和底線。|Usa solo letras compatibles, números y guiones bajos.|Use apenas letras compatíveis, números e sublinhados.|Utilisez uniquement des lettres prises en charge, chiffres et tirets bas.|Nur unterstützte Buchstaben, Zahlen und Unterstriche verwenden.|ใช้เฉพาะตัวอักษรที่รองรับ ตัวเลข และขีดล่าง|Gunakan hanya huruf yang didukung, angka, dan garis bawah.|Chỉ dùng chữ được hỗ trợ, số và dấu gạch dưới.'''
    result.update({row[0]:row for row in (line.split('|') for line in data.splitlines())})
    ko='15전투와 마지막 보스 클리어 · 3개 · 하루 3회'
    result[ko]=[ko,'15 battles + final boss · 3 fragments · 3/day','15戦と最終ボス撃破 · 3個 · 1日3回',
        '完成15场战斗与最终首领 · 3个 · 每天3次','完成15場戰鬥與最終首領 · 3個 · 每天3次',
        '15 batallas y jefe final · 3 fragmentos · 3/día','15 batalhas e chefe final · 3 fragmentos · 3/dia',
        '15 combats et boss final · 3 fragments · 3/jour','15 Kämpfe und Endboss · 3 Fragmente · 3/Tag',
        'ผ่าน 15 ศึกและบอสสุดท้าย · 3 ชิ้น · วันละ 3 ครั้ง','15 pertempuran dan bos terakhir · 3 fragmen · 3/hari',
        '15 trận và trùm cuối · 3 mảnh · 3 lần/ngày']
    energy=['에너지','Energy','エネルギー','能量','能量','Energía','Energia','Énergie','Energie','พลังงาน','Energi','Năng lượng']
    for source,suffix in [('에너지 %d',' %d'),('현재 에너지 %lld / %d',' %lld / %d')]:result[source]=[source]+[x+suffix for x in energy[1:]]
    # Diagnostics are not product UI; retain their printf signature in all locales.
    for source,english in [('Iap(가짜): 소비 처리 order=%s ok=%d','IAP(test): consume order=%s ok=%d'),('Iap: Play 결제를 못 열었다 (%s). 상품 정보를 아직 못 받았거나 이미 결제 중이다','IAP: Cannot open Play purchase (%s): product unavailable or purchase busy')]:result[source]=[source]+[english]*11
    return result
