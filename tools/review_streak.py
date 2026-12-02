#!/usr/bin/env python3
"""找出「連續 3 次以上留在盒子 1」、而且之後還沒升到盒子 3 的複習題。

規則（2026-12-02 使用者指定）：一個小題在 review/ 的成績表裡連續 3 次以上批改後落在盒子 1，
就把它的觀念列在〈今日待辦〉最上面，直到這一題升到盒子 3（含）以上為止。

讀 review/YYYY-MM-DD-*.md 的成績表（有「題目」「盒子」「結果」三欄的表格），盒子欄取最後一個數字
（「2 → 1」取 1）。2026-12-02 起單字也適用：一併讀 review/vocab/YYYY-MM-DD-單字.md 的成績表
（第一欄是「單字」），印出時題目寫成「單字 <字>」。
印出：題目、最長連續次數、目前盒子、最近一次出現的複習檔。

用法：python3 tools/review_streak.py [門檻，預設 3]
"""
import collections
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def history():
    hist = collections.defaultdict(list)
    paths = [(p, '') for p in glob.glob(os.path.join(ROOT, 'review', '2026-*.md'))]
    paths += [(p, '單字 ') for p in glob.glob(os.path.join(ROOT, 'review', 'vocab', '2026-*.md'))]
    paths.sort(key=lambda t: os.path.basename(t[0]))
    for path, prefix in paths:
        name = os.path.relpath(path, os.path.join(ROOT, 'review'))
        hdr = None
        with open(path, encoding='utf-8') as f:
            for line in f:
                if not line.startswith('|'):
                    hdr = None
                    continue
                cells = [c.strip() for c in line.strip().strip('|').split('|')]
                if ('題目' in cells or '單字' in cells) and '盒子' in cells and '結果' in cells:
                    hdr = cells
                    continue
                if hdr is None or len(cells) != len(hdr):
                    continue
                if set(cells[0]) <= set('-: '):
                    continue
                m = re.search(r'(\d)\D*$', cells[hdr.index('盒子')])
                if m:
                    hist[prefix + cells[0]].append((name, int(m.group(1))))
    return hist


def main():
    need = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    found = False
    for q, h in history().items():
        run = 0
        flagged = False
        for _, box in h:
            run = run + 1 if box == 1 else 0
            if run >= need:
                flagged = True
            if box >= 3:
                flagged = False
        if flagged:
            found = True
            longest = cur = 0
            for _, box in h:
                cur = cur + 1 if box == 1 else 0
                longest = max(longest, cur)
            print(f'{q}\t連續 {longest} 次在盒子 1\t目前盒子 {h[-1][1]}\t最新：review/{h[-1][0]}')
    if not found:
        print(f'沒有連續 {need} 次以上在盒子 1、還沒升到盒子 3 的題目')


if __name__ == '__main__':
    main()
