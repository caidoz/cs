"""Authored settings, navigation and local-reminder packs; other text keeps its source fallback."""
from pathlib import Path
import json
ROOT=Path(__file__).resolve().parents[2]
# Stable saved order: ko,en,ja,zh-Hans,zh-Hant,es,pt,fr,de,th,id,vi.
DATA='''설정|Settings|設定|设置|設定|Ajustes|Configurações|Paramètres|Einstellungen|การตั้งค่า|Pengaturan|Cài đặt
환경설정|Settings|設定|设置|設定|Ajustes|Configurações|Paramètres|Einstellungen|การตั้งค่า|Pengaturan|Cài đặt
시작 환경설정|Settings|設定|设置|設定|Ajustes|Configurações|Paramètres|Einstellungen|การตั้งค่า|Pengaturan|Cài đặt
사운드|Audio|サウンド|声音|聲音|Sonido|Áudio|Audio|Audio|เสียง|Audio|Âm thanh
음악|Music|音楽|音乐|音樂|Música|Música|Musique|Musik|เพลง|Musik|Nhạc
효과음|Sound effects|効果音|音效|音效|Efectos|Efeitos|Effets sonores|Effekte|เสียงเอฟเฟกต์|Efek suara|Hiệu ứng âm thanh
알림|Notifications|通知|通知|通知|Avisos|Notificações|Notifications|Mitteilungen|การแจ้งเตือน|Notifikasi|Thông báo
푸시 알림|Notifications|通知|通知|通知|Avisos|Notificações|Notifications|Mitteilungen|การแจ้งเตือน|Notifikasi|Thông báo
전체 푸시 알림|All reminders|すべての通知|全部提醒|全部提醒|Todos los avisos|Todos os avisos|Tous les rappels|Alle Erinnerungen|การแจ้งเตือนทั้งหมด|Semua pengingat|Tất cả lời nhắc
알림 설정|Reminders|通知設定|提醒设置|提醒設定|Recordatorios|Lembretes|Rappels|Erinnerungen|การแจ้งเตือน|Pengingat|Lời nhắc
알림 종류 설정|Reminder types|通知の種類|提醒类型|提醒類型|Tipos de aviso|Tipos de aviso|Types de rappel|Erinnerungstypen|ประเภทการแจ้งเตือน|Jenis pengingat|Loại lời nhắc
하트 충전 완료|Energy restored|エネルギー回復|能量恢复|能量恢復|Energía completa|Energia cheia|Énergie pleine|Energie voll|พลังงานเต็ม|Energi penuh|Đầy năng lượng
공사 완료|Construction done|建設完了|建造完成|建造完成|Obra terminada|Obra concluída|Travaux terminés|Bau abgeschlossen|ก่อสร้างเสร็จ|Pembangunan selesai|Xây dựng xong
기기 알림 설정|Device settings|端末の通知設定|系统通知设置|系統通知設定|Ajustes del dispositivo|Ajustes do aparelho|Réglages de l'appareil|Geräteeinstellungen|การตั้งค่าอุปกรณ์|Pengaturan perangkat|Cài đặt thiết bị
알림이 허용되었습니다.|Notifications allowed.|通知が許可されています。|已允许通知。|已允許通知。|Avisos permitidos.|Notificações permitidas.|Notifications autorisées.|Mitteilungen erlaubt.|อนุญาตการแจ้งเตือนแล้ว|Notifikasi diizinkan.|Đã cho phép thông báo.
기기에서 알림을 허용해 주세요.|Allow notifications on your device.|端末で通知を許可してください。|请在系统中允许通知。|請在系統中允許通知。|Permite los avisos en tu dispositivo.|Permita avisos no aparelho.|Autorisez les notifications.|Mitteilungen am Gerät erlauben.|โปรดอนุญาตการแจ้งเตือน|Izinkan notifikasi di perangkat.|Hãy cho phép thông báo trên thiết bị.
이 기기에서는 알림을 지원하지 않습니다.|Reminders are unavailable on this device.|この端末では通知に対応していません。|此设备不支持提醒。|此裝置不支援提醒。|Este dispositivo no admite avisos.|Este aparelho não oferece avisos.|Rappels indisponibles ici.|Hier keine Erinnerungen verfügbar.|อุปกรณ์นี้ไม่รองรับการแจ้งเตือน|Pengingat tidak tersedia di perangkat ini.|Thiết bị này không hỗ trợ lời nhắc.
기타|Other|その他|其他|其他|Otros|Outros|Autres|Sonstiges|อื่น ๆ|Lainnya|Khác
진동|Vibration|振動|振动|震動|Vibración|Vibração|Vibrations|Vibration|การสั่น|Getaran|Rung
언어|Language|言語|语言|語言|Idioma|Idioma|Langue|Sprache|ภาษา|Bahasa|Ngôn ngữ
언어 설정|Language|言語設定|语言设置|語言設定|Idioma|Idioma|Langue|Sprache|ภาษา|Bahasa|Ngôn ngữ
버전 정보|Version|バージョン|版本|版本|Versión|Versão|Version|Version|เวอร์ชัน|Versi|Phiên bản
계정 연결|Link account|アカウント連携|关联账号|連結帳號|Vincular cuenta|Vincular conta|Lier un compte|Konto verknüpfen|เชื่อมบัญชี|Tautkan akun|Liên kết tài khoản
고객센터|Support|サポート|客服|客服|Ayuda|Suporte|Assistance|Support|ช่วยเหลือ|Bantuan|Hỗ trợ
이용약관|Terms|利用規約|服务条款|服務條款|Términos|Termos|Conditions|Bedingungen|ข้อกำหนด|Ketentuan|Điều khoản
개인정보 처리방침|Privacy policy|プライバシー|隐私政策|隱私政策|Privacidad|Privacidade|Confidentialité|Datenschutz|ความเป็นส่วนตัว|Privasi|Quyền riêng tư
개인정보처리방침|Privacy policy|プライバシー|隐私政策|隱私政策|Privacidad|Privacidade|Confidentialité|Datenschutz|ความเป็นส่วนตัว|Privasi|Quyền riêng tư
확률정보|Drop rates|提供割合|概率信息|機率資訊|Probabilidades|Probabilidades|Probabilités|Wahrscheinlichkeiten|อัตราการได้รับ|Peluang hadiah|Tỷ lệ nhận
고객지원 이메일|Support email|サポートメール|客服邮箱|客服信箱|Correo de ayuda|Email de suporte|E-mail du support|Support-E-Mail|อีเมลช่วยเหลือ|Email bantuan|Email hỗ trợ
이메일 문의|Contact by email|メールで問い合わせ|邮件咨询|郵件諮詢|Enviar consulta|Enviar consulta|Contacter par e-mail|E-Mail verfassen|ติดต่อทางอีเมล|Hubungi lewat email|Liên hệ qua email
확인|Confirm|確認|确认|確認|Confirmar|Confirmar|Confirmer|Bestätigen|ยืนยัน|Konfirmasi|Xác nhận
취소|Cancel|キャンセル|取消|取消|Cancelar|Cancelar|Annuler|Abbrechen|ยกเลิก|Batal|Hủy
닫기|Close|閉じる|关闭|關閉|Cerrar|Fechar|Fermer|Schließen|ปิด|Tutup|Đóng
뒤로|Back|戻る|返回|返回|Atrás|Voltar|Retour|Zurück|กลับ|Kembali|Quay lại
상점|Shop|ショップ|商店|商店|Tienda|Loja|Boutique|Shop|ร้านค้า|Toko|Cửa hàng
장비|Equipment|装備|装备|裝備|Equipo|Equipamento|Équipement|Ausrüstung|อุปกรณ์|Peralatan|Trang bị
동료|Companions|仲間|伙伴|夥伴|Compañeros|Companheiros|Compagnons|Gefährten|เพื่อนร่วมทีม|Rekan|Đồng đội
성 관리|Castle|城管理|城堡管理|城堡管理|Castillo|Castelo|Château|Burg|ปราสาท|Kastel|Lâu đài
출정|Battle|出撃|出战|出戰|Batalla|Batalha|Combat|Kampf|ออกรบ|Bertempur|Xuất trận
원정|Expedition|遠征|远征|遠征|Expedición|Expedição|Expédition|Expedition|สำรวจ|Ekspedisi|Viễn chinh
우편함|Mailbox|メール|邮箱|信箱|Correo|Correio|Courrier|Postfach|กล่องจดหมาย|Kotak surat|Hộp thư
보상 받기|Claim|受け取る|领取|領取|Recoger|Resgatar|Récupérer|Abholen|รับรางวัล|Ambil|Nhận thưởng
검사|Swordsman|剣士|剑士|劍士|Espadachín|Espadachim|Épéiste|Schwertkämpfer|นักดาบ|Pendekar|Kiếm sĩ
거너|Gunner|ガンナー|枪手|槍手|Pistolero|Atiradora|Tireuse|Schützin|มือปืน|Penembak|Xạ thủ
부메랑헌터|Boomerang Hunter|ブーメランハンター|回旋镖猎手|迴旋鏢獵手|Cazador de bumerán|Caçador de bumerangue|Chasseur au boomerang|Bumerangjäger|นักล่าบูมเมอแรง|Pemburu bumerang|Thợ săn boomerang
캐슬 서바이버|Castle Survivor|キャッスルサバイバー|城堡幸存者|城堡倖存者|Castle Survivor|Castle Survivor|Castle Survivor|Castle Survivor|Castle Survivor|Castle Survivor|Castle Survivor
에너지가 모두 회복되었습니다.|Your energy is full.|エネルギーが全回復しました。|能量已全部恢复。|能量已全部恢復。|Tu energía está completa.|Sua energia está cheia.|Votre énergie est pleine.|Deine Energie ist wieder voll.|พลังงานฟื้นฟูเต็มแล้ว|Energi Anda sudah penuh.|Năng lượng đã hồi đầy.
성 공사가 완료되었습니다.|Castle construction is complete.|城の建設が完了しました。|城堡建造已完成。|城堡建造已完成。|La obra del castillo ha terminado.|A obra do castelo terminou.|Les travaux du château sont terminés.|Der Burgbau ist abgeschlossen.|การก่อสร้างปราสาทเสร็จแล้ว|Pembangunan kastel selesai.|Công trình lâu đài đã hoàn thành.
게임 이용 중 도움이 필요하신가요?|Need help with the game?|ゲームでお困りですか？|需要游戏帮助吗？|需要遊戲協助嗎？|¿Necesitas ayuda?|Precisa de ajuda?|Besoin d'aide ?|Brauchst du Hilfe?|ต้องการความช่วยเหลือหรือไม่|Butuh bantuan game?|Bạn cần trợ giúp?
아래 이메일로 문의해 주세요.|Contact the email below.|下記メールへご連絡ください。|请联系下方邮箱。|請聯絡下方信箱。|Escribe al correo de abajo.|Use o email abaixo.|Écrivez à l'adresse ci-dessous.|Schreibe an die E-Mail unten.|ติดต่ออีเมลด้านล่าง|Hubungi email di bawah.|Liên hệ email bên dưới.
확인 후 순차적으로 답변드리겠습니다.|We reply in the order received.|順次返信いたします。|我们将依次回复。|我們會依序回覆。|Responderemos por orden.|Responderemos por ordem.|Nous répondrons dans l'ordre.|Wir antworten der Reihe nach.|เราจะตอบกลับตามลำดับ|Kami membalas sesuai urutan.|Chúng tôi sẽ lần lượt trả lời.
게임 닉네임|Nickname|ニックネーム|昵称|暱稱|Apodo|Apelido|Pseudo|Spielname|ชื่อเล่น|Nama panggilan|Biệt danh
사용자 ID|User ID|ユーザーID|用户ID|使用者ID|ID de usuario|ID do usuário|ID utilisateur|Benutzer-ID|รหัสผู้ใช้|ID pengguna|ID người dùng
사용 기기 및 OS 버전|Device and OS version|端末とOSバージョン|设备及系统版本|裝置及系統版本|Dispositivo y sistema|Aparelho e sistema|Appareil et système|Gerät und Betriebssystem|อุปกรณ์และระบบปฏิบัติการ|Perangkat dan versi OS|Thiết bị và phiên bản OS
문의 내용 및 관련 스크린샷|Details and screenshots|内容とスクリーンショット|问题详情和截图|問題詳情及截圖|Detalles y capturas|Detalhes e imagens|Détails et captures|Details und Bildschirmfotos|รายละเอียดและภาพหน้าจอ|Detail dan tangkapan layar|Nội dung và ảnh chụp
문의 시 아래 정보를 보내주세요|Include the following details|下記情報をお送りください|请提供以下信息|請提供以下資訊|Incluye estos datos|Inclua estes dados|Joignez ces informations|Bitte diese Angaben beifügen|โปรดแนบข้อมูลต่อไปนี้|Sertakan informasi berikut|Vui lòng gửi thông tin sau'''

