# Battle action button size - 2026-12-19

The shared menu sizing adapter treated the icon-only cannon, attack and roulette actions as 96x48 content buttons. Their authored portrait slots are approximately 189x64 at 640px width. A dedicated BattleActionSize role now retains these existing layout rectangles in DrawUiActionButton, including authored larger touch geometry on adaptive layouts. Regular menu sizing remains unchanged. Button artwork and input mappings use the same full rectangle; combat costs, actions and saves are unchanged.

Validation:

```
tools\ui\test_buttons.cmd
python tools/ui/verify_battle_button_size.py --exe cs.local-nickname.exe
```

Sizing tests cover battle rectangles at three scales and two authored heights alongside the existing shared-menu contract. The native renderer records enabled/disabled battle controls at 640x850 and 640x1408 and checks exact drawing/input rectangle equality.
