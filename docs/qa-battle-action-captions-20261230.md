# Grouped battle actions and focused boss portraits / 2026-12-30

The three bottom combat actions now explicitly request 32px captions rather than the prior 28px automatic size. BattleActionSize uses a 12px icon-caption gap rather than 8px. Existing measured UiAction::place centers the entire icon + gap + caption group, not the caption by itself. Original 44px icons, 70px faces, input bounds, state fills and disabled/pressed behavior remain unchanged. Font measurement/fitting and the existing single thin edge are reused.

Follow-up to full-body boss portraits: the user correctly noted that a complete tall body looks too small. Keep the 42px square/rim and use the existing per-monster authored enemyBigIconPos focus for a larger face/upper-body portrait. A square crop (85% of the shorter native side) covers the interior uniformly; focus is clamped inside complete CMF bounds. Draw the original native pose directly and restore all four clip edges afterward. Boss identity and source artwork are preserved; this intentionally supersedes whole-body fit.

USER STOP remains in effect. Validation uses normal builds and static font/layout/crop checks only, with no native QA/simulator launch or account changes.

Both normal Debug and Release builds passed. Static checks measured the unchanged official Maplestory Bold at 32px for all three Korean captions and verified centered icon+12px-gap+text groups within native faces. All 9001 native pose bounds passed square focus-clamping checks. Evidence: output/battle-action-captions-20261230/static-layout-checks.json and normal build logs/manifests. Matching installers replace cs.exe only after exit and never launch a game. No simulator or continuous QA launched; accounts and USER STOP unchanged.
