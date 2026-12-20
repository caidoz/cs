"""Current candidate with masks and stars; preserve the earlier runtime review."""
import export_current_diana_grid as export
from build_diana_flat import ROOT,WORK,OUT
def main():
    export.OUT=OUT
    export.ASSET_DIR=WORK/'runtime'
    export.SHAPE_HEADER=WORK/'InventoryGunShapes.h'
    export.TITLE='디아나 · 적용 총기 35종 (초기 10종 원화 유지)'
    export.main()
if __name__=='__main__':main()
