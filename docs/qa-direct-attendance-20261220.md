# Direct startup attendance ? 2026-12-20

User requested opening the calendar and granting attendance directly, without Details or Next Announcement.

- Removed the session announcement card queue, including free-supply and growth introduction cards.
- Settled lobby opens the actual attendance calendar once per account session when today is claimable.
- Calls the existing attendance command: eligibility check, authored reward, receipt marking, save/checkpoint and reward presentation stay together.
- Already claimed days do not reopen; returning to the lobby does not replay the calendar.
- Free supply and growth rewards remain accessible through existing menus.
- Native review uses a separate QA account and checks direct calendar entry, claimed day, duplicate prevention and no replay.

The normal executable was in use during validation; use the PreviewTargetName build property for a separate executable without stopping the user's game.
