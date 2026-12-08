from pathlib import Path
root=Path(__file__).resolve().parents[2]
source=(root/'Classes/MergeRouletteModel.h').read_text(encoding='utf8')
lines=source.splitlines()
start=next(i for i,line in enumerate(lines) if 'bool decode(const std::string& text)' in line)
for i in range(start,len(lines)):
 lines[i]=lines[i].replace('return false;',f'{{std::cerr<<"decode rejects model line {i+1}\\n";return false;}}')
out=root/'output/qa-autonomous-5h-20261207'
(out/'PublicProfileModel.h').write_text('#include <iostream>\n'+'\n'.join(lines),encoding='utf8')
