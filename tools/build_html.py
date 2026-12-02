#!/usr/bin/env python3
"""把筆記的 .md 轉成 html/ 底下的 .html（.md 是原稿，html/ 是產物）。

用法：python3 tools/build_html.py
不轉的：tools/、html/，以及 CLAUDE.md 以外的根目錄 .md（CLAUDE.md 2026-10-29 起轉成 html/CLAUDE.html）。
small-project/ 與 review/ 的作答框會變成輸入框，透過 tools/serve.py 寫回 .md。
"""
import html
import json
import os
import re
import shutil
import sys
import unicodedata
from pathlib import Path
from urllib.parse import quote, unquote

from markdown_it import MarkdownIt
from markdown_it.token import Token
from pygments import highlight
from pygments.formatters import HtmlFormatter
from pygments.lexers import get_lexer_by_name
from pygments.util import ClassNotFound

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "html"
SKIP_DIRS = {"tools", "html", ".git"}
PRACTICE_DIRS = ("small-project", "review")  # 作答區，不是筆記領域
# 作答區以外、也要能在 HTML 上作答的單一檔案（2026-11-09 使用者指定：課程重新規劃紀錄的問題直接在 HTML 上回答）
ANSWER_FILES = {"learning/課程重新規劃紀錄-第一站收尾時的全面審視.md"}
# 程式碼區塊左邊畫行號的頁面（2026-11-30 使用者指定：先試第 11 課——筆記與它的課程資料夾）；
# 只加在標了語言的區塊（```c、```text…），作答框與 Mermaid 不加；行號是另一個元素，「複製」不會帶到
LINENO_FILES = {"c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md"}
LINENO_DIRS = ("small-project/s1-11-malloc-list/",)


def lineno_page(rel):
    r = rel.as_posix()
    return r in LINENO_FILES or r.startswith(LINENO_DIRS)


def answerable(rel):
    """這個檔案的作答框要不要變成輸入框：作答區資料夾、ANSWER_FILES 裡的檔案，
    或 LWN 導讀（2026-11-30 使用者指定：〈生字〉框直接放在導讀頁，邊讀邊寫）。"""
    return (rel.parts[0] in PRACTICE_DIRS or rel.as_posix() in ANSWER_FILES
            or (rel.parts[0] == "lwn" and rel.name.startswith("LWN導讀-")))
SKIP_FILES = set()
ROOT_FILES = {"CLAUDE.md"}  # 根目錄裡也要轉的檔（規則文件）
LANG_ALIAS = {"asm": "gas", "sh": "bash", "zsh": "bash", "jsonc": "json", "console": "console"}


def note_files():
    files = []
    for p in sorted(ROOT.rglob("*.md")):
        rel = p.relative_to(ROOT)
        if rel.parts[0] in SKIP_DIRS or rel.as_posix() in SKIP_FILES or (len(rel.parts) == 1 and rel.name not in ROOT_FILES):
            continue
        files.append(rel)
    return files


# ---------- GitHub 風格的 heading id ----------

def slugify(text):
    text = text.strip().lower()
    out = []
    for ch in text:
        cat = unicodedata.category(ch)
        if ch in "-_" or cat[0] in "LNM":
            out.append(ch)
        elif ch == " ":
            out.append("-")
    return "".join(out)


def inline_text(token):
    return "".join(c.content for c in (token.children or []) if c.type in ("text", "code_inline"))


# ---------- markdown → html ----------

def highlight_code(code, lang, attrs):
    lang = (lang or "").strip().split()[0] if lang else ""
    name = LANG_ALIAS.get(lang, lang)
    if name:
        try:
            lexer = get_lexer_by_name(name)
            return highlight(code, lexer, HtmlFormatter(nowrap=True))
        except ClassNotFound:
            pass
    return ""  # 空字串 → markdown-it 自己 escape


def make_md():
    md = MarkdownIt("commonmark", {"html": False, "highlight": highlight_code, "typographer": False})
    md.enable(["table", "strikethrough"])
    fence = md.renderer.rules["fence"]

    def fence_mermaid(self, tokens, idx, options, env):
        # ```mermaid 區塊交給 mermaid.js 在瀏覽器畫成圖（mermaid.js 放在 tools/vendor/，只在有圖的頁面載入）
        t = tokens[idx]
        if t.info.strip().split()[:1] == ["mermaid"]:
            return f'<pre class="mermaid">{html.escape(t.content)}</pre>\n'
        return fence(tokens, idx, options, env)

    md.add_render_rule("fence", fence_mermaid)
    return md


def rewrite_href(href, src_rel, converted, out_dir=None):
    """把 .md 原稿裡的相對連結改成 html/ 底下可用的路徑；out_dir 是產生的 HTML 所在資料夾。"""
    if not href or href.startswith(("#", "http://", "https://", "mailto:")) or "://" in href:
        return href
    path, _, frag = href.partition("#")
    target = (ROOT / src_rel.parent / unquote(path)).resolve()
    try:
        target_rel = target.relative_to(ROOT)
    except ValueError:
        return href
    self_page = out_dir is None
    out_dir = out_dir or OUT / src_rel.parent
    if target.is_dir() and (target_rel / "README.md").as_posix() in converted:
        target_rel = target_rel / "README.md"  # 連到資料夾：改連它的 README 頁，不要落到伺服器的目錄清單
        target = ROOT / target_rel
    if self_page and target == (OUT / src_rel.with_suffix(".html")).resolve() and frag:
        return "#" + frag  # 原稿連到自己的 HTML 版：同頁錨點
    if target_rel.as_posix() in converted:
        new = os.path.relpath(OUT / target_rel.with_suffix(".html"), out_dir)
    else:
        # 沒轉的檔（原始碼等）：直接指回 repo 裡的原檔
        new = os.path.relpath(target, out_dir)
        if path.endswith("/") and not new.endswith("/"):
            new += "/"
    new = quote(new.replace(os.sep, "/"))
    return new + ("#" + frag if frag else "")


CJK = re.compile(r"[\u2e80-\u9fff\uf900-\ufaff\uff00-\uffef\u3000-\u303f]")
META = re.compile(r"^[^\s：]{1,12}：")


def fix_softbreaks(token, in_quote):
    """中文斷行接起來不要多一個空白；引言區塊裡「欄位：」開頭的行（metadata）各自換行。"""
    ch = token.children or []
    for j, c in enumerate(ch):
        if c.type != "softbreak":
            continue
        prev = ch[j - 1].content if j > 0 else ""
        nxt = ch[j + 1].content if j + 1 < len(ch) else ""
        if in_quote and META.match(nxt):
            c.type = "hardbreak"
        elif prev and nxt and CJK.match(prev[-1]) and CJK.match(nxt[0]):
            c.type, c.content = "text", ""


STRONG = re.compile(r"\*\*(?=[^\s*])([^\n]*?[^\s*])\*\*")
CODE_SPAN = re.compile(r"<pre[\s>].*?</pre>|<code>.*?</code>", re.S)


def fix_cjk_strong(body):
    """CommonMark 的 flanking 規則讓 `**結論：**中文` 這種寫法變成字面上的 **，這裡補成粗體。"""
    saved = []

    def stash(m):
        saved.append(m.group(0))
        return f"\x00{len(saved) - 1}\x00"

    body = STRONG.sub(r"<strong>\1</strong>", CODE_SPAN.sub(stash, body))
    return re.sub(r"\x00(\d+)\x00", lambda m: saved[int(m.group(1))], body)


def fix_nested_strong(token, md):
    """整段 `**一句話結論：…**重點**…**` 裡又包粗體時，CommonMark 會配錯對；改成外層整段粗體、內層保留。"""
    c = token.content
    if not (c.startswith("**") and c.endswith("**") and c.count("**") > 2 and c.count("**") % 2 == 0):
        return
    if not any(ch.type == "text" and "**" in ch.content for ch in token.children or []):
        return  # 原本就配對正確
    inner = md.parseInline(c[2:-2], {})[0].children
    token.children = [Token("strong_open", "strong", 1, markup="**")] + inner + [
        Token("strong_close", "strong", -1, markup="**")]


