#!/usr/bin/env python3
"""從 learning/複習排程.md 第二節的排程表，產生「## 統計：每天到期幾題」一節，寫回同一個檔。

build_html.py 每次執行都會先呼叫 update()，所以排程表一改、重建 HTML，統計就跟著更新。
也可以單獨跑：python3 tools/review_stats.py
"""
import datetime
import re
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCHEDULE = ROOT / "learning" / "複習排程.md"
HEADING = "## 統計：每天到期幾題"
WEEKDAY = "一二三四五六日"
DATE = re.compile(r"^\d{4}-\d{2}-\d{2}$")


def cells(line):
    # 用沒被反斜線跳脫的 | 切欄
    return [c.strip() for c in re.split(r"(?<!\\)\|", line.strip())[1:-1]]


def schedule_rows(text):
    """第二節〈排程表〉到〈畢業〉之間，每一列回傳 (盒子, 下次)。"""
    start = text.index("## 二、排程表")
    end = text.index("### 畢業", start)
    for line in text[start:end].splitlines():
        if not line.startswith("|"):
            continue
        c = cells(line)
        if len(c) >= 6 and c[2].isdigit() and DATE.match(c[-1]):
            yield int(c[2]), c[-1]


def render(rows):
    by_date = defaultdict(Counter)
    for box, due in rows:
        by_date[due][box] += 1
    total = Counter()
    for cnt in by_date.values():
        total.update(cnt)
    n = sum(total.values())

    out = [
        HEADING,
        "",
        "> 這一節由 [`tools/review_stats.py`](../tools/review_stats.py) 從[第二節排程表](#二排程表)自動產生："
        "`python3 tools/build_html.py` 每次都會先重算，**不要手改**。只看「下次」欄："
        "日期在今天以前的就是過期還沒做的題目。一列算一題（2026-11-09 以前整題一列的舊列，例如「組語 14」，也算一題）；"
        "畢業、暫停、還沒進排程的不算。",
        "",
        f"排程中共 **{n}** 題，分布在 **{len(by_date)}** 天。",
        "",
        "| 日期 | 星期 | 題數 | 盒子 1 | 盒子 2 | 盒子 3 | 盒子 4 | 盒子 5 |",
        "|---|---|---|---|---|---|---|---|",
    ]
    for due in sorted(by_date):
        cnt = by_date[due]
        wd = WEEKDAY[datetime.date.fromisoformat(due).weekday()]
        boxes = " | ".join(str(cnt[b]) if cnt[b] else "" for b in range(1, 6))
        out.append(f"| {due} | {wd} | **{sum(cnt.values())}** | {boxes} |")
    boxes = " | ".join(str(total[b]) for b in range(1, 6))
    out.append(f"| **合計** |  | **{n}** | {boxes} |")
    return "\n".join(out) + "\n"


def update():
    text = SCHEDULE.read_text(encoding="utf-8")
    section = render(schedule_rows(text))
    if HEADING in text:
        a = text.index(HEADING)
        b = text.index("\n## ", a + len(HEADING))
        # 保留這一節後面原本的分隔線
        new = text[:a] + section + "\n---\n" + text[b:]
    else:
        a = text.index("\n## 一、規則")
        new = text[:a] + "\n" + section + "\n---\n" + text[a:]
    new = re.sub(r"\n---\n\n---\n", "\n---\n", new)
    if new != text:
        SCHEDULE.write_text(new, encoding="utf-8")


if __name__ == "__main__":
    update()
