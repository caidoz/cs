# Menu cards, direct lobby returns and attendance — 2026-12-21

User scope: finish the paused shop and unit-card presentation, remove formation
expansion from package merchandise, close direct lobby icon menus back to the
lobby, and replace the two stacked attendance rewards with one hero-fragment
reward on fragment days.

The package catalog now groups the original offers in cream cards with a blue
title strip, unchanged approved product art, explicit aggregate reward amounts,
and raised price/detail actions. Pass amounts include both free and premium
tracks; chest and material counts are listed separately. The product IDs,
localized prices, visibility checks, entitlements and purchase commands remain
unchanged. Formation expansion moves to the existing companion menu via a
visible raised action. The underlying grid costs, ownership and saves do not
change. Existing daily/monthly supply claims remain under the treasure tab.

Hero and companion frames share the unit-card treatment and inset progress
bar. Battle preparation uses portrait cards and retains the previous portrait
pixel zoom. The start action moves below the cards so its title clears the
bars. The equipment header displays the actual fragment-growth progress for
owned heroes and acquisition progress for locked heroes. The reserve of 100
unlock fragments is excluded from growth progress. Original character models,
source art and world scales are unchanged.

Attendance days 7/14/21/28 give only 5 fragments; day 30 gives only 10 fragments.
Other dates retain their authored currency rewards. When all heroes are at
maximum level, the original currency reward replaces the fragment card. Paint
and grant use the same reward selector. All calendar rows have the same 126px
height. The 30-claim cycle, completed receipts and daily claim gate are retained.

Direct lobby pass/calendar/package views keep their return origin and close to
the lobby through either back control. Details entered from the shop retain
their return to the shop catalog. This origin handling was included in the
preceding phone test build; this pass verifies it together with the new menus.

Exact runtime scope relative to output/menu-cards-final-20261221/scope-before.json:

- Classes/AttendanceCalendar.h
- Classes/AttendanceCalendarView.inc
- Classes/ProgressionRuntime.inc
- Classes/ShopRuntime.inc
- Classes/EquipmentMenuV2.inc
- Classes/MenuRenewalEquipment.inc
- Classes/Func_Menu.cpp
- Classes/Func_MergeRoulette.cpp
- Classes/StartupEventPopup.inc
- Classes/MenuCardsReview.inc (explicit disposable-account debug fixture only)

Validation: progression transaction/receipt tests; native and outdoor scale
guards; exact per-file release scope check; isolated native captures at 640x850
and 640x1408; real lobby icon navigation; one-close return and shop-origin return;
fragment-only day-7 grant, duplicate prevention and all-max currency fallback;
visible companion formation entry and absence of expansion in package pages.
Before/after gallery: output/menu-cards-final-20261221/index.html.
Final frozen source/resource hashes: validated-source.json in that directory.

Android standalone ARM64 APK is built with the existing release signing config
and packaged using --scope-baseline against that frozen manifest. Packaging
checks every approved asset byte, native ABI delivery and debug-symbol removal.
Physical-device execution is not claimed. Continuous F2P remains stopped.
