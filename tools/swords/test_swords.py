"""Validate lossless image migration and CMF sidecar integrity."""
import json
import math
import re
import unittest
from PIL import Image
from build_sword_poses import ROOT, array, decode, signature


class SwordTests(unittest.TestCase):
    def test_current_growth_pixels_shapes_and_original_tree(self):
        from verify_sword_grandeur import verify
        verify(True)

    def test_track_matches_cmf_and_covers_every_sword_motion(self):
        text=(ROOT/'Classes/Data/CmfBlob.cpp').read_text(encoding='utf-8-sig')
        mi,cnt=[array(text,n) for n in ('cmfMotionImgBlob','cmfMotionImgCntBlob')]
        rows=json.loads((ROOT/'content/swords/poses.json').read_text())
        track={r['motion']:r for r in rows}
        non_quarter=0
        for m in range(842):
            parts=[mi[i:i+4] for i in range(cnt[m*2]*4,(cnt[m*2]+cnt[m*2+1])*4,4)]
            swords=[p for p in parts if p[0] in (108,109)]
            self.assertEqual(bool(swords),m in track)
            if not swords:continue
            row=track[m]
            self.assertEqual(row['signature'],signature(parts))
            self.assertTrue(all(math.isfinite(row[k]) for k in ('handX','handY','angleDegrees','scale','opacity')))
            self.assertTrue(row['scale']>0 and 0<row['opacity']<=1)
            if row['interpolated'] and row['angleDegrees']%30:non_quarter+=1
        self.assertGreater(non_quarter,50)

    def test_original_key_pose_migration_keeps_attachment(self):
        text=(ROOT/'Classes/Data/CmfBlob.cpp').read_text(encoding='utf-8-sig')
        mi,cnt=[array(text,n) for n in ('cmfMotionImgBlob','cmfMotionImgCntBlob')]
        rows=json.loads((ROOT/'content/swords/poses.json').read_text())
        for r in rows:
            if r['motion']>=245:continue
            m=r['motion'];start,count=cnt[m*2:m*2+2]
            part=next(mi[i:i+4] for i in range(start*4,(start+count)*4,4) if mi[i] in (108,109))
            expected=decode(part)
            for k in ('handX','handY','angleDegrees','scale','opacity','flipX'):
                self.assertAlmostEqual(r[k],expected[k])


if __name__=='__main__':unittest.main()
