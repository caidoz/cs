# Equipment icons in actual F2P simulator / 2026-12-28

User screenshot came from the running cs.f2p-shop-navigation-v46-20261228.exe. Shared DrawEquipmentCollectibleCard and equipped slots in current source already use native GetItemIcon; the old long-lived F2P binary still used deck artwork. No further art/source rewrite was needed.

Built verified v47 from current shipping sources with the existing isolated F2P build workflow. This includes equipment/reward native icons, star badges, fixed rims,25% reward size, tap-per-card flow, button face/ink policy, guest text-only4px offset and calm lobby patrol.

Created uniquely owned maintenance STOP only after confirming no existing user STOP. Allowed existing v46 native phase to save and supervisor to exit. Preserved account/state/supervisor backup and hash. Verified live account stayed byte-identical throughout maintenance. An account COPY loadout preflight was correctly refused because a saved paid sortie remained; that refusal is preserved. Ran one natural saved combat phase on the COPY instead, without funds/reset/ads/forced outcome or shortened receipt. It completed with normal rewards and no errors. All live account data remained unchanged.

Native equipment fixture on the exact v47 executable passed six captures and real equip/detail/scroll checks at640?1408; screenshot confirms both equipped slot and inventory cards use native atlas icons. Archived and removed only the owned maintenance token, then resumed original account/output with --realtime --verified-only at640?1408. Supervisor attempt99 and live v47 process confirmed. All prior failures/receipts/account/STOP evidence retained. Build manifest, boundary backup, preflight logs, gallery and resume evidence are under output/equipment-icons-live-20261228.
