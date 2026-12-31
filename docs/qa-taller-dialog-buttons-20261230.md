# Taller dialog actions and explicit simulator STOP / 2026-12-30

Shared UiDialogButtonRect now supplies 72px rather than 48px action height, retaining the existing 176px maximum width and 42px lower clearance. Both DrawUiDialog painting and native manual hit paths consume the same rectangle. The buttons grow upward by 24px; no label, fill, handler, admission, account or clock changes.

The user explicitly stopped automatic simulator launches. USER STOP is written to outer session -14 and its same -08 campaign; the matching continuous QA process tree was terminated. No user cs.exe process was terminated. Process inspection confirms no QA simulator or continuous supervisor remains. Accounts, pending paid-run journal, wall start and prior failure evidence remain intact. No new session or simulator-based checks will run for this change.

Static geometry checks passed for three screen-width scales and one/two/three actions, confirming 72px native height, unchanged lower clearance, nonoverlapping centered widths and common paint/hit rectangle use. Evidence: output/taller-dialog-buttons-20261230/static-layout-checks.json. No simulator/review fixture was launched.

Both normal Debug and Release builds passed. Installers only replace each matching cs.exe after exit; they never start a game. Continuous QA remains explicitly USER STOPped and no replacement supervisor was created.