# 2026-10-08 以前的作答框是舊格式（批改不一定緊接在下面），一律當歷程、不給編輯
EDITABLE_SINCE = "2026-10-08"
DATE = re.compile(r"\d{4}-\d{2}-\d{2}")
ANSWER_PREV = re.compile(r"^(\*\*.*(次|答).*\*\*|> 盒子|> 過去的作答|> 題目：|#{3,4} )")


# 批改完的作答框下面放一個「自我練習」框（2026-10-19 使用者指定）：不批改、只存檔，預設收起。
# .md 裡的格式是一行 PRACTICE_LABEL 接一個沒標語言的程式碼區塊；還沒寫過的，HTML 上先放空框，第一次儲存時才插進 .md
PRACTICE_LABEL = "**自我練習**（不批改）"
RETRY_LABEL = re.compile(r"^\*\*第 ?\d+ ?次")


def practice_box(src_rel, line, content, insert=False, anchor=None):
    # 新插入的框附上批改區塊最後一行（data-anchor）：serve.py 插入前比對，頁面沒重新整理、行號已經錯位時拒絕存檔
    attr = ' data-insert="1"' if insert else ""
    if insert and anchor is not None:
        # * 要編碼成 &#42;：不然 fix_cjk_strong 會把屬性值裡的 **…** 改成 <strong>，跟 .md 對不上
        attr += f' data-anchor="{html.escape(anchor, quote=True).replace("*", "&#42;")}"'
    return (f'<details class="answer self-practice"><summary>自我練習（不批改）</summary>\n'
            f'<div class="answer-box" data-file="{html.escape(src_rel.as_posix())}" data-line="{line}"{attr}>'
            f'<textarea spellcheck="false" placeholder="不看答案，寫寫看還記得多少（不批改，只存檔）">'
            f'{html.escape(content)}</textarea>'
            '<div class="answer-bar"><button class="save" onclick="saveAnswer(this)">儲存</button>'
            '<span class="status"></span></div></div>\n</details>\n')


# 作答框也包成可收合的區塊（2026-10-21 使用者指定）：還沒批改的預設打開，已批改、舊格式的預設收起
def answer_fold(box, summary, open_=False):
    return (f'<details class="answer-fold"{" open" if open_ else ""}><summary>{summary}</summary>\n'
            f'{box}</details>\n')


def practice_slot(tokens, lines, quote_line):
    """quote_line 是批改引言區塊的第一行。回傳 (插入位置的 token 索引, 插入的行號, 狀態)；
    狀態是 "ok"，或後面已經有自我練習框的 "exists"、接著是重答框（舊格式）的 "retry"。"""
    i = next((x for x, t in enumerate(tokens) if t.type == "blockquote_open" and t.map and t.map[0] == quote_line), None)
    if i is None:
        return None
    level, line = tokens[i].level, tokens[i].map[1]
    x = i + 1
    while x < len(tokens):
        t = tokens[x]
        if t.level < level:  # 離開了外層（例如清單項目）
            break
        if t.level == level and t.nesting >= 0 and t.map:
            if t.type != "blockquote_open":  # 批改後面緊接的參考答案引言也算批改的一部分
                nxt = lines[t.map[0]].strip()
                if nxt.startswith(PRACTICE_LABEL):
                    return x, line, "exists"
                if RETRY_LABEL.match(nxt) or t.type == "fence":
                    return x, line, "retry"
                break
            line = t.map[1]
        x += 1
    return x, line, "ok"


def mark_answer_boxes(tokens, src_rel, lines):
    """作答區（small-project、review）裡沒標語言的程式碼區塊，前一行是作答框標籤（或正下方是批改）的，換成輸入框；已批改的唯讀。"""
    if not answerable(src_rel):
        return 0
    n = 0
    inserts = []
    for idx, t in enumerate(tokens):
        if t.type != "fence" or t.info.strip() or not t.map:
            continue
        start, end = t.map
        k = start - 1
        while k >= 0 and not lines[k].strip():
            k -= 1
        if k >= 0 and lines[k].strip().startswith(PRACTICE_LABEL):
            # 已經寫過的自我練習框：永遠可以改；標籤段落收進 <summary>，不另外顯示
            for p in tokens[max(0, idx - 3):idx]:
                if p.map and p.map[0] == k:
                    p.type, p.tag, p.nesting, p.children, p.content = "html_block", "", 0, None, ""
            t.type = "html_block"
            t.content = practice_box(src_rel, start, t.content)
            continue
        j = end
        while j < len(lines) and not lines[j].strip():
            j += 1
        graded = j < len(lines) and lines[j].strip().startswith("> **批改")
        if graded:
            slot = practice_slot(tokens, lines, j)
            if slot:
                inserts.append(slot)
        # 2026-12-02 起的複習檔不再寫「**第 1 次（日期）**」標籤（使用者指定）：緊接在題目程式碼（標了語言的區塊）後面的
        # 沒標語言區塊，也是作答框。只看 review/ 裡檔名日期在 2026-12-02 以後的檔，舊檔裡沒標語言的輸出區塊不受影響
        after_code = False
        if src_rel.parts[0] == "review" and (DATE.match(src_rel.name) or [""])[0] >= "2026-12-02":
            prev = tokens[idx - 1] if idx > 0 else None
            after_code = bool(prev is not None and prev.type == "fence" and prev.info.strip()
                              and prev.map and prev.map[1] - 1 == k)
        # 沒有作答標籤、但正下方就是批改的（早期複習檔把作答框直接接在題目程式碼後面），也是作答框
        if k < 0 or not (ANSWER_PREV.match(lines[k].strip()) or graded or after_code):
            continue
        # 日期在作答標籤上；標籤和作答框中間夾了 `> 題目：` 時往上多看一行；都沒有就用複習檔檔名的日期
        label = lines[k]
        if label.startswith("> 題目：") and k > 0:
            label = lines[k - 2] if not lines[k - 1].strip() and k > 1 else lines[k - 1]
        # 只有「**第 N 次（日期）**」的日期是作答日期；`> 盒子…過去的作答` 那行的日期是連結到舊複習檔的，不能拿來判斷
        d = (DATE.search(label) if label.lstrip().startswith("**") else None) or DATE.match(src_rel.name)
        old = bool(d and d.group(0) < EDITABLE_SINCE)
        t.type = "html_block"
        # 已批改或舊格式的作答框：外觀一樣是輸入框，但唯讀、沒有儲存鈕
        if graded or old:
            note = "已批改，不能再修改" if graded else "2026-10-08 以前的舊格式作答，唯讀"
            t.content = answer_fold(
                f'<div class="answer-box locked"><textarea readonly spellcheck="false">'
                f'{html.escape(t.content)}</textarea>'
                f'<div class="answer-bar"><span class="status">🔒 {note}</span></div></div>\n',
                "作答（🔒 已批改）" if graded else "作答（舊格式，唯讀）")
            continue
        t.content = answer_fold(
            f'<div class="answer-box" data-file="{html.escape(src_rel.as_posix())}" data-line="{start}">'
            f'<textarea spellcheck="false" placeholder="在這裡作答">{html.escape(t.content)}</textarea>'
            '<div class="answer-bar"><button class="save" onclick="saveAnswer(this)">儲存</button>'
            '<span class="status"></span></div></div>\n', "作答", open_=True)
        n += 1
    # 一題（到下一個 ###／#### 標題為止）只要有批改，就至少要有一個練習框：
    # 舊格式的作答串最後常是沒作答的重答／複習框，那題就放在最後一次批改後面
    heads = [t.map[0] for t in tokens if t.type == "heading_open" and t.tag in ("h3", "h4") and t.map]
    by_q = {}
    for slot in inserts:
        by_q.setdefault(sum(1 for h in heads if h < slot[1]), []).append(slot)
    chosen = []
    for slots in by_q.values():
        ok = [(x, line) for x, line, st in slots if st == "ok"]
        if not ok and not any(st == "exists" for *_, st in slots):
            ok = [max(slots)[:2]]
        chosen += ok
    for x, line in sorted(chosen, reverse=True):
        tok = Token("html_block", "", 0, content=practice_box(src_rel, line, "", insert=True, anchor=lines[line - 1]))
        tokens.insert(x, tok)
    return n


