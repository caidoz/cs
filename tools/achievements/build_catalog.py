"""도전과제 목록(Game Center / Google Play Games 공용)의 원본.

실행하면 docs/store/achievements_20261207.csv 를 만들고 플랫폼 한도를 검사한다.
  python tools/achievements/build_catalog.py
한도(2026-12 기준 알려진 값, 등록 전 콘솔에서 재확인): Apple 100개/총 1000점/개당 1-100점,
Google 70개(점수는 5의 배수). 둘 모두를 만족하게 40개 안팎, 5의 배수, 총합 1000 이하로 둔다.
"""
import csv, os, sys

CRLF = chr(13) + chr(10)

# id, 분류, 한글 이름, 영어 이름, 한글 설명, 영어 설명, 점수, 숨김, 단계수(0=한 번에), 판정 신호
A = [
# ---- 원정(성·스테이지) ----
("first_victory","원정","첫 승전보","First Victory","스테이지 1을 클리어하세요.","Clear Stage 1.",5,0,0,"mergeStageCleared(1)"),
("stage_conqueror","원정","원정 정복자","Conqueror of the Realm","스테이지를 하나씩 클리어하세요.","Clear every stage.",40,0,19,"클리어한 스테이지 수(1..19)"),
("stage_10","원정","중반의 문턱","Halfway There","스테이지 10을 클리어하세요.","Clear Stage 10.",15,0,0,"mergeStageCleared(10)"),
("stage_19","원정","최후의 성벽","The Last Wall","스테이지 19를 클리어하세요.","Clear Stage 19.",50,0,0,"mergeStageCleared(19)"),
("flawless_gate","원정","무결한 성문","Flawless Gate","성문 체력을 하나도 잃지 않고 스테이지를 클리어하세요.","Clear a stage without losing any gate HP.",25,0,0,"스테이지 클리어 시 성문 HP 손실 0"),
("fallen_hero_victory","원정","쓰러져도 성은 지킨다","The Castle Stands","히어로가 쓰러진 뒤에도 동료와 대포로 스테이지를 클리어하세요.","Clear a stage after your hero has fallen.",20,0,0,"히어로 쓰러짐 후 클리어"),
# ---- 성 증축 ----
("castle_05","성","성이 자란다","The Castle Grows","성을 5단계로 증축하세요.","Expand your castle to level 5.",10,0,0,"Progress 성 단계>=5"),
("castle_10","성","성채의 주인","Lord of the Keep","성을 10단계로 증축하세요.","Expand your castle to level 10.",20,0,0,"성 단계>=10"),
("castle_15","성","거대한 요새","Mighty Fortress","성을 15단계로 증축하세요.","Expand your castle to level 15.",30,0,0,"성 단계>=15"),
("castle_19","성","전설의 성","The Legendary Castle","성을 19단계로 증축하세요.","Expand your castle to level 19.",50,0,0,"성 단계==19"),
("room_max","성","완성된 방","A Room Perfected","방 하나를 Lv.5까지 강화하세요.","Upgrade a room to Lv.5.",10,0,0,"방 단계==5 가 하나 이상"),
("turret_max","성","불을 뿜는 포탑","Turret Unleashed","포탑을 Lv.5까지 강화하세요.","Upgrade a turret to Lv.5.",10,0,0,"포탑 단계==5"),
("castle_perfect","성","흠 없는 성","Flawless Castle","한 성의 모든 방과 포탑을 Lv.5로 만드세요.","Max out every room and the turret of one castle.",60,0,0,"한 성의 방·포탑 전부 Lv5"),
# ---- 합성 전투 ----
("first_merge","전투","첫 합성","First Merge","룰렛에서 얻은 장비를 처음으로 합성하세요.","Merge gear for the first time.",5,0,0,"합성 1회"),
("merge_master","전투","합성의 달인","Merge Master","합성을 100번 하세요.","Merge 100 times.",10,0,100,"누적 합성 횟수"),
("top_tier","전투","정점의 성급","Peak Rank","가장 높은 성급까지 합성하세요.","Merge up to the highest rank.",20,0,0,"6단 합성 달성"),
("wave_15","전투","열다섯 번째 파도","The Fifteenth Wave","15웨이브의 보스를 처치하세요.","Defeat the wave-15 boss.",15,0,0,"보스 처치"),
("lightning_strike","전투","번개를 부르다","Call the Lightning","번개를 처음 발동하세요.","Trigger lightning for the first time.",5,0,0,"번개 발동 1회"),
("volley_five","전투","한 방에 다섯","Five at Once","광역 포격 한 번으로 적 5마리를 처치하세요.","Defeat 5 enemies with a single area barrage.",15,0,0,"광역 포격 1회 처치수>=5"),
("monster_slayer","전투","괴물 사냥꾼","Monster Slayer","적을 10,000마리 처치하세요.","Defeat 10,000 enemies.",20,0,10000,"누적 처치 수"),
# ---- 동료·영웅·장비 ----
("first_crew","수집","첫 동료","First Companion","동료를 처음 영입하세요.","Recruit your first companion.",5,0,0,"동료 보유>=1"),
("crew_collector","수집","동료 수집가","Companion Collector","동료를 서로 다르게 64명 모으세요.","Collect all 64 different companions.",80,0,64,"보유 동료 종류 수"),
("crew_roles","수집","네 갈래의 부름","Four Callings","지휘·포격·지원·공격형 동료를 모두 보유하세요.","Own a Command, Artillery, Support and Attack companion.",15,0,0,"4개 역할군 모두 보유"),
("crew_legend","수집","신화의 동료","Mythic Companion","★6 신화 동료를 영입하세요.","Recruit a 6-star mythic companion.",30,1,0,"★6 동료 보유"),
("adjacent_synergy","수집","맞닿은 힘","Strength in Contact","인접 시너지를 처음 발동하세요.","Trigger an adjacency synergy.",10,0,0,"인접 시너지 발동"),
("three_heroes","수집","세 영웅","Three Heroes","로빈, 다이애나, 맥스를 모두 해금하세요.","Unlock Robin, Diana and Maxx.",20,0,0,"영웅 3명 해금"),
("gear_star5","수집","빛나는 장비","Radiant Gear","★5 이상의 장비를 얻으세요.","Obtain gear of 5 stars or higher.",20,0,0,"장비 성급>=5"),
("gem_socket","수집","보석을 박다","Set the Gem","보석을 장비 옆에 배치해 효과를 내세요.","Place a gem beside gear to amplify it.",5,0,0,"보석 증폭 발동"),
# ---- 보스 습격 ----
("raid_first","보스 습격","거인을 쓰러뜨리다","Giant Slain","보스 습격에서 처음 승리하세요.","Win your first Boss Raid.",15,0,0,"보스 습격 승리 1"),
("raid_veteran","보스 습격","습격 베테랑","Raid Veteran","보스 습격에서 10번 승리하세요.","Win 10 Boss Raids.",30,0,10,"보스 습격 승리 횟수"),
("raid_party","보스 습격","삼인의 총력전","All Three Strike","히어로 셋으로 보스 습격에서 승리하세요.","Win a Boss Raid with a party of three heroes.",15,0,0,"party 3명 승리"),
("raid_swarm","보스 습격","졸병 백 마리","A Hundred Foes","보스 습격에서 졸병 99마리를 모두 처치하세요.","Defeat all 99 minions in a Boss Raid.",15,0,0,"졸병 처치 99"),
# ---- 공성전 ----
("siege_first","공성전","첫 공성","First Siege","공성전에서 처음 승리하세요.","Win your first Siege.",15,0,0,"공성전 승리 1"),
("siege_veteran","공성전","공성의 명수","Siege Veteran","공성전에서 10번 승리하세요.","Win 10 Sieges.",30,0,10,"공성전 승리 횟수"),
("siege_streak","공성전","무너지지 않는 기세","Unbroken Momentum","공성전에서 5연승 하세요.","Win 5 Sieges in a row.",25,1,0,"공성전 연승>=5"),
# ---- 일상·계정 ----
("tutorial_done","시작","수습 기사","Squire","튜토리얼을 끝까지 마치세요.","Complete the tutorial.",5,0,0,"튜토리얼 완료"),
("attendance_7","일상","일주일의 약속","A Week's Promise","7일 동안 접속하세요.","Play on 7 different days.",10,0,7,"서로 다른 접속일 수"),
("attendance_30","일상","성의 단골","Castle Regular","30일 동안 접속하세요.","Play on 30 different days.",25,0,30,"서로 다른 접속일 수"),
("gold_million","일상","금고가 가득","Overflowing Vault","누적 골드 1,000,000을 모으세요.","Earn 1,000,000 gold in total.",10,0,0,"누적 골드"),
("account_linked","일상","이름을 남기다","Make Your Mark","소셜 계정을 연동하세요.","Link a social account.",5,0,0,"계정 연동 성공"),
]

