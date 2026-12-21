# Completion notifications — 2026-12-21

User requested notifications when construction finishes or energy reaches capacity.

Existing Android/iOS background reminders already cover energy and construction. Added castle repair completion under the construction preference, using independent tag 503 so it cannot replace either reminder. Android cancellation and reboot/package-update restoration now include that tag; iOS uses the existing UserNotifications bridge.

Scheduling reads existing timestamps only. Foreground entry cancels outstanding reminders. Completed/acknowledged repairs, disabled preferences, already-full energy and expired deadlines do not generate reminders. No save layout, rewards, receipts or paid timers changed. Continuous F2P remains stopped.

Validation: compiled and ran tools/settings/test_notifications.cpp with MSVC C++14. Passed energy timing, independent simultaneous reminders, opt-outs, expired/settled repairs and deadline bounds. Mobile delivery has not been tested on a physical device; OS permission and the game's push toggle must both be enabled. Android idle-mode scheduling may be delayed by the OS.
