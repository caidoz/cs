# Companion cards and interrupted tutorial recovery

## Runtime changes

- Companion collection uses the equipment collection's six columns, 8px gaps, 240:332 card proportions and 10px row spacing. Native card backgrounds/rarity rims remain unchanged. Every card has its actual owned/required bar; unowned entries show 0/1. Card input is clipped to the visible list.
- The opening boss's authored one-star teaching companion is Grandfa. The earned terminal boss chest now recruits that same companion once, through the existing transactional reward path and HintCrewReward receipt. The companion menu unlocks with that receipt; expedition still requires the first regular stage clear.
- An interrupted tutorial remains resumable while its admitted preparation or valid paid run exists, independently of whether its resume prompt has already been shown. A genuinely abandoned unfinished guide returns to departure rather than silently becoming complete.
- If an older lobby reset already replaced a saved later-wave tutorial step with departure, resume repairs the step from the existing run's wave/pending-tutorial state. It does not replace the board, enemies, rewards or admission.

## Verification records

Native captures, cold-restart accounts, per-assertion traces and build logs are under `output/crew-cards-tutorial-resume-20261231`. The bounded onboarding input run is under `output/rail-story/crew-tutorial-20261231-1408`.

Initial failed verification attempts are retained. These identified obsolete fixture assumptions: an unfinished onboarding overlay in the collection fixture, asynchronous save termination before a checkpoint, and a one-second preparation timeout shorter than the native boarding transition. They are not balance evidence. No continuous playtest was resumed and no user account was reset.

Final bounded checks passed:

- Release native 640x1408 and 640x850: all 64 collection entries, matching six-column equipment dimensions, clipped input, top/middle/final captures and actual Core card-to-detail input. Records: `captures.json` and `native-1408-1798709299577154500`, `native-850-1798709316589566400`.
- Debug two-process native restart: actual admission debited once, closed resume prompt retains the lesson, admitted preparation survives hidden screens, abandonment does not complete the guide, cold restart restores the paid journal and CrewSkill step, Core continue preserves entry energy/RNG/wave/enemy HP, and the actual caption reappears. Record: `recovery-1798709353543003700/validation.json`.
- First-boss teaching supply contains exactly one authored one-star companion; earned boss receipt recruits it without gold/energy grants, unlocks the crew menu and cannot duplicate on replay. This bounded fixture invokes the real reward function; it is not a natural combat/balance result.
- Debug and Release build and protected resource validation passed. No runtime images, actor scales, source fonts or global combat clocks changed.

The fresh Core onboarding run `output/rail-story/crew-tutorial-final-20261231-1408` passed actual departure/preparation, the first two encounters, a single tree-boss arrival, exactly one teaching companion reveal, the named drag/adjacency caption and its real native skill contact. It then lost naturally at the miniboss (hero HP 0, enemy HP 340/520). That run is **not** a completed-onboarding pass. Its account, traces and STOP are preserved; the bounded review was stopped without revival, funding, forced victory or balance edits. The boss recruitment/idempotence checks above are separate bounded receipt checks.
