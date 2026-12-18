"""Apply only the new lobby and monster journal copy, preserving other translations."""
from pathlib import Path
import argparse,re
ROOT=Path(__file__).resolve().parents[2]
ROWS={
'자원 수령':'Collect Resources|資源受取|领取资源|領取資源|Recoger recursos|Coletar recursos|Collecter les ressources|Ressourcen abholen|รับทรัพยากร|Ambil sumber daya|Nhận tài nguyên',
'성 생산 자원':'Castle Resources|城の生産資源|城堡产出资源|城堡產出資源|Recursos del castillo|Recursos do castelo|Ressources du château|Burgressourcen|ทรัพยากรจากปราสาท|Sumber daya kastel|Tài nguyên lâu đài',
'빠른 탐색':'Quick Explore|クイック探索|快速探索|快速探索|Exploración rápida|Exploração rápida|Exploration rapide|Schnelle Erkundung|สำรวจด่วน|Jelajah cepat|Khám phá nhanh',
'탐색 준비':'Prepare Exploration|探索準備|准备探索|準備探索|Preparar exploración|Preparar exploração|Préparer une exploration|Erkundung vorbereiten|เตรียมสำรวจ|Siapkan jelajah|Chuẩn bị khám phá',
'탐색 시작':'Start Exploration|探索開始|开始探索|開始探索|Iniciar exploración|Iniciar exploração|Lancer une exploration|Erkundung starten|เริ่มสำรวจ|Mulai jelajah|Bắt đầu khám phá',
'탐색 보상':'Exploration Rewards|探索報酬|探索奖励|探索獎勵|Recompensas de exploración|Recompensas de exploração|Récompenses d’exploration|Erkundungsbelohnungen|รางวัลสำรวจ|Hadiah jelajah|Thưởng khám phá',
'전투 없이 즉시 골드와 장비를 획득합니다':'Instantly obtain gold and equipment without combat.|戦闘なしでゴールドと装備を即座に獲得します。|无需战斗，立即获得金币和装备。|無需戰鬥，立即獲得金幣和裝備。|Obtén oro y equipo al instante sin combatir.|Obtenha ouro e equipamento sem combate.|Obtenez immédiatement de l’or et de l’équipement sans combat.|Erhalte sofort Gold und Ausrüstung ohne Kampf.|รับทองและอุปกรณ์ทันทีโดยไม่ต้องต่อสู้|Dapatkan emas dan perlengkapan langsung tanpa bertarung.|Nhận ngay vàng và trang bị mà không cần chiến đấu.',
'「빠른 탐색」은 즉시 전리품을 얻어요':'Quick Explore grants loot instantly.|「クイック探索」で戦利品を即座に獲得します。|“快速探索”可立即获得战利品。|「快速探索」可立即獲得戰利品。|La exploración rápida otorga botín al instante.|A exploração rápida concede saques na hora.|L’exploration rapide donne du butin immédiatement.|Schnelle Erkundung gewährt sofort Beute.|สำรวจด่วนเพื่อรับของรางวัลทันที|Jelajah cepat memberi jarahan langsung.|Khám phá nhanh để nhận chiến lợi phẩm ngay.',
'보상을 지급하지 못해 탐색을 취소했습니다.':'Exploration canceled because rewards could not be granted.|報酬を付与できなかったため探索を中止しました。|无法发放奖励，已取消探索。|無法發放獎勵，已取消探索。|Exploración cancelada al no poder entregar las recompensas.|Exploração cancelada por falha na entrega de recompensas.|Exploration annulée : récompenses indisponibles.|Erkundung abgebrochen, da Belohnungen nicht vergeben werden konnten.|ยกเลิกการสำรวจเนื่องจากไม่สามารถมอบรางวัลได้|Jelajah dibatalkan karena hadiah tidak dapat diberikan.|Đã hủy khám phá vì không thể trao thưởng.',
'몬스터 도감':'Monster Journal|モンスター図鑑|怪物图鉴|怪物圖鑑|Bestiario|Bestiário|Bestiaire|Monsterlexikon|สมุดมอนสเตอร์|Buku monster|Sổ quái vật',
'누적 처치 %d마리':'Total defeated: %d|累計討伐：%d体|累计击败：%d只|累計擊敗：%d隻|Derrotados: %d|Derrotados: %d|Vaincus : %d|Insgesamt besiegt: %d|กำจัดสะสม %d ตัว|Total dikalahkan: %d|Đã hạ tổng cộng: %d',
'%d마리':'%d defeated|%d体|%d只|%d隻|%d derrotados|%d derrotados|%d vaincus|%d besiegt|%d ตัว|%d dikalahkan|%d con',
'%d마리%s':'%d defeated%s|%d体%s|%d只%s|%d隻%s|%d derrotados%s|%d derrotados%s|%d vaincus%s|%d besiegt%s|%d ตัว%s|%d dikalahkan%s|%d con%s',
'모험에서 처치할 때마다 기록 · 종별 달성 보상':'Adventure kills recorded individually · Each species reward once|冒険の討伐を個別記録・各種の報酬は1回|逐个记录冒险击杀 · 每种奖励限领一次|逐個記錄冒險擊殺 · 每種獎勵限領一次|Registra bajas en aventura · Cada recompensa una vez por especie|Registra abates na aventura · Cada recompensa uma vez por espécie|Chaque élimination d’aventure est comptée · Chaque récompense une fois par espèce|Abenteuerabschüsse einzeln erfasst · Jede Belohnung einmal je Art|บันทึกการกำจัดในการผจญภัย · แต่ละรางวัลรับได้ครั้งเดียวต่อชนิด|Catat setiap monster di petualangan · Tiap hadiah sekali per jenis|Ghi từng quái hạ trong phiêu lưu · Mỗi thưởng nhận một lần mỗi loài',
'도감 보상을 받았습니다':'Journal reward collected.|図鑑報酬を受け取りました。|已领取图鉴奖励。|已領取圖鑑獎勵。|Recompensa del bestiario recogida.|Recompensa do bestiário coletada.|Récompense du bestiaire récupérée.|Lexikonbelohnung abgeholt.|รับรางวัลสมุดแล้ว|Hadiah buku diterima.|Đã nhận thưởng sổ quái vật.',
'보상을 보관했습니다. 저장을 재시도합니다':'Reward retained. Retrying save.|報酬を保持しました。保存を再試行します。|奖励已保留，正在重试保存。|獎勵已保留，正在重試儲存。|Recompensa guardada. Reintentando guardar.|Recompensa mantida. Tentando salvar novamente.|Récompense conservée. Nouvelle tentative de sauvegarde.|Belohnung behalten. Speichern wird erneut versucht.|เก็บรางวัลไว้แล้ว กำลังลองบันทึกใหม่|Hadiah disimpan. Mencoba menyimpan ulang.|Đã giữ thưởng. Đang thử lưu lại.',
'대시 어택':'Dash Attack|ダッシュアタック|冲刺攻击|衝刺攻擊|Ataque veloz|Ataque em disparada|Attaque éclair|Sprintangriff|โจมตีพุ่ง|Serangan terjang|Đánh lướt',
'내려찍기':'Downward Strike|叩きつけ|下劈|下劈|Golpe descendente|Golpe descendente|Frappe plongeante|Abwärtsschlag|โจมตีลงพื้น|Hantaman bawah|Đánh bổ xuống',
}
def apply():
 for relative in ('content/locales/game.tsv','Resources/locales/game.tsv'):
  p=ROOT/relative;lines=p.read_text(encoding='utf-8').splitlines();positions={line.split('\t')[0]:i for i,line in enumerate(lines) if line and not line.startswith('#')}
  for source,translations in ROWS.items():
   values=translations.split('|');assert len(values)==11,source
   line='\t'.join([source,source]+values)
   if source in positions:lines[positions[source]]=line
   else:lines.append(line)
  p.write_text('\n'.join(lines)+'\n',encoding='utf-8')
 print(f'PASS {len(ROWS)} authored strings in 12 locales; unrelated translations preserved')
def check():
 from fontTools.ttLib import TTFont
 glyphs=set().union(*(set(TTFont(ROOT/'Resources/fonts'/f).getBestCmap()) for f in ('neodgm.ttf','unifont-16.0.01.otf')))
 fmt=re.compile(r'%(?:\d+\$)?[-+ #0]*\d*(?:\.\d+)?(?:ll|l)?[diufgs]')
 for relative in ('content/locales/game.tsv','Resources/locales/game.tsv'):
  table={r[0]:r[1:] for r in (line.split('\t') for line in (ROOT/relative).read_text(encoding='utf-8').splitlines() if line and not line.startswith('#'))}
  for source,translations in ROWS.items():
   values=[source]+translations.split('|');assert table[source]==values,source
   for value in values:
    assert fmt.findall(value)==fmt.findall(source),(source,value)
    assert all(ord(c)<=31 or ord(c) in glyphs for c in value),(source,value)
 print(f'PASS {len(ROWS)} new strings: 12 locales, formats, fonts and source/runtime catalogs')
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--check',action='store_true');args=p.parse_args()
 check() if args.check else apply()
