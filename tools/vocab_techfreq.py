#!/usr/bin/env python3
# vocab_techfreq.py：從 kernel 文件與 commit message 算技術字頻率，扣掉 NGSL（一般字）與字典裡沒有的字。
# 用法：python3 -I tools/vocab_techfreq.py <資料夾>（資料夾裡要有 teach.csv、doc/*.rst、commits.txt）
# 產生 english/data/kernel-tech-freq.tsv 的方法見 english/data/README.md
import re, sys, glob, collections
D = sys.argv[1]
ngsl = set()
for l in open(f'{D}/teach.csv'):
    if l.startswith('##'): continue
    for w in l.strip().lower().split(','):
        if w: ngsl.add(w)
dic = set(w.strip().lower() for w in open('/usr/share/dict/american-english') if w.strip().isalpha())
def prose_lines(text):
    for l in text.split('\n'):
        s = l.strip()
        if not s or l.startswith(('\t', '    ')) and re.search(r'[;{}()=]', s): continue
        if re.match(r'^[A-Za-z-]+-by:|^Link:|^Fixes:|^Cc:|^Closes:|^Reported|^Tested|^Suggested|^Reviewed|^Acked|^Co-developed|^Signed|^Merge|^\.\.|^[=\-~^*#]{3,}', s): continue
        if re.search(r'\|\s+\d+ [+-]', s): continue
        yield s
def lemma(w):
    # crude: map inflection to a base form that exists in dictionary
    for suf, rep in (('ies','y'),('ied','y'),('ing',''),('ing','e'),('ed',''),('ed','e'),('es',''),('s','')):
        if w.endswith(suf) and len(w) - len(suf) >= 3:
            b = w[:-len(suf)] + rep
            if b in dic or b in ngsl: return b
    return w
cnt = collections.Counter(); rng = collections.defaultdict(set)
srcs = sorted(glob.glob(f'{D}/doc/*.rst')) + [f'{D}/commits.txt']
for src in srcs:
    for s in prose_lines(open(src, errors='ignore').read()):
        s = re.sub(r'`[^`]*`|\S*[_/@.:()\[\]<>=]\S*', ' ', s)
        for w in re.findall(r"\b[A-Za-z][a-z]+\b", s):
            lw = w.lower()
            if w[0].isupper() and lw not in dic: continue
            if lw in ngsl or lw not in dic: continue
            b = lemma(lw)
            if b in ngsl: continue
            cnt[b] += 1; rng[b].add(src)
rows = [(c, len(rng[w]), w) for w, c in cnt.items() if c >= 5 and len(w) >= 3]
rows.sort(key=lambda r: (-r[0]))
for c, r, w in rows: print(f'{w}\t{c}\t{r}')
