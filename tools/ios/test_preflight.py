import json,struct,tempfile,unittest
from pathlib import Path
from project_audit import ROOT,inspect,parse
from library_audit import object_info
from stage_bundle import stage
from webview_audit import inspect as inspect_webview
class Checks(unittest.TestCase):
 def test_actual_project_graph(self):self.assertEqual(inspect()['errors'],[])
 def test_actual_webview_and_framework(self):self.assertEqual(inspect_webview()['errors'],[])
 def test_openstep_script_and_comments(self):
  result=parse('// project\n{ name = "a b"; refs = (A, B,); script = "echo \\"hello\\";\\n"; }')
  self.assertEqual(result['refs'],['A','B']);self.assertIn('"hello";',result['script'])
 def test_arm64_device_is_not_arm64_simulator(self):
  def object(platform):return struct.pack('<8I',0xfeedfacf,0x100000c,0,1,1,24,0,0)+struct.pack('<6I',0x32,24,platform,0,0,0)
  self.assertEqual(object_info(object(2)),{'arch':'arm64','platform':'iOS'})
  self.assertEqual(object_info(object(7)),{'arch':'arm64','platform':'iOS-simulator'})
 def test_reject_non_bundle_destination(self):
  with self.assertRaises(ValueError):stage(ROOT/'Resources',False)
 def test_real_bundle_preserves_xcode_files_and_exact_manifest(self):
  directory=ROOT/'output/ios-audit/package-test';directory.mkdir(parents=True,exist_ok=True)
  with tempfile.TemporaryDirectory(dir=directory) as temp:
   bundle=Path(temp)/'cs.app';(bundle/'res').mkdir(parents=True)
   (bundle/'Info.plist').write_text('Xcode-owned');(bundle/'Assets.car').write_bytes(b'Xcode-owned')
   (bundle/'res/obsolete.png').write_bytes(b'obsolete');stage(bundle,False)
   self.assertEqual((bundle/'Info.plist').read_text(),'Xcode-owned');self.assertEqual((bundle/'Assets.car').read_bytes(),b'Xcode-owned')
   self.assertFalse((bundle/'res/obsolete.png').exists())
   rows={row.split('\t')[0]:row.split('\t')[1:] for row in (bundle/'manifest.tsv').read_text().splitlines() if not row.startswith(('#','version\t'))}
   import sys;sys.path.insert(0,str(ROOT/'tools/content'));from make_manifest import fnv1a64
   pack=(bundle/'data/content.pack').read_bytes()
   self.assertEqual(rows['data/content.pack'],[str(len(pack)),f'{fnv1a64(pack):016x}'])
   catalog=json.loads((ROOT/'content/runtime-assets.json').read_text())['assets']
   self.assertEqual(set(rows),{a['target'] for a in catalog if a['target'].split('/')[0] in ('res','data','sounds')})
if __name__=='__main__':unittest.main()
