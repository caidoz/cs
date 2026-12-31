# Shield recovery during allied attack / 2026-12-30

The previous finish/finishField called chargeGuard after enemy counter settlement, erasing damage immediately. New actual attack and cannon admission restores the existing worn + defensive-board amount once, after effects are gathered and before any enemy contact. Supply/pass does not recover. Clamping, existing weak-heal debuff percentage, dead-hero gates, max-health and stage-completion full recovery remain unchanged.

Optional GUARDPHASE1 metadata preserves the timing already paid for a saved queue. Legacy journals without it roundtrip unchanged and finish their original settlement; their next actual attack/cannon/pass adopts the new timing. Saved new actions never heal twice when resumed. Failed/blocked actions return before recovery. The existing guard-display bridge reports actual capped gain; new actions suppress the former decorative nominal per-armor gain, preventing a second apparent recovery.

Simulator and continuous QA remain explicitly USER STOPped. Validation uses standalone model execution and normal builds only. No campaign is reset/resumed and no saved account/paid queue is rewritten by tooling.

Standalone model execution passed (exit 0), including actual takeCounter damage remaining unhealed after finish, attack/cannon once, pass/no healing, cap, busy-action rejection, new/legacy paid save roundtrips and all 1500 encounter arrays. Final executable timestamp is newer than the test source. Evidence: output/attack-phase-shield-20261230/model-results.json and model-verification-final.log.

Normal Debug and Release builds both passed. Matching installers only replace cs.exe after exit; they never launch a game. Prior waiting stage-progress installer superseded; all cumulative UI changes remain included. USER STOP and campaigns are unchanged.
