# Finish supplies before enemy arrival

Supply preview does not draw enemy bodies, rear bosses or native enemy projectiles. The temporary preview Run has attacking=false and is restored afterward, so paid saved combat/queued actions are not rewritten by rendering. Hero/companions and real equipment placement remain visible at existing scale.

Actual setup confirmation retains the existing paid journal and smooth0.42s world join, then starts the normal WaveTransition just before materialization. Its existing spawn audio/boss arrival/input gates and first PLAYER TURN order are reused, without replaying travel/grid assembly or auto-attacking. Admission, encounter data/RNG, costs, saves and ownership remain unchanged.

PASS actual native Core opening, supply wait and completion at640x1408 and640x1069. Enemy drawn/body flags remain false through preparation. Setup completion queues arrival, keeps first-frame rail/grid positions, does not double-charge, and enemy drawn/body flags become true only after the arrival phase. No attack/automatic roulette occurs. Screenshots and full checks: output/supply-before-enemy-20261229/index.html and verification.json. Fixture only; continuous F2P remains stopped.

Build includes previous construction completion-on-menu and white menu lettering changes. Pending normal-exit installation is recorded in default-install.json; no user game is terminated.