# ---------- 英文閱讀檢測的計時（2026-11-25 使用者指定） ----------
# .md 裡一段檢測由兩個區塊組成：```timer（計時紀錄，serve.py 按按鈕時把時間寫進去）＋ ```passage（文章，Markdown）。
# 頁面上：按「開始讀」前文章與題目都收起；開始讀之後只顯示文章；按「讀完了」文章收起、題目出現；按「交卷」後兩者都顯示、作答框變唯讀。
# 時間由 serve.py 用伺服器時鐘記，已經記過的欄位不能再改（不能重新計時）。
TIMER_FIELDS = ("start", "read_done", "submit")


def parse_timer(content):
    vals = {}
    for l in content.splitlines():
        k, sep, v = l.partition(":")
        if sep:
            vals[k.strip()] = v.strip()
    return vals


def mark_reading_checks(tokens, src_rel, md):
    if not answerable(src_rel):
        return
    for t in tokens:
        if t.type != "fence" or not t.map:
            continue
        info = t.info.strip().split()[:1]
        if info == ["timer"]:
            v = parse_timer(t.content)
            attrs = " ".join(f'data-{k.replace("_", "-")}="{html.escape(v.get(k, ""), quote=True)}"'
                             for k in ("part", "words", "read_limit", "answer_limit") + TIMER_FIELDS)
            t.type, t.tag, t.nesting = "html_block", "", 0
            t.content = (f'<div class="rc-timer" data-file="{html.escape(src_rel.as_posix())}" data-line="{t.map[0]}" {attrs}>'
                         '<div class="rc-info"></div><div class="answer-bar"><button class="save rc-btn"></button>'
                         '<span class="status"></span></div></div>\n')
        elif info == ["passage"]:
            t.type, t.tag, t.nesting = "html_block", "", 0
            t.content = f'<div class="rc-passage">\n{md.render(t.content)}</div>\n'


def transform(tokens, src_rel, converted, md, out_dir=None):
    """改連結、加 heading id、把「參考答案」「批改」引言區塊換成 <details>。回傳 (title, toc)。"""
    title, toc, seen = None, [], {}
    stack = []  # 每個 blockquote_open 結束時要補幾個 </details>（0 ＝ 一般引言）
    for i, t in enumerate(tokens):
        if t.type == "heading_open":
            text = inline_text(tokens[i + 1])
            base = slugify(text)
            n = seen.get(base, 0)
            seen[base] = n + 1
            hid = base if n == 0 else f"{base}-{n}"
            t.attrSet("id", hid)
            level = int(t.tag[1])
            if level == 1 and title is None:
                title = text
            elif level in (2, 3, 4):
                toc.append((level, text, hid))
        elif t.type == "inline":
            fix_nested_strong(t, md)
            fix_softbreaks(t, in_quote=bool(stack))
            ch = t.children or []
            for j, c in enumerate(ch):
                if c.type == "link_open":
                    c.attrSet("href", rewrite_href(c.attrGet("href"), src_rel, converted, out_dir))
                    # 連到有 HTML 版的筆記時，連結文字的檔名不要再顯示 .md
                    nxt = ch[j + 1] if j + 1 < len(ch) else None
                    if (c.attrGet("href").partition("#")[0].endswith(".html") and nxt
                            and nxt.type in ("text", "code_inline") and nxt.content.endswith(".md")):
                        nxt.content = nxt.content[:-3]
                elif c.type == "image":
                    c.attrSet("src", rewrite_href(c.attrGet("src"), src_rel, converted, out_dir))
        elif t.type == "blockquote_open":
            label = lead_label(tokens, i + 1)
            stack.append(0)
            if label == "參考答案" or (label or "").startswith("批改"):
                strip_lead_label(tokens[i + 2])
                summary = label
                stack[-1] = 1
                t.type, t.tag, t.nesting = "html_block", "", 0
                t.content = f'<details class="answer"><summary>{html.escape(summary)}</summary>\n'
        elif t.type == "paragraph_open" and stack and stack[-1] == 1 and lead_label(tokens, i) == "參考答案":
            # 批改區塊裡的「參考答案」段落：從這段到區塊結尾再摺一層，先看批改、想過再打開答案
            strip_lead_label(tokens[i + 1])
            stack[-1] = 2
            t.type, t.tag, t.nesting = "html_block", "", 0
            t.content = '<details class="answer"><summary>參考答案</summary>\n<p>'
        elif t.type == "blockquote_close":
            n = stack.pop()
            if n:
                t.type, t.tag, t.nesting = "html_block", "", 0
                t.content = "</details>\n" * n
    return title, toc


def lead_label(tokens, i):
    """tokens[i] 是 paragraph_open 而且段落以粗體開頭時，回傳粗體的文字（例如「參考答案」「批改（第 2 次）」）。"""
    if i + 1 >= len(tokens) or tokens[i].type != "paragraph_open":
        return None
    ch = tokens[i + 1].children or []
    k = 1 if ch and ch[0].type == "text" and ch[0].content == "" else 0
    if len(ch) >= k + 3 and ch[k].type == "strong_open" and ch[k + 2].type == "strong_close":
        return ch[k + 1].content.strip()
    return None


def strip_lead_label(inline):
    """拿掉段落開頭的粗體標籤（已經放進 <summary>），連同後面的「：」。"""
    ch = inline.children
    k = 1 if ch[0].type == "text" and ch[0].content == "" else 0
    del ch[0:k + 3]
    if ch and ch[0].type == "text":
        ch[0].content = ch[0].content.lstrip("：: ")
    while ch and ch[0].type in ("softbreak", "hardbreak") or (ch and ch[0].type == "text" and not ch[0].content):
        del ch[0]


# ---------- 版面 ----------

