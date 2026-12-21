# Expedition preparation and surprise entry — 2026-12-20

- Preparation hero cards are informational: common frame, shared neutral animation, no selection highlight or touch target. Each displays its actual fragment count/requirement in a cyan progress bar.
- Gold and gear text plus four material cards preview the existing expedition reward table. The description now identifies the preview and possible castle encounter.
- Expedition confirmation checks the existing unlock and energy requirements, then invokes the existing surprise encounter flow at displayed account Lv.10 after tutorial completion.
- A normal/insufficient-gold encounter decision resumes expedition settlement, not ordinary combat. No expedition energy or reward is committed before the decision. A PVP decision enters the existing frozen opponent/fee/practice flow without charging expedition energy or granting expedition rewards.
- Ordinary combat supply confirmation continues ordinary combat directly. It no longer substitutes for the expedition encounter trigger.
- Existing server probability, receipt IDs, fee/loot settlement, opponent selection policy and saved inventory remain unchanged. No server deployment or reset is required.

Validation: `tools/lobby/verify_expedition_entry.py` drives the lobby touch handler at 640x850 and 640x1408 with disposable local QA accounts. It forces existing normal and offline-practice response states to check both continuations and costs. The full Core fixture did not reach encounter confirmation; the cause was not isolated. Passing checks cover the lobby handler rather than the full input stack. They do not establish live server connectivity or real paid PVP settlement.
