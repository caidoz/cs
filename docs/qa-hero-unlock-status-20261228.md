# Hero unlock status on fragment bars

On the equipment room stage, unowned heroes now display ?? ? instead of a misleading Lv.1 header. Their fragment bar includes the existing native lock icon on its left. The locked composite is widened from 92 to 112 logical pixels so the numerical progress still keeps its original 92px bar. Owned heroes retain their level header and original upgrade-fragment bar. The alternative hero strip reuses the same locked status presentation.

This is presentation only in EquipmentMenuV2.inc. Requirements, the 100-fragment unlock reserve, growth costs, quantities, ownership, selection handlers, card data and save behavior are unchanged. There are no new raster assets. At the actual unlock threshold the existing ownership check automatically removes the locked treatment.

An opt-in isolated native fixture sets the display examples to Lv.7 owned Robin, 30/100 Diana and 0/100 Maxx. It never touches the running F2P account. Actual Core navigation opens/closes shop, equipment, crew and castle menus, checks unchanged assets during inspection, and verifies the ordinary single admission quote afterward. Native captures and results at 640x1408 and 640x1069 are under output/hero-unlock-status-20261228.
