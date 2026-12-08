"""Write reviewable schedule and merge authored locale rows; no network access."""
from pathlib import Path
import json,sys
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root/'tools/settings'))
from authored_game import rows
from authored_growth_journey import rows as journey_rows
from extract_game_text import main as extract
extract()
catalog=root/'content/locales/game.tsv'
existing={line.split('\t')[0]:line for line in catalog.read_text(encoding='utf-8').splitlines() if line and not line.startswith('#')}
from authored_async_siege import rows as async_siege_rows
authored=rows();journey=journey_rows();journey.update(async_siege_rows());sources=json.loads((root/'content/locales/game-source.json').read_text(encoding='utf-8'))['entries'];lines=[]
escape=lambda value:value.replace('\\','\\\\').replace('\t','\\t').replace('\n','\\n').replace('\r','\\r')
for entry in sources:
 key=entry['source'];encoded=escape(key)
 if key in journey:lines.append('\t'.join([encoded]+[escape(value) for value in journey[key]]))
 elif encoded in existing:lines.append(existing[encoded])
 else:
  assert key in authored,('Missing authored translation',key)
  lines.append('\t'.join([encoded]+[escape(value) for value in authored[key]]))
catalog.write_text('# source\tko\ten\tja\tzh-Hans\tzh-Hant\tes\tpt\tfr\tde\tth\tid\tvi\n'+'\n'.join(lines)+'\n',encoding='utf-8')
schedule=dict(version=2,clock='Distinct increasing days of the shared game clock with an actual normal encounter or challenge win. Reopening or idle time does not grant a day. Offline device-clock trust is not anti-cheat certified.',
 modes=[dict(day=3,id=0,name='장비만 던전',rules='Only actually owned equipment cards, no companion pool; three waves, 48 actions.'),dict(day=5,id=1,name='동료만 던전',rules='Only actually owned available companions; no equipment-card supply.'),dict(day=18,id=2,name='질주하는 성',rules='Native owned castle, left/right movement, jump and automatic cannon shots, 90-second limit.')],
 milestones=[dict(day=7,gems=3000,target='16→20칸 확장 자금'),dict(day=14,gems=8000,target='20→24칸 확장 자금'),dict(day=28,gems=15000,target='24→28칸 확장 자금')],
 hero_targets=[dict(approximate_day=10,hero=1,required_fragments=100),dict(approximate_day=30,hero=2,required_fragments=100)],
 hero_acquisition=dict(date_grants=False,priority='Gunner, then Boomerang Hunter; retain all existing fragments and unlocks.',daily_free_chest=[6,2],region_clear=[3,2],region_daily_limit=3,attendance='5 on dates 7/14/21/28; 10 on the final date replacing its normal fragment amount.',budget='One daily free chest, one actual 15-encounter regional clear and calendar attendance per play day. Faster/slower play changes unlock dates. Model cohorts: Gunner 9..11 days, median 10; Hunter 30..32 days, median 30. No date gates or missing-fragment top-ups.'),
 rules=['Existing mode/hero/grid access is preserved. Earlier purchases and natural fragment unlocks remain possible.','Diamonds are claimed by the player and remain spendable currency. They do not auto-purchase grid capacity.','Grid costs stay 3000/8000/15000 and final 32 cells remain 19900 KRW only.','Each mode has one first-win reward daily: gold=(mode+1)*500*(tier+1), plus tier+1 hammers for gear, iron/5 for companions, iron/0 for shooter.','A higher selectable tier opens each seven active days after mode access, capped at tier 6. Lower tiers remain playable.','JC1 state is independent of normal MR3 and raid BR7. Suspend pauses the challenge and clears held controls.','Claims, rewards and receipts checkpoint together before reveal. Repeat settlements do not grant again.'],
 validation='Model and native fixtures are not 30 observed days, retention metrics, physical-device certification or online matchmaking.')
(root/'content/onboarding/growth-journey.json').write_text(json.dumps(schedule,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
first=root/'content/onboarding/first-four-hours/timeline.json';data=json.loads(first.read_text(encoding='utf-8'))
data['hero_options']=[dict(id='ten_thirty_fragment_targets',implemented=True,target='거너 약 10일 / 부메랑헌터 약 30일',rule='Approximate fragment acquisition targets. Unlock only at 100 collected fragments, regardless of date. No milestone top-ups; existing fragments and unlocks are preserved.')]
for milestone in data['milestones']:
 if milestone['kind']=='hero_proposal':
  milestone['kind']='long_term_milestone';milestone['goal']='거너 약 10일·부메랑헌터 약 30일은 조각 100개 획득 예상 시점';milestone['proof']='날짜별 조각 보충이나 날짜 해금 없음'
data['milestones']=[milestone for milestone in data['milestones'] if milestone['kind']!='long_term_milestone']
data['long_term_reference']='content/onboarding/growth-journey.json'
data['status']='Four-hour entry protection and early mode gates are retained. Long-term active-day milestones are implemented separately in GrowthJourney; native QA status is recorded in output/growth-journey.'
first.write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print('Prepared growth journey schedule and authored catalog rows.')
