# Ordinary warehouse placement requires dragging

The ordinary supply warehouse tap path called SupplyScene::add, which appended an inventory block to the tray and automatically chose an empty board position. Only tutorial stock rejected this shortcut. This caused ordinary equipment to load on a click, unlike the intended drag interaction.

The shared warehouse tap/legacy action now only shows a drag instruction. All explicit loading goes through the existing drop path, which uses the actual release position, footprint, ownership, supply allowance and collision checks. Starting protected formation packing is unchanged. Board selection/movement, returning removable cards to stock, horizontal catalogue scrolling and cancellation retain their existing handlers.

The isolated BattleSupplyNativeReview now verifies an actual ordinary warehouse tap and the legacy action preserve formation and used supply, before continuing the existing native drag, scrolling, budget, cancellation and paid-entry checks. Older diagnostic fixture additions now use explicit legal drop positions rather than relying on the removed auto-placement shortcut.

Evidence and build hashes: output/supply-drag-only-20261231. Accounts, paid journals, costs, inventory ownership, clocks and continuous campaign STOP are preserved.

Validation: the focused native review passed on Debug 640x1408, Debug 640x850 and Release 640x850. Each verified actual admission once, recoverable paid preparation, protected initial supply, unchanged formation/supply after an ordinary Core tap and legacy action, unchanged formation after cancellation, and one supply charge after the actual Core drag. Owned account assets remained unchanged. Captures were visually inspected. The initial outdated admission-fixture failure remains in the non-verified directories; the updated fixture uses current completed-onboarding state and waits for actual arrival gates, without shortening production animation clocks. Full legacy warehouse stress checks were not rerun as part of the focused result.