CSS = """
:root{--bg:#fdfdfc;--fg:#1f2328;--muted:#656d76;--line:#d8dee4;--code-bg:#f3f4f6;--link:#0969da;
--side:#f6f8fa;--accent:#bf8700;--ans:#fff8e1;--q:#eef6ff}
@media (prefers-color-scheme:dark){:root:not([data-theme="light"]){--bg:#0e1116;--fg:#e6edf3;--muted:#9198a1;
--line:#30363d;--code-bg:#161b22;--link:#4493f8;--side:#11151b;--accent:#d29922;--ans:#2a2414;--q:#132033}}
:root[data-theme="dark"]{--bg:#0e1116;--fg:#e6edf3;--muted:#9198a1;--line:#30363d;--code-bg:#161b22;
--link:#4493f8;--side:#11151b;--accent:#d29922;--ans:#2a2414;--q:#132033}
*{box-sizing:border-box}
html{scroll-padding-top:16px}
body{margin:0;background:var(--bg);color:var(--fg);font:16px/1.75 -apple-system,"Segoe UI","Noto Sans TC",
"PingFang TC","Microsoft JhengHei",sans-serif}
a{color:var(--link);text-decoration:none}a:hover{text-decoration:underline}
.layout{display:flex;align-items:flex-start}
nav.side{position:sticky;top:0;width:290px;flex-shrink:0;height:100vh;overflow-y:auto;background:var(--side);
border-right:1px solid var(--line);padding:16px 14px;font-size:14px;line-height:1.5}
nav.side .crumbs{margin-bottom:10px}
nav.side .tools{display:flex;gap:6px;flex-wrap:wrap;margin-bottom:14px}
nav.side ul{list-style:none;padding-left:0;margin:0}
nav.side li{margin:3px 0}nav.side li.l3{padding-left:14px;font-size:13px}nav.side li.l4{padding-left:28px;font-size:13px}
nav.side li a{color:var(--fg);display:block;padding:2px 6px;border-radius:4px}
nav.side li a:hover{background:var(--line);text-decoration:none}
nav.side li a.active{background:var(--line);font-weight:600}
button{font:inherit;font-size:13px;background:var(--bg);color:var(--fg);border:1px solid var(--line);
border-radius:6px;padding:3px 9px;cursor:pointer}button:hover{border-color:var(--muted)}
main{flex:1;min-width:0;max-width:960px;padding:24px 40px 80px;margin:0 auto}
h1{font-size:1.9em;line-height:1.3;border-bottom:1px solid var(--line);padding-bottom:.3em}
h2{font-size:1.45em;border-bottom:1px solid var(--line);padding-bottom:.25em;margin-top:2em}
h3{font-size:1.2em;margin-top:1.6em}h4{font-size:1.05em}
h1,h2,h3,h4{position:relative}
.anchor{opacity:0;margin-left:6px;font-size:.8em;color:var(--muted)}h1:hover .anchor,h2:hover .anchor,
h3:hover .anchor,h4:hover .anchor{opacity:1}
code{font-family:"JetBrains Mono","Fira Code",ui-monospace,Menlo,Consolas,monospace;font-size:.88em;
background:var(--code-bg);padding:.15em .35em;border-radius:4px}
pre{background:var(--code-bg);border:1px solid var(--line);border-radius:6px;padding:12px 14px;overflow-x:auto;
line-height:1.5}pre code{background:none;padding:0;font-size:.85em}
blockquote{margin:1em 0;padding:.3em 1em;border-left:4px solid var(--line);color:var(--muted)}
blockquote p{margin:.4em 0}
table{border-collapse:collapse;display:block;overflow-x:auto;margin:1em 0;max-width:100%}
th,td{border:1px solid var(--line);padding:6px 10px;vertical-align:top}th{background:var(--code-bg)}
hr{border:0;border-top:1px solid var(--line);margin:2em 0}
img{max-width:100%}
details.answer{margin:.6em 0;border:1px solid var(--accent);border-radius:6px;background:var(--ans);padding:0 12px}
details.answer>summary{cursor:pointer;color:var(--accent);font-weight:600;padding:6px 0;user-select:none}
details.answer[open]>summary{border-bottom:1px dashed var(--accent);margin-bottom:6px}
.menu-btn{display:none}
details.answer details.answer{margin:.8em 0 .4em}
pre.mermaid{background:none;border:none;padding:0;text-align:center;font-family:inherit}
pre.mermaid:not([data-processed]){color:transparent}
.code-wrap{position:relative}.code-wrap pre{margin:1em 0}
pre.has-ln{display:flex}pre.has-ln>code{flex:1;min-width:0}
.ln-gutter{flex:none;white-space:pre;text-align:right;color:var(--muted);user-select:none;-webkit-user-select:none;
padding-right:10px;margin-right:12px;border-right:1px solid var(--line);font-family:"JetBrains Mono","Fira Code",
ui-monospace,Menlo,Consolas,monospace;font-size:.85em}
.copy-btn{position:absolute;top:6px;right:6px;font-size:12px;padding:1px 8px;opacity:.55}
.code-wrap:hover .copy-btn,.copy-btn:focus{opacity:1}.copy-btn.done{color:var(--accent);border-color:var(--accent)}
.answer-box{margin:.6em 0 1em;border:1px solid var(--link);border-radius:6px;background:var(--q);padding:8px}
.answer-box.dirty{border-color:var(--accent)}
.rc-timer{margin:.8em 0;border:2px solid var(--accent);border-radius:6px;padding:8px 12px;background:var(--ans)}
.rc-timer .rc-info{font-size:14px;line-height:1.6}
.rc-passage{border-left:4px solid var(--accent);padding:2px 14px;margin:1em 0}
.rc-hidden{display:none!important}
details.self-practice{border-color:var(--link);background:var(--q)}details.self-practice>summary{color:var(--link)}
details.self-practice[open]>summary{border-bottom-color:var(--link)}details.self-practice .answer-box{margin:.2em 0 .8em}details.self-practice textarea{min-height:10em}
.answer-box.locked{border-color:var(--line);background:var(--code-bg)}
details.answer-fold{margin:.6em 0 1em}details.answer-fold>summary{cursor:pointer;color:var(--link);font-weight:600;padding:4px 0;user-select:none}
details.answer-fold>.answer-box{margin-top:.2em}
.answer-box.locked textarea{resize:none;cursor:default;color:var(--fg);opacity:.9}
.answer-box textarea{width:100%;min-height:5.5em;resize:vertical;border:1px solid var(--line);border-radius:4px;
padding:8px 10px;background:var(--bg);color:var(--fg);font:14px/1.55 "JetBrains Mono","Fira Code",ui-monospace,
Menlo,Consolas,"Noto Sans Mono CJK TC",monospace}
.answer-bar{display:flex;align-items:center;gap:10px;margin-top:6px}
.answer-bar .status{font-size:13px;color:var(--muted)}.answer-bar .status.err{color:#cf222e}
.answer-box.dirty .status{color:var(--accent)}
.practice{display:flex;gap:10px;flex-wrap:wrap;margin:0 0 6px}
.practice a{border:1px solid var(--line);border-radius:6px;padding:6px 12px}
.nav-grid{display:grid;grid-template-columns:auto 1fr;gap:8px 14px;align-items:center;margin:0 0 14px}
.nav-grid .practice{margin:0}.nav-label{font-weight:700;white-space:nowrap}
.reading table{font-size:.9em}
.todo{border:2px solid var(--link);border-radius:8px;padding:10px 18px 4px;margin:0 0 14px}
.todo.stale{border-color:#cf222e}
.todo-head{display:flex;align-items:center;gap:12px;font-weight:700;font-size:1.1em}
.todo-head a{margin-left:auto;font-size:.8em;font-weight:400}
.todo-stale{color:#cf222e;font-size:.85em}
.todo h2{font-size:1.05em;margin:.6em 0 .3em;border:0}.todo h3{font-size:.95em;margin:.8em 0 .2em}
.todo ul{margin:.2em 0 .6em}
.struggle{border:2px solid #cf222e;border-radius:8px;padding:10px 18px 4px;margin:0 0 14px}
.struggle .todo-head{color:#cf222e}.struggle ul{margin:.2em 0 .6em}
.course{display:inline-block;margin-top:3px;font-size:.82em;color:var(--muted)}
@media (max-width:900px){.layout{display:block}nav.side{position:fixed;z-index:10;left:0;top:0;
transform:translateX(-100%);transition:transform .2s;box-shadow:2px 0 12px rgba(0,0,0,.25)}
nav.side.open{transform:none}main{padding:56px 16px 60px}
.menu-btn{display:block;position:fixed;top:10px;left:10px;z-index:11}}
/* index */
.index table{display:table;width:100%;table-layout:fixed;font-size:14px;line-height:1.6}
.index th:nth-child(1){width:26%}.index th:nth-child(2){width:50%}.index th:nth-child(3){width:24%}
.index td:nth-child(3) code{font-size:.8em;display:inline-block;margin:1px 0}
.index td{word-break:break-word}.index h3{margin-top:1.4em}.index .intro{color:var(--muted)}
.empty{color:var(--muted)}
@media (max-width:700px){.index table{display:block;table-layout:auto}.index th:nth-child(3),.index td:nth-child(3){display:none}}
.search{width:100%;font:inherit;padding:10px 14px;border:1px solid var(--line);border-radius:8px;
background:var(--bg);color:var(--fg);margin:8px 0 20px}
.domain{margin-bottom:28px}.domain h2{margin-top:0}
.count{color:var(--muted);font-size:14px;font-weight:normal}
"""

