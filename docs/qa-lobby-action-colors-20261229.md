# Lobby utility colors and boot size - 2026-12-29

User requested different action colors and an expedition boot whose visible width matches the neighboring chest.

Resource-production ready face now uses the shared green palette; adventure stays yellow and expedition blue. Expedition retains its blue face even before unlock, while the same padlock overlay and native progression handler retain locked inspection. Real unavailable income actions still use the shared disabled gray face.

Only expedition boot painting grows by 1.36x around its existing icon seat. This compensates for the narrower visible boot silhouette within its source tile. Source item identity, aspect ratio, action face, native input bounds, costs, account, receipts and clocks remain unchanged. Other icons keep their existing scale.

Runtime scope: CastleVaultCollect.inc and MergeCastleLobbyRebuild.inc. Evidence and before sources: output/lobby-action-colors-20261229. Native layout review at 640x1408 and 640x850; native locked/unlocked expedition inspection at 640x1408 checks gating and unchanged resource balances. Existing build warnings are retained in build.log.
