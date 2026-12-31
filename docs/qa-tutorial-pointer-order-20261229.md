# Tutorial pointer order - 2026-12-29

User correction: instructions must precede the touch hand; the hand must indicate an action the player can actually perform.

Shared TutorialPointerPresentation defines a 0.7s reading interval and a scoped permission for guide-owned hand painting. DrawHand and DrawHandAtTarget suppress underlying legacy menu hands while story/castle onboarding owns guidance. Shared guide hands retain their native animation, geometry and artwork, but render after the caption interval and only outside touchDisable and turn announcements.

Castle tutorial restarts visibility timing when hidden by another scene/modal or when no real target/caption exists. Its readable input threshold now matches the hand threshold after the existing 0.9s screen-settle delay. Battle tutorial action starts use that same readable gate. Lobby hints wait for entry to settle and show their text before their pointer.

Rail story uses the same input-readiness gate for pointer and initial pointer-down, including the first departure action. It requires a recently drawn caption, elapsed reading time, completed lobby entry and normal input availability. Changed instructional copy restarts reading time. Existing ongoing pointer releases and actual action handlers remain intact.

Crew strategy placement/action hands wait until the real acknowledgement release; before confirmation, the described drag is not accepted and no drag hand is painted. Existing source/recipient planning, acknowledgement, grid drag and native actions remain unchanged.

Validation: native 640x1408 and 640x850 presentation captures explicitly test early caption/no hand, readable caption/hand, input blocked/no hand, legacy underlay suppression and unchanged account/journal. These are isolated visual fixtures, not natural campaign evidence. Native hero strategy test passes real confirmation, drag and combat input. Named-room guide test passes explanation acknowledgement, unchanged gold/materials/level, repeated-ack protection and separate room selection. Build resource and protected castle-art checks pass; existing compiler warnings remain in build.log.

Evidence: output/tutorial-pointer-order-20261229, output/item-series/runtime/tutorial-pointer-order-20261229-{1408,850}, output/item-series/runtime/crew-strategy-hero-1408, output/tutorial-tabs-flow-20261225/room-1408-1798507822971876900. No campaign reset or continuous play resumed. Tested executable replacement waits for the shipping game to exit normally.
