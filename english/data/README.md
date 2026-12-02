# english/data：單字的來源字表

> 課程：[技術英文](../../learning/課程目錄.md#技術英文)｜課程文件（單字來源資料）
> 建立日期：2026-11-14
> 情境：使用者要求單字照計劃排（2026-11-14）：生活字照 NGSL 的頻率、技術字照 kernel 文件與 commit message 的頻率，先篩掉已經會的，再每天收新字

**一句話結論：這裡是「接下來要學哪些字、照什麼順序」的原始資料；每天的新字由 Claude 照程度從這裡挑（2026-12-02 起不再出篩字表）。**

---

## 一、檔案

| 檔案 | 內容 | 來源與授權 |
|---|---|---|
| `ngsl-1.2-stats.csv` | NGSL 1.2 的 2809 個字，依頻率排名（`SFI Rank`） | [New General Service List](https://www.newgeneralservicelist.com/new-general-service-list)，Browne, C., Culligan, B., & Phillips, J.（2013）。授權 CC BY-SA 4.0，原樣保存，2026-11-14 下載 |
| `ngsl-1.2-lemmatized-for-teaching.csv` | 同一份字表，每列是一個字和它的變化形（`abandon,abandons,abandoned,abandoning`） | 同上 |
| `kernel-tech-freq.tsv` | kernel 社群文字裡、**不在 NGSL 裡**的字，依出現次數排序（欄位：字、次數、在幾份來源出現） | 本 repo 自己算的（見下一節） |

## 二、`kernel-tech-freq.tsv` 怎麼來的

- **語料**（2026-11-14 下載，只用來算次數，原文不存進 repo）：
  - `torvalds/linux` master 的 `Documentation/process/` 22 篇（`howto`、`1.Intro`～`8.Conclusion`、`submitting-patches`、`coding-style`、`code-of-conduct`、`stable-kernel-rules`、`changes`、`volatile-considered-harmful`、`maintainer-pgp-guide`、`researcher-guidelines`、`handling-regressions`、`submit-checklist`、`adding-syscalls`、`deprecated`、`email-clients`），約 6.3 萬字；
  - 主線最新 1000 則 commit message（GitHub API），約 17.6 萬字。
- **算法**（`tools/vocab_techfreq.py`）：去掉程式碼行、`Signed-off-by:` 這類標籤行、反引號裡的東西與帶 `_`／`/`／`()` 的識別字；只留 `/usr/share/dict/american-english` 裡有的字；粗略把字尾 `-s`／`-ed`／`-ing` 還原；扣掉 NGSL 全部的字與變化形；出現 5 次以上才列。
- **已知的毛病**：還原字尾很粗糙（例如 `pars` 是 `parse` 還原壞掉）；數字字（`two`）、人名（`linus`）沒全濾掉。取字時人工跳過，篩字表也已跳過。

> 新增資料時，記得加進上面的表格。
