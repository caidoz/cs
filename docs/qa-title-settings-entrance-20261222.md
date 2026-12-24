# Title settings entrance

The title settings icon previously appeared at its final location before the title logo arrived. The user requested an animated entrance.

Runtime scope: `Classes/TitleLoginFlow.inc` only. Reuse the title logo's existing 0.45–1.75 second smooth horizontal entrance, restoring the shared motion state immediately after drawing. Keep the existing 56px settings face, final position, command, popup behavior and 1.95-second title input gate. Lobby departure remains on its existing path.

`Classes/TitleBrandReview.inc` adds an opt-in isolated presentation capture at five entrance ages. `tools/ui/verify_title_settings_entrance.py` checks actual cyan gear edges move onto the screen at 640x850 and 640x1408, settled gear pixels remain identical, and settings input is absent until the existing title gate completes.

Evidence and immutable scope baseline: `output/title-settings-entrance-20261222/`. The previous tested executable is `cs-studio-width-final-20261222.exe`; the updated executable is `cs-title-settings-entrance-20261222.exe`. No account or continuous campaign is used.