def pyg_css():
    # pygments 的 class（.k、.s…）掛在 pre code 底下，依主題切換兩套配色
    light = HtmlFormatter(style="default").get_style_defs("pre code")
    dark = HtmlFormatter(style="github-dark").get_style_defs("pre code")
    strip_bg = lambda s: re.sub(r"pre code \{[^}]*\}", "", re.sub(r"pre code \.hll[^}]*\}", "", s))
    light, dark = strip_bg(light), strip_bg(dark)
    dark_scoped = lambda sel: "\n".join(
        sel + " " + line for line in dark.splitlines() if line.startswith("pre code"))
    # 程式碼裡夾中文註解時 lexer 會標成 .err（紅框），不要顯示
    light += "\npre code .err{border:0;color:inherit;background:none}"
    return (light + "\n@media (prefers-color-scheme:dark){\n"
            + dark_scoped(':root:not([data-theme="light"])') + "\n}\n"
            + dark_scoped(':root[data-theme="dark"]') + "\n")


JS = """
(function(){
var root=document.documentElement;
try{var t=localStorage.getItem('theme');if(t)root.setAttribute('data-theme',t);}catch(e){}
window.toggleTheme=function(){var dark=root.getAttribute('data-theme')==='dark'||
(!root.getAttribute('data-theme')&&matchMedia('(prefers-color-scheme: dark)').matches);
var n=dark?'light':'dark';root.setAttribute('data-theme',n);try{localStorage.setItem('theme',n);}catch(e){}
renderMermaid(true);};
// ```mermaid 的圖：照目前主題畫；收起的 <details> 裡量不到大小，打開時才畫；換主題時重畫
function isDark(){var t=root.getAttribute('data-theme');return t?t==='dark':matchMedia('(prefers-color-scheme: dark)').matches;}
function renderMermaid(redo){
  if(!window.mermaid)return;
  mermaid.initialize({startOnLoad:false,securityLevel:'strict',theme:isDark()?'dark':'default'});
  var nodes=[].slice.call(document.querySelectorAll('pre.mermaid')).filter(function(p){
    if(p.dataset.src===undefined)p.dataset.src=p.textContent;
    if(redo&&p.getAttribute('data-processed')){p.removeAttribute('data-processed');p.textContent=p.dataset.src;}
    if(p.getAttribute('data-processed'))return false;
    for(var d=p.closest('details');d;d=d.parentElement.closest('details'))if(!d.open)return false;
    return true;});
  if(nodes.length)mermaid.run({nodes:nodes});
}
window.toggleAnswers=function(open){document.querySelectorAll('details.answer').forEach(function(d){d.open=open;});};
window.toggleBoxes=function(open){document.querySelectorAll('details.answer-fold').forEach(function(d){d.open=open;});};
window.toggleMenu=function(){document.querySelector('nav.side').classList.toggle('open');};
// 作答框：按「儲存」透過 tools/serve.py 寫回 .md 原稿
function fit(ta){ta.style.height='auto';ta.style.height=(ta.scrollHeight+2)+'px';}
window.saveAnswer=function(btn){
  var box=btn.closest('.answer-box'),ta=box.querySelector('textarea'),st=box.querySelector('.status');
  if(location.protocol==='file:'){st.textContent='要存檔請用 python3 tools/serve.py 開啟';return Promise.resolve();}
  btn.disabled=true;st.className='status';st.textContent='儲存中…';
  return fetch('/api/save',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({file:box.dataset.file,line:+box.dataset.line,original:ta.defaultValue,content:ta.value,
      insert:box.dataset.insert==='1',anchor:box.dataset.anchor})})
  .then(function(r){return r.json().then(function(j){return {ok:r.ok,j:j};});})
  .then(function(x){
    btn.disabled=false;
    if(!x.ok){st.className='status err';st.textContent='✗ '+x.j.error;return;}
    var line=+box.dataset.line;
    document.querySelectorAll('.answer-box').forEach(function(b){
      if(b!==box&&b.dataset.file===box.dataset.file&&+b.dataset.line>line)b.dataset.line=+b.dataset.line+x.j.delta;});
    if(x.j.line!==undefined){box.dataset.line=x.j.line;delete box.dataset.insert;delete box.dataset.anchor;}
    ta.defaultValue=ta.value;box.classList.remove('dirty');
    st.textContent='✓ 已儲存 '+new Date().toLocaleTimeString();})
  .catch(function(e){btn.disabled=false;st.className='status err';st.textContent='✗ 連不到 serve.py：'+e;});
};
// 英文閱讀檢測：計時區塊（.rc-timer）管它後面到下一個 h2 之前的文章（.rc-passage）與題目
function fmtSec(a,b){var s=Math.round((new Date(b)-new Date(a))/1000);return Math.floor(s/60)+' 分 '+(s%60)+' 秒';}
function rcSection(timer){var els=[],e=timer.nextElementSibling;while(e&&e.tagName!=='H2'){els.push(e);e=e.nextElementSibling;}return els;}
function rcSetup(timer){
  var d=timer.dataset,els=rcSection(timer),btn=timer.querySelector('.rc-btn'),info=timer.querySelector('.rc-info'),
      st=timer.querySelector('.status');
  var passage=els.filter(function(e){return e.classList.contains('rc-passage');}),
      rest=els.filter(function(e){return !e.classList.contains('rc-passage');});
  var stage=!d.start?0:!d.readDone?1:!d.submit?2:3;
  function hide(list,h){list.forEach(function(e){e.classList.toggle('rc-hidden',h);});}
  hide(passage,stage===0||stage===2);hide(rest,stage<2);
  var lines=['文章 '+d.words+' 字；閱讀建議 '+Math.round(d.readLimit/60)+' 分鐘內、答題建議 '+Math.round(d.answerLimit/60)+' 分鐘內（超過照樣可以交，只會標「超時」）。'];
  if(d.start)lines.push('開始讀：'+d.start.replace('T',' '));
  if(d.readDone)lines.push('讀完：'+d.readDone.replace('T',' ')+'（閱讀 '+fmtSec(d.start,d.readDone)+'，約 '+
    Math.round(d.words/((new Date(d.readDone)-new Date(d.start))/60000))+' 字／分）');
  if(d.submit)lines.push('交卷：'+d.submit.replace('T',' ')+'（答題 '+fmtSec(d.readDone,d.submit)+'）');
  info.innerHTML=lines.map(function(l){return '<div>'+l.replace(/&/g,'&amp;').replace(/</g,'&lt;')+'</div>';}).join('');
  if(stage===3){btn.remove();st.textContent='✓ 已交卷';
    rest.forEach(function(e){e.querySelectorAll('.answer-box').forEach(function(b){var ta=b.querySelector('textarea'),sv=b.querySelector('.save');
      if(ta)ta.readOnly=true;if(sv)sv.disabled=true;});});return;}
  btn.textContent=['開始讀（文章會出現，開始計時）','讀完了（文章收起，題目出現）','交卷（先存所有作答框）'][stage];
  if(location.protocol==='file:'){btn.disabled=true;st.textContent='要計時請用 python3 tools/serve.py 開啟';return;}
  btn.onclick=function(){
    if(stage===2&&!confirm('交卷後就不能再改作答，確定？'))return;
    btn.disabled=true;st.className='status';st.textContent='處理中…';
    // 先記時間（按下的那一刻），再存作答框：每存一格都要重建 HTML（約 2～3 秒），先存會把交卷時間往後推
    fetch('/api/stamp',{method:'POST',headers:{'Content-Type':'application/json'},
      body:JSON.stringify({file:d.file,line:+d.line,field:['start','read_done','submit'][stage]})})
    .then(function(r){return r.json().then(function(j){return {ok:r.ok,j:j};});})
    .then(function(x){
      if(!x.ok)throw new Error(x.j.error);
      // 不重新整理頁面：直接把時間填進 data-*，重畫這一段（文章／題目立刻出現）
      d[['start','readDone','submit'][stage]]=x.j.time;
      var chain=Promise.resolve();
      rest.forEach(function(e){e.querySelectorAll('.answer-box.dirty .save').forEach(function(b){
        chain=chain.then(function(){return window.saveAnswer(b);});});});
      return chain;})
    .then(function(){
      if(document.querySelector('.answer-box.dirty'))throw new Error('交卷時間已記下，但有作答框沒存成功：先按那一格的「儲存」，再重新整理');
      btn.disabled=false;st.textContent='';rcSetup(timer);
      rest.forEach(function(e){e.querySelectorAll('.answer-box textarea').forEach(fit);});})
    .catch(function(e){btn.disabled=false;st.className='status err';st.textContent='✗ '+e.message;});
  };
}
window.addEventListener('beforeunload',function(e){
  if(document.querySelector('.answer-box.dirty')){e.preventDefault();e.returnValue='';}});
// 程式碼區塊的「複製」按鈕；navigator.clipboard 只在 localhost／https 能用，file:// 改用 execCommand
function copyText(text){
  if(navigator.clipboard&&window.isSecureContext)return navigator.clipboard.writeText(text);
  return new Promise(function(ok,fail){var ta=document.createElement('textarea');ta.value=text;
    ta.style.position='fixed';ta.style.opacity='0';document.body.appendChild(ta);ta.select();
    var r=false;try{r=document.execCommand('copy');}catch(e){}document.body.removeChild(ta);r?ok():fail();});
}
// 行號：只在 <body class="lineno"> 的頁面，替標了語言的區塊加左邊一欄（不放進 <code>，複製時不會帶到）
function addLineNumbers(){
  if(!document.body.classList.contains('lineno'))return;
  document.querySelectorAll('main pre>code[class*="language-"]').forEach(function(code){
    var pre=code.parentNode,n=code.textContent.replace(/\\n$/,'').split('\\n').length,nums=[];
    for(var i=1;i<=n;i++)nums.push(i);
    var g=document.createElement('span');g.className='ln-gutter';g.setAttribute('aria-hidden','true');
    g.textContent=nums.join('\\n');pre.insertBefore(g,code);pre.classList.add('has-ln');});
}
function addCopyButtons(){
  document.querySelectorAll('main pre:not(.mermaid)').forEach(function(pre){
    var wrap=document.createElement('div');wrap.className='code-wrap';
    pre.parentNode.insertBefore(wrap,pre);wrap.appendChild(pre);
    var b=document.createElement('button');b.className='copy-btn';b.type='button';b.textContent='複製';
    b.onclick=function(){var code=pre.querySelector('code')||pre;
      copyText(code.textContent).then(function(){b.textContent='✓ 已複製';b.classList.add('done');},
        function(){b.textContent='複製失敗';})
      .then(function(){setTimeout(function(){b.textContent='複製';b.classList.remove('done');},1500);});};
    wrap.appendChild(b);});
}
document.addEventListener('DOMContentLoaded',function(){
  addLineNumbers();
  addCopyButtons();
  document.querySelectorAll('.rc-timer').forEach(rcSetup);
  renderMermaid(false);
  document.querySelectorAll('details').forEach(function(d){d.addEventListener('toggle',function(){if(d.open)renderMermaid(false);});});
  // 收起時 textarea 量不到高度，打開自我練習框、作答框時再算一次
  document.querySelectorAll('details.self-practice,details.answer-fold').forEach(function(d){d.addEventListener('toggle',function(){
    if(d.open)d.querySelectorAll('textarea').forEach(fit);});});
  document.querySelectorAll('main h1[id],main h2[id],main h3[id],main h4[id]').forEach(function(h){
    var a=document.createElement('a');a.className='anchor';a.href='#'+h.id;a.textContent='#';h.appendChild(a);});
  document.querySelectorAll('.answer-box textarea').forEach(function(ta){
    var box=ta.closest('.answer-box'),st=box.querySelector('.status');fit(ta);
    if(box.classList.contains('locked'))return;
    if(location.protocol==='file:'){ta.readOnly=true;box.querySelector('.save').disabled=true;
      st.textContent='唯讀：用 python3 tools/serve.py 開啟才能作答存檔';return;}
    ta.addEventListener('input',function(){fit(ta);var d=ta.value!==ta.defaultValue;box.classList.toggle('dirty',d);
      st.className='status';st.textContent=d?'未儲存':'';});
    ta.addEventListener('keydown',function(e){if((e.ctrlKey||e.metaKey)&&e.key==='s'){e.preventDefault();
      saveAnswer(box.querySelector('.save'));}});});
  var links=[].slice.call(document.querySelectorAll('nav.side li a'));
  if(!links.length||!('IntersectionObserver' in window))return;
  var map={};links.forEach(function(a){map[decodeURIComponent(a.hash.slice(1))]=a;});
  var obs=new IntersectionObserver(function(es){es.forEach(function(e){if(e.isIntersecting&&map[e.target.id]){
    links.forEach(function(a){a.classList.remove('active');});map[e.target.id].classList.add('active');}});},
    {rootMargin:'0px 0px -75% 0px'});
  document.querySelectorAll('main h2[id],main h3[id]').forEach(function(h){obs.observe(h);});
});
})();
"""