def main():
    ids = [a[0] for a in A]
    assert len(ids) == len(set(ids)), "중복 id"
    total = sum(a[6] for a in A)
    assert all(a[6] % 5 == 0 and 5 <= a[6] <= 100 for a in A), "점수는 5의 배수, 5..100"
    assert total <= 1000, f"총점 {total} > 1000"
    assert len(A) <= 70, "Google 한도 70개"
    assert all(len(a[2]) <= 45 and len(a[3]) <= 45 for a in A), "이름 길이"
    out = os.path.join(os.path.dirname(__file__), "..", "..", "docs", "store", "achievements_20261207.csv")
    with open(out, "w", encoding="utf-8-sig", newline="") as f:
        w = csv.writer(f)
        w.writerow(["id", "category", "name_ko", "name_en", "desc_ko", "desc_en", "points", "hidden", "incremental_steps", "client_signal"])
        w.writerows(A)
    hdr = os.path.join(os.path.dirname(__file__), "..", "..", "Classes", "Data", "AchievementCatalog.h")
    lines = ["#pragma once", "// Generated by tools/achievements/build_catalog.py. Do not edit.", "namespace Achievements {", "enum Id {"]
    lines += [f"	{a[0].upper()}," for a in A]
    lines += ["	COUNT", "};", "struct Def { const char* key; int points; int steps; bool hidden; };",
              "inline const Def& def(int i) {", "	static const Def table[COUNT] = {"]
    lines += [f'		{{"{a[0]}", {a[6]}, {a[8]}, {"true" if a[7] else "false"}}},' for a in A]
    lines += ["	};", "	return table[i < 0 ? 0 : (i >= COUNT ? COUNT - 1 : i)];", "}", "}", ""]
    with open(hdr, "w", encoding="utf-8", newline="") as f:
        f.write(CRLF.join(lines))
    print(f"{len(A)} achievements, {total} points, hidden={sum(a[7] for a in A)}, incremental={sum(1 for a in A if a[8])}")
    print("->", os.path.normpath(out))

if __name__ == "__main__":
    sys.exit(main())
