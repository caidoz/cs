"""Verify the real actor declarations support native byte-copy/reset safely."""
from pathlib import Path
import re,subprocess,sys,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'tools/content'));import cc
out=ROOT/'output/ios-cleanup-20261221/actor-storage';out.mkdir(exist_ok=True)
def declarations(header):
 s=header.read_text(encoding='utf-8-sig')
 return '\n'.join(re.search(r'typedef struct _'+tag+r' \{.*?\} '+name+r';',s,re.S)[0] for tag,name in [('hotKey','HOTKEY'),('item','ITEM'),('obj','OBJECT')])
before=declarations(out.parent/'before/Core.h');after=declarations(ROOT/'Classes/Core.h')
source=out/'actor-storage.cpp';source.write_text('#include "Def.h"\n#include <string>\n#include <type_traits>\n#include <cstring>\n#include <cstddef>\n#include <vector>\n#include <cassert>\n#pragma pack(push,1)\nnamespace Before {\n'+before+'\n}\nnamespace After {\n'+after+'''\n}
#pragma pack(pop)
static_assert(!std::is_trivially_copyable<Before::OBJECT>::value,"baseline owns string storage");
static_assert(std::is_trivially_copyable<After::OBJECT>::value,"actor reset/copy may not own string storage");
static_assert(sizeof(Before::OBJECT)==sizeof(After::OBJECT),"raw actor size preserved");
static_assert(offsetof(Before::OBJECT,coolTime)==offsetof(After::OBJECT,coolTime),"fields after retired nickname stay fixed");
int main(){
 std::vector<After::OBJECT> actors(256);
 actors[0].hp=123456789012LL;
 std::memset(actors[0].legacyNicknameStorage,0xa5,sizeof(actors[0].legacyNicknameStorage));
 std::memcpy(&actors[1],&actors[0],sizeof(After::OBJECT));
 std::memset(&actors[0],0,sizeof(After::OBJECT));
 assert(actors[1].hp==123456789012LL);
 for(int n=2;n<256;++n)std::memcpy(&actors[n],&actors[n-1],sizeof(After::OBJECT));
 for(auto& actor:actors)std::memset(&actor,0,sizeof(actor));
 return 0;
}
''',encoding='utf-8')
exe=cc.build([str(source)],[str(ROOT/'Classes')],str(out),'actor-storage');assert exe
subprocess.run([exe],check=True)
(out/'proof.json').write_text(json.dumps(dict(passed=True,actor_count=256,real_source_declarations=True,raw_size_and_post_string_offsets_unchanged=True),indent=2));print('PASS actual actor byte-copy/reset lifecycle, layout and absence of managed string storage')
