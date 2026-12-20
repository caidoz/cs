# Three-hero equipment tone

User authorization: “그리고 나머지 장비들도 세명의 히어로에 대해 무기만 빼고 나머지 다 같은 톤으로 해줘.” The visual reference is the previously approved right/B sword design.

120 body designs now use the approved flat pixel tone. Each hero has eight head, torso, hand/wrist, lower-body and footwear designs. Detail order and original distinguishing palettes/forms are retained.

Published assets: 120 grid files, 120 independent menu icon exports and four patched physical icon atlases. The explicit runtime catalog selects 124 changed targets. Original selected assets, whole atlas pixels and approval metadata are archived under `content/equipment/approved-flat-body-20261220/before`.

Validation:

- All124 published resources decode to exactly the intended RGBA masters after lossless encoding.
- All120 designs changed, retaining original canvas dimensions and shared scale. Opaque bounds fit existing1×2 cards in all480 item/rotation cases.
- Every icon cell matches its registered generated source; every atlas pixel outside the120 selected cells remains exact.
- All105 weapon catalog entries and every other unselected runtime entry are unchanged relative to this task's baseline.
- Native scale, footprint, model/save, sword geometry/cooldown and item-icon crop headers remain unchanged.
- Win32 Debug build: `proj.win32/Debug.win32/cs-body-flat-20261220.exe`. This separate target avoids replacing the user's running `cs.exe`. Existing compiler/linker warnings remain; build exits successfully.
- Actual game captures: eight board upright/rotation pages covering225 gear identities plus ten icon pages. Both reviews pass,18 captures total.

Native checks use isolated local accounts and640×850 captures. No running account is reset or given inventory. Evidence: `output/body-flat-20261220/native-review.json`.

Reproduction: `python tools/items/build_body_tone.py --apply`, build the named target, then `python tools/items/verify_body_tone.py --native`. Read the versioned artwork README for full prompts, source provenance and per-hero review sheets.
