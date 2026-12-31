# Boxed full-pose progress monsters / 2026-12-30

The legacy DrawIcon(ICON_SUMMON) explicitly clips to an authored reward/portrait crop. The header normalized only that clipped region, so tall monsters such as the red tree remained visibly truncated. The progress header now paints a dark 42x42 square with the existing completed/upcoming rim, then calls the same native DrawCmfDetail renderer directly for the existing enemyBigIconPos pose. Complete CMF bounds determine one uniform zoom into the 36px interior; centered drawing retains the whole silhouette with 3px padding instead of stretching or cropping to fill a square. CMF/motion validation and native load happen before accessing bounds.

The explicitly flagged enemy identity, 30px 15-encounter reference pitch, centered short rows, enlarged caption/points/header, native source artwork, mechanics, accounts and clocks remain unchanged. USER STOP remains active; normal builds and static sizing checks only, no simulator/continuous QA launches.

Static validation passed all 9001 native CMF full-pose bounds including the renderer's integer center offsets, fitting inside the 42px square; 3/5/12/15-row centering, header clearance and adjacent-point clearance also passed. Source inspection confirms the cropped SUMMON renderer is absent from the progress header. Evidence: output/boxed-progress-bosses-20261230/static-portrait-checks.json. No native simulator was launched.

Normal Debug and Release builds both passed. Matching installers replace cs.exe only after exit; older pending glove installer was superseded. They never launch a game. USER STOP and all accounts/paid journals remain preserved.
