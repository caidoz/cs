# White UI text with lower shadow

The shared DrawTextStrSystem path now uses white ink for ordinary UI, including bright buttons that previously selected PixelTextStyle::Dark. The existing black lower shadow (alpha 145, offset 0/-2) remains; no global outline was added. Maplestory Bold, cmap-based multilingual fallback, explicit green upgrade gains and native combat/HIT artwork remain unchanged.

Debug Win32 build passed as proj.win32/Debug.win32/cs.white-shadow.exe. Isolated native 640x1408 title/lobby/battle captures passed in output/white-shadow-20261226/capture.log; lobby.png was visually inspected. Build log: output/white-shadow-build.log. No live account, running process, clock or continuous campaign was changed.
