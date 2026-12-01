#!/usr/bin/env python3
"""在本機開 HTML 版筆記，並讓作答框的「儲存」把答案寫回 .md 原稿。

用法：python3 tools/serve.py [port]（預設 8000），然後開 http://localhost:8000
只聽 127.0.0.1；只接受寫 small-project/ 與 review/ 底下的 .md（以及 build_html.ANSWER_FILES 列出的檔案）；寫完會重跑 build_html.py。
英文閱讀檢測的計時（/api/stamp）：把伺服器的時間寫進 ```timer 區塊，已記過的欄位不能改。
"""
import datetime
import json
import os
import re
import sys
import threading
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_html  # noqa: E402
import importlib  # noqa: E402

ROOT = build_html.ROOT
LOCK = threading.Lock()


def rebuild():
    """重建 HTML 前先重新載入 build_html.py（2026-12-01：serve.py 開著時改了 build_html.py，
    存檔觸發的重建還在用啟動時的舊程式，把首頁新加的按鈕、專案練習區蓋掉）。呼叫端要持有 LOCK。"""
    importlib.reload(build_html)
    build_html.main()
FENCE_OPEN = re.compile(r"^(\s*)(`{3,}|~{3,})\s*$")


class SaveError(Exception):
    def __init__(self, status, msg):
        super().__init__(msg)
        self.status = status


def fence_content(lines, start, indent, fence):
    """回傳 (結束行號, 內容)；內容的算法跟 markdown-it 一樣：去掉縮排、每行接 \\n。"""
    for end in range(start + 1, len(lines)):
        s = lines[end]
        if s.startswith(indent) and s[len(indent):].rstrip() and set(s[len(indent):].rstrip()) == {fence[0]} \
                and len(s[len(indent):].rstrip()) >= len(fence):
            body = [l[len(indent):] if l.startswith(indent) else l.lstrip() for l in lines[start + 1:end]]
            return end, "".join(l + "\n" for l in body)
    raise SaveError(409, "找不到作答框的結尾，請重新整理頁面")


STALE = "檔案在別處被改過（例如已經批改），請先把框裡的內容複製起來，再重新整理頁面"


def insert_practice(lines, line, content, anchor=None):
    """在批改區塊後面（第 line 行之前）插入自我練習框；回傳 (行數變化, 作答框開頭的行號)。

    頁面產生後 .md 若被改過（例如 Claude 在上面加了成績表的列），頁面記的行號會錯位。
    所以插入前要同時確認：第 line 行之前那行就是頁面記下的批改區塊最後一行（anchor），
    而且第 line 行已經離開引言區塊——否則會插進批改的中間（2026-11-03 發生過）。"""
    if not 0 < line <= len(lines) or not lines[line - 1].lstrip().startswith(">"):
        raise SaveError(409, STALE)
    if anchor is None or lines[line - 1].rstrip() != anchor.rstrip():
        raise SaveError(409, STALE)
    if line < len(lines) and lines[line].lstrip().startswith(">"):
        raise SaveError(409, STALE)
    k = line
    while k < len(lines) and not lines[k].strip():
        k += 1
    if k < len(lines) and lines[k].strip().startswith(build_html.PRACTICE_LABEL):
        raise SaveError(409, "這裡已經有自我練習框了，請先把框裡的內容複製起來，再重新整理頁面")
    indent = re.match(r"\s*", lines[line - 1]).group(0)
    body = fence_lines(indent, content)
    new = ["", indent + build_html.PRACTICE_LABEL, ""] + body
    lines[line:line] = new
    return len(new), line + 3


def fence_lines(indent, content):
    body = content.replace("\r\n", "\n").rstrip("\n")
    longest = max((len(r) for r in re.findall(r"`+", body)), default=0)
    fence = "`" * max(3, longest + 1)  # 答案裡有 ``` 時，外框要比它長
    out = [indent + fence]
    if body:
        out += [indent + l if l else "" for l in body.split("\n")]
    out.append(indent + fence)
    return out


def save_answer(rel, line, original, content, insert=False, anchor=None):
    path = (ROOT / rel).resolve()
    try:
        rel_path = path.relative_to(ROOT)
    except ValueError:
        raise SaveError(403, "只能寫 repo 裡的檔案")
    if not build_html.answerable(rel_path) or path.suffix != ".md" or not path.is_file():
        raise SaveError(403, "只能寫 small-project/、review/ 底下的 .md，以及 ANSWER_FILES 列出的檔案")

    text = path.read_text(encoding="utf-8")
    lines = text.split("\n")
    if insert:
        delta, new_line = insert_practice(lines, line, content, anchor)
        write_lines(path, lines)
        return delta, new_line
    m = FENCE_OPEN.match(lines[line]) if 0 <= line < len(lines) else None
    if not m:
        raise SaveError(409, "檔案在別處被改過（例如已經批改），請先把框裡的內容複製起來，再重新整理頁面")
    indent, fence = m.group(1), m.group(2)
    end, current = fence_content(lines, line, indent, fence)
    norm = lambda s: s.replace("\r\n", "\n").rstrip("\n")
    if norm(current) != norm(original):
        raise SaveError(409, "這一格在別處被改過（例如直接改了 .md），請先把框裡的內容複製起來，再重新整理頁面")

    new = fence_lines(indent, content)
    lines[line:end + 1] = new

    # 作答標籤還是 `YYYY-MM-DD` 的，存檔時填上今天
    k = line - 1
    while k >= 0 and not lines[k].strip():
        k -= 1
    for j in (k, k - 1, k - 2):
        if j >= 0 and "YYYY-MM-DD" in lines[j] and lines[j].lstrip().startswith("**第"):
            lines[j] = lines[j].replace("YYYY-MM-DD", datetime.date.today().isoformat())
            break

    write_lines(path, lines)
    return len(new) - (end + 1 - line), None


