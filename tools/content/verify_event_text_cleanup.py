"""Compile both caption arrays and compare every retained UTF-8 byte string."""
from pathlib import Path
import json,struct,subprocess,sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/content'));import cc
out=ROOT/'output/ios-cleanup-20261221';report=json.loads((out/'event-text-cleanup.json').read_text())
work=out/'text-byte-check';work.mkdir(exist_ok=True);(work/'cocos2d.h').write_text('// Text.h requires no engine declarations.\n')
def extract(name,header):
 source=work/(name+'.cpp')
 source.write_text('#include "Def.h"\n#include "'+header.as_posix()+'"\n#include <cstdio>\n#include <cstring>\n#include <cstdint>\nint main(){std::uint32_t count=sizeof(textId)/sizeof(textId[0]);std::fwrite(&count,4,1,stdout);for(const auto* s:textId){std::uint32_t bytes=std::strlen(s);std::fwrite(&bytes,4,1,stdout);std::fwrite(s,1,bytes,stdout);}return 0;}\n',encoding='utf-8')
 # Binary mode is required on Windows: Korean text can contain LF byte values.
 source.write_text(source.read_text().replace('int main(){','\n#ifdef _WIN32\n#include <io.h>\n#include <fcntl.h>\n#endif\nint main(){\n#ifdef _WIN32\n_setmode(_fileno(stdout),_O_BINARY);\n#endif\n'),encoding='utf-8')
 exe=cc.build([str(source)],[str(work),str(ROOT/'Classes')],str(work),name)
 assert exe
 result=subprocess.run([exe],capture_output=True,check=True).stdout
 count=struct.unpack_from('<I',result)[0];offset=4;strings=[]
 for _ in range(count):
  size=struct.unpack_from('<I',result,offset)[0];offset+=4;strings.append(result[offset:offset+size]);offset+=size
 assert offset==len(result)
 return strings
before=extract('before',out/'before/Text.h');after=extract('after',ROOT/'Classes/Text.h')
removed=set(report['indices']);expected=[s for n,s in enumerate(before) if n not in removed]
assert len(before)==report['old_count'] and len(after)==report['new_count']
assert expected==after,'Retained caption byte mismatch'
proof=dict(passed=True,old_count=len(before),new_count=len(after),retained_utf8_strings_verified=len(after),removed_strings=len(removed))
(out/'event-text-byte-check.json').write_text(json.dumps(proof,indent=2));print('PASS',proof)