def page(title, side, body, depth, lineno=False):
    css_href = "../" * depth + "assets/style.css"
    js_href = "../" * depth + "assets/app.js"
    mermaid = (f'<script src="{"../" * (depth + 1)}tools/vendor/mermaid.min.js"></script>\n'
               if 'class="mermaid"' in body else "")
    return f"""<!doctype html>
<html lang="zh-Hant">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{html.escape(title)}</title>
<link rel="stylesheet" href="{css_href}">
{mermaid}<script src="{js_href}"></script>
</head>
<body{' class="lineno"' if lineno else ""}>
<button class="menu-btn" onclick="toggleMenu()">☰ 目錄</button>
<div class="layout">
<nav class="side">
{side}
</nav>
<main>
{body}
</main>
</div>
</body>
</html>
"""


def side_toc(rel, toc):
    """側欄目錄只放 ## 與 ###；單字測驗（review/vocab/）另外放 #### 的單字（2026-11-21 使用者指定），
    標題「N. 單字（盒子…）：例句」只取「N. 單字」。"""
    vocab = rel.parts[:2] == ("review", "vocab")
    out = []
    for lv, text, hid in toc:
        if lv == 4:
            if not vocab:
                continue
            text = text.split("（")[0].split("：")[0].strip()
        out.append((lv, text, hid))
    return out


def side_nav(src_rel, toc, has_answers, has_boxes=False):
    """側欄：麵包屑、工具按鈕、本頁目錄。"""
    depth = len(src_rel.parts) - 1
    home = "../" * depth + "index.html"
    crumbs = f'<a href="{home}">🏠 首頁</a>'
    # 每一層有 README 的資料夾都列一個麵包屑（small-project/s1-05-asm-calls/ 會有兩層）
    for i in range(1, len(src_rel.parts)):
        folder = Path(*src_rel.parts[:i])
        name = html.escape(src_rel.parts[i - 1])
        if (ROOT / folder / "README.md").exists() and src_rel != folder / "README.md":
            href = "../" * (depth - i) + "README.html"
            crumbs += f' / <a href="{href}">{name}</a>'
        else:
            crumbs += f" / {name}"
    tools = '<button onclick="toggleTheme()">🌓 主題</button>'
    if has_answers:
        tools += ('<button onclick="toggleAnswers(true)">展開答案</button>'
                  '<button onclick="toggleAnswers(false)">收起答案</button>')
    if has_boxes:
        tools += ('<button onclick="toggleBoxes(true)">展開作答框</button>'
                  '<button onclick="toggleBoxes(false)">收起作答框</button>')
    items = "\n".join(
        f'<li class="l{lv}"><a href="#{quote(hid)}">{html.escape(text)}</a></li>' for lv, text, hid in toc)
    return f'<div class="crumbs">{crumbs}</div>\n<div class="tools">{tools}</div>\n<ul>\n{items}\n</ul>'


# ---------- 首頁 ----------

