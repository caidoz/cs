from pathlib import Path
root=Path(__file__).resolve().parents[2];path=root/'docs/qa-bug-report.md'
start='<!-- QA5H_SECOND_HALF_START -->';end='<!-- QA5H_SECOND_HALF_END -->'
fragment=(root/'output/qa-autonomous-5h-20261207/qa-second-half.md').read_text(encoding='utf8')
text=path.read_text(encoding='utf8');block=start+'\n'+fragment+'\n'+end
if start in text:
 a=text.index(start);b=text.index(end,a)+len(end);text=text[:a]+block+text[b:]
else:text=text.rstrip()+'\n\n'+block+'\n'
path.write_text(text,encoding='utf8');print('Updated QA-100 through QA-104 and scope without replacing unrelated report sections')
