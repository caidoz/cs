# Supply invitation before named companion reveal

User requested neutral supply guidance before the roulette, then the actual
companion's name and explanation of enabling hero skills after arrival.

Only runtime allowance: `Classes/MergeTutorialRuntime.inc`. Immutable baseline:
`output/crew-reveal-guide-20261224/scope-before.json`.

CrewSupply now invites another supply/roulette spin without predicting a sword
companion drop. CrewMerge and CrewSkill captions wait for settled results, resolve
the actual crew identity from retained reel symbols present on the board (with
merge-result and board fallbacks), and use the existing localized canonical crew
name. The reveal title includes the name with the appropriate Korean subject
particle; its description explains enabling the hero skill, followed by the actual
merge/attack instruction. No identity is hardcoded into the reveal caption.

No change to teaching drops, probabilities, ownership, star levels, contacts,
timing, skill rules, actor/card scales, progression, account saves or paid clocks.
Existing target/highlight and mandatory tutorial input rules are retained.

Native isolated review drives actual preparation and battle to CrewSupply, spins
the real roulette, waits for arrival, captures the named skill guide and presses
the actual attack action. At 850 and 1408 heights it checks neutral pre-spin copy,
canonical result name and the real skill action; it stops after this targeted
lesson input and does not claim full battle completion. All fixture accounts,
captures and logs remain under the output. Continuous F2P remains stopped.
