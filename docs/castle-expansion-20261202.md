# Castle management and expansion

- Header shows the selected castle's name. Normal navigation exposes only the current castle and its immediate successor; previous castles are retired from this view.
- The current exterior runs on a rail with continuously rotating wheels. The next castle uses the same exterior, wheel and turret geometry in a near-black silhouette. Its confirmation preview shows the full artwork.
- Expansion requires every actual room and the turret at level 5, plus the displayed gold price. Stage completion is unrelated. The transaction rechecks requirements, ownership, price, balance and save conflicts before granting the next castle once.
- The current castle's expansion action is absent until its upgrades are complete, and absent at the final castle. The next-castle preview can open the requirements dialog even before completion; confirmation stays disabled and explains the missing upgrades.
- Confirmation displays the next castle, cost, balance and construction time. The existing transaction is immediate; the UI explicitly says “즉시 완료”. No unsupported countdown or offline construction timer is implied.
- Castle menu gestures dispatch on release only when the initial and final commands match and movement stays below 8 logical pixels. Dragging a turret or room scrolls without opening its upgrade dialog.

Validation: model tests cover all 19 castles with zero stage clears, insufficient gold, incomplete rooms and repeated confirmation. Native reviews at 640×850 and 640×1408 exercise drag versus tap, hidden expansion actions, successor-only navigation, locked requirements, successful expansion and terminal behavior. Button contract and runtime asset catalog remain checked.
