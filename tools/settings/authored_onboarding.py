"""Reviewed display correction behind a stable legacy localization lookup key.

Entry cost is dynamic and the protagonist remains captain. This is an explicit
copy correction, never permission to change literal reward/cost amounts elsewhere.
"""
ENTRY_KEY='대장님을 고르고 출격하십시오.\n번개 5개로 보급대를 기습합니다.'
ENTRY_VALUES=[
 '참전 영웅을 확인하고 출격하십시오.\n출정 비용은 시작 단추에 표시됩니다.',
 'Check your participating heroes and deploy.\nThe start button shows the entry cost.',
 '参戦する英雄を確認して出撃します。\n出撃費用は開始ボタンに表示されます。',
 '确认参战英雄后出击。\n开始按钮会显示出击费用。',
 '確認參戰英雄後出擊。\n開始按鈕會顯示出擊費用。',
 'Revisa tus héroes y parte.\nEl botón de inicio muestra el coste.',
 'Confira os heróis participantes e parta.\nO botão de início mostra o custo.',
 'Vérifiez vos héros et partez.\nLe bouton de départ indique le coût.',
 'Prüfe deine teilnehmenden Helden.\nDie Starttaste zeigt die Einsatzkosten.',
 'ตรวจสอบฮีโร่ที่เข้าร่วมแล้วออกเดินทาง\nปุ่มเริ่มจะแสดงค่าใช้จ่ายในการออกเดินทาง',
 'Periksa hero yang ikut lalu berangkat.\nTombol mulai menampilkan biaya masuk.',
 'Kiểm tra anh hùng tham chiến rồi xuất phát.\nNút bắt đầu hiển thị phí tham chiến.',
]
def rows():return {ENTRY_KEY:list(ENTRY_VALUES)}
def numeric_source(source):return ENTRY_VALUES[0] if source==ENTRY_KEY else source