def readme_parts(readme_rel):
    """拆出領域 README 的 (標題, 開頭說明, 「## 筆記列表」那一節)；分類導覽清單與結尾提醒不要。"""
    lines = (ROOT / readme_rel).read_text(encoding="utf-8").splitlines()
    title = lines[0].lstrip("# ").strip()
    intro, section, state = [], [], "intro"
    for line in lines[1:]:
        if line.startswith("## "):
            if state == "list":
                break
            state = "list" if line.strip() == "## 筆記列表" else "other"
            continue
        if state == "intro":
            intro.append(line)
        elif state == "list":
            if re.match(r"^- \[[^\]]+\]\(#", line) or line.startswith("> 新增筆記") or line.strip() == "---":
                continue
            section.append(line)
    return title, "\n".join(intro).strip(), "\n".join(section)


def render_readme_part(text, readme_rel, dom, converted, md):
    """用跟筆記一樣的規則轉 README 片段，但連結以首頁（html/）為基準、id 加上領域前綴避免撞名。"""
    tokens = md.parse(text)
    _, toc = transform(tokens, readme_rel, converted, md, out_dir=OUT)
    for t in tokens:
        if t.type == "heading_open":
            t.attrSet("id", f"{dom}-{t.attrGet('id')}")
    body = fix_cjk_strong(md.renderer.render(tokens, md.options, {}))
    return body, [(lv, text, f"{dom}-{hid}") for lv, text, hid in toc]


def course_label(src):
    """筆記 metadata 的「> 課程：」那一行，去掉連結語法只留文字；不屬於課程的回傳 None。"""
    for line in src.splitlines()[:12]:
        if line.startswith("> 課程："):
            return re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", line[len("> 課程："):]).strip()
    return None


def add_course_tags(list_html, courses):
    """首頁表格裡，屬於課程的筆記在連結下面加一行課程標籤（搜尋也搜得到）。"""
    def tag(m):
        rel = unquote(m.group(1))[:-len(".html")] + ".md"
        label = courses.get(rel)
        return m.group(0) + (f'<br><span class="course">📚 {html.escape(label)}</span>' if label else "")
    return re.sub(r'<td><a href="([^"]+\.html)"[^>]*>.*?</a>', tag, list_html)




# 首頁每個領域最上面的按鈕（2026-11-29 使用者指定：實用 C 工具頁要像〈課程目錄〉那樣是按鈕，放在 C 筆記最上面，不要排在筆記列表的最後）。
# 值是 (按鈕文字, 相對 repo 根目錄的 .md 路徑)；該領域 README 另外在「## 速查工具」一節列出，完整 README 也點得到。
DOMAIN_BUTTONS = {
    "c": [("🧰 實用 C 工具（常查的表）", "c/實用C工具-常查的表放在同一頁.md"),
          ("🧩 實用 C 函式（依用途）", "c/實用C函式-常用的函式依用途放在同一頁.md")],
}


TODO = ROOT / "learning" / "今日待辦.md"


def todo_block(converted, md):
    """首頁最上面的「今日待辦」區（2026-11-10 使用者指定，取代原本的「📖 繼續閱讀」按鈕）：
    畫出 learning/今日待辦.md 從「## 今天」那一行到檔尾的內容。標題裡的日期跟瀏覽器的今天不同時，
    由 JS 標「⚠️ 還沒更新」（在瀏覽器比，隔天沒重建也看得出來）。"""
    if not TODO.is_file():
        return ""
    lines = TODO.read_text(encoding="utf-8").split("\n")
    start = next((i for i, l in enumerate(lines) if l.startswith("## 今天")), None)
    if start is None:
        return ""
    m = re.search(r"\d{4}-\d{2}-\d{2}", lines[start])
    date = m.group(0) if m else ""
    body, _ = render_readme_part("\n".join(lines[start:]), TODO.relative_to(ROOT), "todo", converted, md)
    return (f'<section class="todo" data-date="{date}">'
            f'<div class="todo-head">📝 今日待辦<span class="todo-stale" hidden>⚠️ 這份待辦是 {date[5:]} 的，還沒更新到今天</span>'
            f'<a href="learning/{quote("今日待辦")}.html">原檔</a></div>{body}</section>'
            "<script>(function(){var s=document.querySelector('.todo');if(!s)return;"
            "var d=new Date(),t=d.getFullYear()+'-'+('0'+(d.getMonth()+1)).slice(-2)+'-'+('0'+d.getDate()).slice(-2);"
            "if(s.dataset.date!==t){s.classList.add('stale');s.querySelector('.todo-stale').hidden=false;}})();</script>")


def struggle_block(converted, md):
    """首頁〈今日待辦〉框的上面、獨立一框的「⚠️ 反覆錯的觀念」（2026-12-02 使用者指定）：畫出
    learning/今日待辦.md 的「## ⚠️ 反覆錯的觀念」一節（到下一個 ## 為止）。一個項目都沒有（沒有 `- ` 開頭的行）就不畫。"""
    if not TODO.is_file():
        return ""
    lines = TODO.read_text(encoding="utf-8").split("\n")
    start = next((i for i, l in enumerate(lines) if l.startswith("## ⚠️ 反覆錯的觀念")), None)
    if start is None:
        return ""
    end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith("## ")), len(lines))
    part = [l for l in lines[start + 1:end] if not l.startswith(">")]  # 說明只留在原檔
    if not any(l.startswith("- ") for l in part):
        return ""
    body, _ = render_readme_part("\n".join(part), TODO.relative_to(ROOT), "struggle", converted, md)
    return (f'<section class="struggle"><div class="todo-head">⚠️ 反覆錯的觀念（升到盒子 3 才拿掉）'
            f'<a href="learning/{quote("今日待辦")}.html">原檔</a></div>{body}</section>')


PROJECTS = ROOT / "learning" / "專案練習.md"


def projects_block(converted, md):
    """首頁〈今日待辦〉下面的「專案練習區」（2026-12-01 使用者指定）：畫出 learning/專案練習.md 的
    「## 專案列表」一節（到下一個 ## 為止），列出全部完成與未完成的寫程式專案，連到規格與程式碼資料夾。"""
    if not PROJECTS.is_file():
        return ""
    lines = PROJECTS.read_text(encoding="utf-8").split("\n")
    start = next((i for i, l in enumerate(lines) if l.startswith("## 專案列表")), None)
    if start is None:
        return ""
    end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith("## ")), len(lines))
    body, _ = render_readme_part("\n".join(lines[start + 1:end]), PROJECTS.relative_to(ROOT), "projects", converted, md)
    return (f'<section class="todo projects"><div class="todo-head">🛠️ 專案練習區（不擋進度）'
            f'<a href="learning/{quote("專案練習")}.html">原檔與規則</a></div>{body}</section>')


VOCAB_BOOK = ROOT / "english" / "技術英文單字本.md"


def latest_vocab_button():
    """首頁按鈕列的「🆕 最新新字」（2026-12-02 使用者指定：不再提醒讀新字，但首頁要點得到）：
    連到單字本最後一個「### 第N批…」標題（最新收進來的那一批）。"""
    if not VOCAB_BOOK.is_file():
        return ""
    heads = re.findall(r"^### (第[^\n]*批[^\n]*)$", VOCAB_BOOK.read_text(encoding="utf-8"), re.M)
    if not heads:
        return ""
    h = heads[-1]
    m = re.search(r"\d{4}-(\d{2}-\d{2})", h)
    label = h.split("：")[0] + (f"（{m.group(1)}）" if m else "")
    return (f'<a href="english/{quote("技術英文單字本")}.html#{quote(slugify(h))}">'
            f'🆕 新字：{html.escape(label)}</a>')


READING = ROOT / "small-project" / "en-reading-check" / "README.md"