DATA+='''
운영시간  평일 10:00 ~ 18:00|Weekdays 10:00–18:00 KST|平日 10:00〜18:00 韓国時間|工作日 10:00–18:00 韩国时间|平日 10:00–18:00 韓國時間|Laborables 10:00–18:00 KST|Dias úteis 10:00–18:00 KST|Semaine 10:00–18:00 KST|Werktags 10:00–18:00 KST|วันทำงาน 10:00–18:00 เวลาเกาหลี|Hari kerja 10:00–18:00 KST|Ngày thường 10:00–18:00 KST
주말 및 공휴일 휴무|Closed weekends and holidays|土日祝休業|周末及节假日休息|週末及假日休息|Cerrado fines de semana y festivos|Fechado em fins de semana e feriados|Fermé les week-ends et jours fériés|Am Wochenende und an Feiertagen geschlossen|หยุดวันเสาร์อาทิตย์และวันหยุด|Tutup akhir pekan dan hari libur|Nghỉ cuối tuần và ngày lễ'''

from authored_nickname import DATA as NICKNAME_DATA,RULE_ROWS
DATA += '\n' + NICKNAME_DATA+'\n'+'\n'.join('|'.join(row) for row in RULE_ROWS)

def main():
 rows=[line.split('|') for line in DATA.splitlines()]
 assert all(len(r)==12 and all(r) for r in rows)
 assert len({r[0] for r in rows})==len(rows)
 path=ROOT/'content/locales/ui.tsv';path.parent.mkdir(parents=True,exist_ok=True)
 path.write_text('# ko\ten\tja\tzh-Hans\tzh-Hant\tes\tpt\tfr\tde\tth\tid\tvi\n'+'\n'.join('\t'.join(r) for r in rows)+'\n',encoding='utf-8')
 print(json.dumps(dict(entries=len(rows),locales=12,scope='Settings, common navigation and local reminders subset. Full game catalog is generated by translate_game.py.')))
if __name__=='__main__':main()
