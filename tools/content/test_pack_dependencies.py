import unittest,tempfile,os
from pathlib import Path
import build_pack as B
class DependencyTest(unittest.TestCase):
 def test_transitive_enum_and_fragment_change_are_pack_dependencies(self):
  with tempfile.TemporaryDirectory() as tmp:
   root=Path(tmp);data=root/'Classes/Data';defs=root/'Classes/Def';data.mkdir(parents=True);defs.mkdir()
   (data/'DemoData.cpp').write_text('#include "../Def.h"\n')
   (root/'Classes/Def.h').write_text('#include "Def/TextDef.h"\n')
   (defs/'TextDef.h').write_text('#include "MoreText.inc"\n')
   fragment=defs/'MoreText.inc';fragment.write_text('TEXT_EXAMPLE,\n')
   (data/'DataList.h').write_text('generated')
   old=(B.DATA,B.CT.CLASSES,B.ROOT)
   try:
    B.DATA=str(data);B.CT.CLASSES=str(root/'Classes');B.ROOT=str(root)
    deps=B.source_dependencies();self.assertIn(fragment.resolve(),deps);self.assertNotIn((data/'DataList.h').resolve(),deps)
    os.utime(fragment,(2000000000,2000000000));self.assertEqual(B.newest_source()[1],str(fragment.relative_to(root)))
   finally:B.DATA,B.CT.CLASSES,B.ROOT=old
if __name__=='__main__':unittest.main()