def stamp_timer(rel, line, field, now):
    """英文閱讀檢測：在 ```timer 區塊的 field 那一行填上現在的時間（伺服器時鐘）。已經填過的不能改，順序不能跳。"""
    if field not in build_html.TIMER_FIELDS:
        raise SaveError(400, "沒有這個欄位")
    path = (ROOT / rel).resolve()
    try:
        rel_path = path.relative_to(ROOT)
    except ValueError:
        raise SaveError(403, "只能寫 repo 裡的檔案")
    if not build_html.answerable(rel_path) or path.suffix != ".md" or not path.is_file():
        raise SaveError(403, "只能寫 small-project/、review/ 底下的 .md")
    lines = path.read_text(encoding="utf-8").split("\n")
    if not (0 <= line < len(lines)) or lines[line].strip() != "```timer":
        raise SaveError(409, "找不到計時區塊，請重新整理頁面")
    end = next((k for k in range(line + 1, len(lines)) if lines[k].strip() == "```"), None)
    if end is None:
        raise SaveError(409, "計時區塊沒有結尾")
    pos = {}
    for k in range(line + 1, end):
        key, sep, val = lines[k].partition(":")
        if sep:
            pos[key.strip()] = (k, val.strip())
    if field not in pos:
        raise SaveError(409, f"計時區塊裡沒有 {field}: 這一行")
    if pos[field][1]:
        raise SaveError(409, "這一步已經記過時間了，不能重新計時；請重新整理頁面")
    i = build_html.TIMER_FIELDS.index(field)
    if i and not pos.get(build_html.TIMER_FIELDS[i - 1], (0, ""))[1]:
        raise SaveError(409, "上一步還沒按")
    k = pos[field][0]
    lines[k] = lines[k].split(":", 1)[0] + ": " + now
    write_lines(path, lines)
    return now


def write_lines(path, lines):
    tmp = path.with_suffix(".md.tmp")
    tmp.write_text("\n".join(lines), encoding="utf-8")
    os.replace(tmp, path)


class Handler(SimpleHTTPRequestHandler):
    # 原始碼與 .md 一律當 UTF-8 純文字送出：不寫 charset，瀏覽器會用錯編碼把中文顯示成亂碼；.gdb 這類沒登記的副檔名還會變成下載
    TEXT_SUFFIXES = {".md", ".c", ".h", ".s", ".S", ".rs", ".gdb", ".sh", ".ld", ".toml", ".txt"}

    def guess_type(self, path):
        if Path(path).suffix in self.TEXT_SUFFIXES or Path(path).name in ("Makefile", "Kbuild", "Kconfig"):
            return "text/plain; charset=utf-8"
        return super().guess_type(path)

    def end_headers(self):
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def do_GET(self):
        if self.path in ("/", "/index.html"):
            self.send_response(302)
            self.send_header("Location", "/html/index.html")
            self.end_headers()
            return
        super().do_GET()

    def reply(self, status, obj):
        data = json.dumps(obj, ensure_ascii=False).encode()
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_POST(self):
        if self.path not in ("/api/save", "/api/stamp"):
            return self.reply(404, {"error": "沒有這個 API"})
        # 擋掉其他網站對 localhost 發的請求：Host 只能是本機名稱（防 DNS rebinding）、Origin 要同源、只收 JSON
        port = self.server.server_port
        host = self.headers.get("Host", "")
        origin = self.headers.get("Origin")
        if host not in (f"localhost:{port}", f"127.0.0.1:{port}") or (origin and origin != f"http://{host}"):
            return self.reply(403, {"error": "不接受其他網站的請求"})
        if not self.headers.get("Content-Type", "").startswith("application/json"):
            return self.reply(415, {"error": "要用 JSON"})
        try:
            req = json.loads(self.rfile.read(int(self.headers.get("Content-Length", 0))))
            if self.path == "/api/stamp":
                # 時間在收到請求時就取：上一次存檔的重建可能還占著 LOCK，等鎖的時間不能算進去
                arrived = datetime.datetime.now().isoformat(timespec="seconds")
                with LOCK:
                    now = stamp_timer(req["file"], int(req["line"]), req["field"], arrived)
                # 先回覆、再重建 HTML：頁面不用等重建（約 2～3 秒）就能顯示文章／題目，計時才準
                self.reply(200, {"ok": True, "time": now})
                self.log_message("計時 %s 第 %d 行 %s = %s", req["file"], int(req["line"]) + 1, req["field"], now)
                with LOCK:
                    rebuild()
                return
            with LOCK:
                delta, new_line = save_answer(req["file"], int(req["line"]), req["original"], req["content"],
                                              bool(req.get("insert")), req.get("anchor"))
                rebuild()
            self.log_message("已寫入 %s 第 %d 行", req["file"], int(req["line"]) + 1)
            reply = {"ok": True, "delta": delta}
            if new_line is not None:
                reply["line"] = new_line
            self.reply(200, reply)
        except SaveError as e:
            self.reply(e.status, {"error": str(e)})
        except (KeyError, ValueError, json.JSONDecodeError) as e:
            self.reply(400, {"error": f"請求格式錯誤：{e}"})


def main():
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 8000
    with LOCK:
        build_html.main()
    server = ThreadingHTTPServer(("127.0.0.1", port), partial(Handler, directory=str(ROOT)))
    print(f"開啟 http://localhost:{port}/ （Ctrl+C 結束）")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
