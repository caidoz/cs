# Castle upper-facility close-up clipping (2026-12-17)

User observed a rectangular missing upper castle during the completion close-up. Reproduced on displayed castle 8, top room (castle=7, part=0). Before: output/facility-focus/850/castle-7-part-0-1797518739226315000/room-focus.png. Roof geometry cuts off along an old viewport edge, leaving the background as a rectangle.

Cause: native sprites were CPU-cropped against the pre-camera viewport, then the completion camera enlarged and moved them. Art originally outside that viewport had already been removed. The source clip now uses the inverse camera transform, conservatively rounded outwards, without clamping it back to the untransformed viewport. During facility completion the world uses the full viewport behind the pinned HUD/captions. Source clipping and transforms are restored before drawing UI.

No texture edits, facility geometry, construction cost/timer, commit/acknowledgement, saved levels or rewards change. Existing current F2P account is backed up and retained.

Native fixture is parameterized by castle and room, in an isolated account. Checks cover exact target focus, pinned UI transform restoration, one payment, durable committed receipt, return and no replay. Default castle-5 fixture passed before reproduction. Top-room fixtures are rerun at 640x850 and 640x1408 after the fix; logs are output/castle-top-after-final.log. Desktop viewport checks are not physical-device certification.

Final builds succeeded. Top-room native fixtures passed both 640x850 and 640x1408, including the turret scenario and camera return. Final inspected screenshot: output/facility-focus/850/castle-7-part-0-1797518989188804100/room-focus.png; roof and lower castle both remain drawn. Ongoing account checkpoint preserved at day 49.
