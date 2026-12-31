# Held equipment information below stage progress

The held-card help panel used a fixed top of screen height minus 112 logical pixels. The stage-progress header now reserves its own 88-pixel protected rectangle plus the actual safe-area/exit offset, so the old independent help position could overlap it.

Normal battle held-card help now derives its top from combatProgressHeaderBox: header.y - header.h - 12 * layout.scale. The 112-pixel help height, width, contents, font and drag behavior stay unchanged. The information remains fixed while the finger moves. Siege and defense, which do not paint the normal stage-progress header, retain their previous positions. No equipment identity, dimensions, damage, inventory, paid state, account or clocks change.

Validation is build/static for this small placement change. It reuses the same header geometry as the actual progress painter, including top safe-area and short/tall layout offsets; it does not introduce a duplicated fixed screen coordinate or a new test fixture. Existing manual simulators and phone installations are not replaced. Evidence: output/held-help-position-20261231/build.log. Simulator executable: proj.win32/Debug.win32/cs-held-help-20261231.exe.
