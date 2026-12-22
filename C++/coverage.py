import gzip, json, html, sys
from pathlib import Path
src, target = sys.argv[1:]
data = json.load(gzip.open(src))
page = ['<!doctype html><meta charset=utf-8><title>Покрытие C++</title>',
 '<style>body{max-width:980px;margin:3em auto;font:17px system-ui;color:#172d40}pre{line-height:1.55}span{display:block}.yes{background:#e2f5ee}.no{background:#ffe5dc}b{color:#17665b}</style>',
 '<h1>Покрытие строк C++ · '+html.escape(target.split('.')[0])+'</h1>']
total=hit=0
for item in data['files']:
    file=Path(item['file'])
    if file.name not in ['codec.hpp','adt.hpp','hash.hpp']:continue
    counts={}
    for line in item['lines']:
        n=line['line_number']
        counts[n]=counts.get(n,0)+line['count']
    h=sum(x>0 for x in counts.values())
    total+=len(counts)
    hit+=h
    page.append(f'<h2>{file.name} · {h}/{len(counts)} · {100*h/len(counts):.2f}%</h2><pre>')
    for i,line in enumerate(file.read_text().splitlines(),1):
        cls='yes' if counts.get(i,0)>0 else 'no' if i in counts else ''
        page.append(f'<span class="{cls}">{i:4} {counts.get(i,""):7}  {html.escape(line)}</span>')
    page.append('</pre>')
summary=f'{hit}/{total} · {100*hit/total:.2f}%'
print(target,summary)
page.insert(3,f'<b>{summary}</b> · Номер строки, число выполнений, исходный код. Красным отмечены пропуски.')
Path(target).write_text(''.join(page))
assert hit/total>=.85