def reading_block(converted, md):
    """首頁的「📈 英文閱讀檢測趨勢」（2026-12-02 使用者指定）：畫出 small-project/en-reading-check/README.md
    〈四、趨勢表〉一節裡的表格（只取表格的行，說明留在原檔）。"""
    if not READING.is_file():
        return ""
    lines = READING.read_text(encoding="utf-8").split("\n")
    start = next((i for i, l in enumerate(lines) if l.startswith("## ") and "趨勢表" in l), None)
    if start is None:
        return ""
    end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith("## ")), len(lines))
    table = [l for l in lines[start + 1:end] if l.startswith("|")]
    if not table:
        return ""
    body, _ = render_readme_part("\n".join(table), READING.relative_to(ROOT), "reading", converted, md)
    return (f'<section class="todo reading"><div class="todo-head">📈 英文閱讀檢測趨勢（每週一）'
            f'<a href="small-project/en-reading-check/README.html#{quote(slugify(lines[start][3:]))}">原檔與規則</a></div>{body}</section>')


def domain_buttons(dom):
    """首頁某個領域標題下面的按鈕列（DOMAIN_BUTTONS），樣式跟〈課程目錄〉那排一樣。"""
    items = DOMAIN_BUTTONS.get(dom, [])
    if not items:
        return ""
    return ('<div class="practice">' + "".join(
        f'<a href="{quote(str(Path(rel).with_suffix(".html")))}">{html.escape(label)}</a>' for label, rel in items)
        + "</div>\n")


def build_index(domains, converted, md, courses):
    blocks, side_items, total = [], [], 0
    for dom in domains:
        readme = Path(dom) / "README.md"
        title, intro, section = readme_parts(readme)
        intro_html, _ = render_readme_part(intro, readme, dom, converted, md)
        list_html, toc = render_readme_part(section, readme, dom, converted, md)
        list_html = add_course_tags(list_html, courses)
        # 每個分類（### 開頭到下一個 ###）包成一個區塊，搜尋時整塊沒命中就藏起來
        pieces = re.split(r"(?=<h3 )", list_html)
        list_html = "".join(f'<div class="cat">{x}</div>' for x in pieces if x.strip())
        n = sum(1 for r in converted if r.startswith(dom + "/") and not r.endswith("README.md"))
        total += n
        blocks.append(
            f'<section class="domain"><h2 id="{html.escape(dom)}">{html.escape(title)} '
            f'<span class="count">{n} 篇 · <a href="{quote(dom)}/README.html">完整 README</a></span></h2>\n'
            + domain_buttons(dom) +
            f'<div class="intro">{intro_html}</div>\n{list_html}</section>')
        side_items.append(f'<li class="l2"><a href="#{quote(dom)}">{html.escape(title.replace(" 筆記索引", ""))}'
                          f'</a></li>')
        side_items += [f'<li class="l3"><a href="#{quote(hid)}">{html.escape(text)}</a></li>'
                       for lv, text, hid in toc if lv == 3]
    side = ('<div class="crumbs">🏠 首頁</div><div class="tools"><button onclick="toggleTheme()">🌓 主題</button></div>'
            "<ul>" + "".join(side_items) + "</ul>")
    reviews = sorted((ROOT / "review").glob("20*.md"))

    def link(rel, label):
        return f'<a href="{quote(rel)}">{html.escape(label)}</a>'

    # 首頁導覽按鈕分三列（2026-12-02 使用者指定：按鈕太多要整理）：今天要用的、課程與紀錄、英文
    nav_rows = [
        ("📅 今天", (link(f"review/{reviews[-1].stem}.html", f"🔁 最新複習：{reviews[-1].stem[:10]}") if reviews else "")
         + latest_vocab_button()),
        ("📚 課程", link("learning/課程目錄.html", "課程目錄") + link("small-project/README.html", "課程練習區")
         + link("review/README.html", "間隔複習") + link("learning/問答紀錄.html", "問答紀錄")
         + link("CLAUDE.html", "上課與筆記規則")),
        ("🔤 英文", link("learning/英文學習進度.html", "英文學習進度") + link("english/技術英文單字本.html", "單字本")
         + link("learning/英文單字排程.html", "單字排程") + link("small-project/en-reading-check/README.html", "閱讀檢測")),
    ]
    practice = ('<div class="nav-grid">' + "".join(
        f'<div class="nav-label">{label}</div><div class="practice">{links}</div>' for label, links in nav_rows)
        + "</div>")
    body = ('<h1>筆記總索引</h1>' + struggle_block(converted, md) + todo_block(converted, md) + projects_block(converted, md) + reading_block(converted, md) + practice +
            f'<input class="search" id="q" placeholder="搜尋筆記、主題、關鍵字（共 {total} 篇，空白分隔多個詞）" autofocus>'
            '<p class="empty" id="empty" hidden>沒有符合的筆記。</p>'
            + '<div class="index">' + "\n".join(blocks) + "</div>"
            + "<script>(function(){var q=document.getElementById('q');"
            "var rows=[].slice.call(document.querySelectorAll('.index tbody tr'));"
            "rows.forEach(function(r){r._t=r.textContent.toLowerCase();});"
            "q.addEventListener('input',function(){"
            "var ws=q.value.toLowerCase().split(/\\s+/).filter(Boolean),hits=0;"
            "rows.forEach(function(r){var ok=ws.every(function(w){return r._t.indexOf(w)>=0;});"
            "r.style.display=ok?'':'none';if(ok)hits++;});"
            "var vis=function(el){return [].some.call(el.querySelectorAll('tbody tr'),function(r){return r.style.display!=='none';});};"
            "document.querySelectorAll('.index .cat').forEach(function(c){"
            "c.style.display=(!ws.length||vis(c))?'':'none';});"
            "document.querySelectorAll('.index .domain').forEach(function(d){"
            "d.style.display=(!ws.length||vis(d))?'':'none';"
            "var i=d.querySelector('.intro');if(i)i.style.display=ws.length?'none':'';});"
            "document.getElementById('empty').hidden=!(ws.length&&!hits);});})();</script>")
    (OUT / "index.html").write_text(page("筆記總索引", side, body, 0), encoding="utf-8")


def main():
    # 先重算 learning/複習排程.md 的〈統計：每天到期幾題〉（排程表改了，統計跟著改）
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import review_stats
    review_stats.update()

    files = note_files()
    converted = {f.as_posix() for f in files}
    md = make_md()
    if OUT.exists():
        shutil.rmtree(OUT)
    (OUT / "assets").mkdir(parents=True)
    (OUT / "assets" / "style.css").write_text(CSS + pyg_css(), encoding="utf-8")
    (OUT / "assets" / "app.js").write_text(JS, encoding="utf-8")

    titles, domains, courses = {}, [], {}
    for rel in files:
        src = (ROOT / rel).read_text(encoding="utf-8")
        if (label := course_label(src)):
            courses[rel.as_posix()] = label
        tokens = md.parse(src)
        mark_answer_boxes(tokens, rel, src.splitlines())
        mark_reading_checks(tokens, rel, md)
        title, toc = transform(tokens, rel, converted, md)
        toc = side_toc(rel, toc)
        title = title or rel.stem
        titles[rel.as_posix()] = title
        if rel.name == "README.md" and rel.parts[0] not in domains and rel.parts[0] not in PRACTICE_DIRS:
            domains.append(rel.parts[0])
        body = fix_cjk_strong(md.renderer.render(tokens, md.options, {}))
        has_answers = 'class="answer"' in body
        out = OUT / rel.with_suffix(".html")
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(page(title, side_nav(rel, toc, has_answers, 'class="answer-fold"' in body), body, len(rel.parts) - 1,
                            lineno_page(rel)), encoding="utf-8")

    missing = sorted({f.parts[0] for f in files if len(f.parts) > 1} - set(domains) - set(PRACTICE_DIRS))
    if missing:
        print("警告：這些領域沒有 README.md：", missing, file=sys.stderr)
    build_index(sorted(domains), converted, md, courses)
    print(f"已產生 {len(files)} 篇 → {OUT.relative_to(ROOT)}/（首頁：html/index.html）")


if __name__ == "__main__":
    main()
