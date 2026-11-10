#!/bin/sh
# 建立 LWN 導讀第 1 週的實驗腳本（在這個資料夾裡執行：sh mkscripts.sh）
# opt.sh：#! 行的直譯器後面帶三個選項，看 kernel 怎麼把它們交給直譯器
printf '#!./show_args -a -b -c\n' > opt.sh
# s0～s6：一層包一層的腳本。s0 的直譯器是 show_args，s1 的直譯器是 s0，依此類推
printf '#!./show_args\n' > s0
for i in 1 2 3 4 5 6; do
	printf '#!./s%d\n' $((i - 1)) > s$i
done
chmod +x opt.sh s0 s1 s2 s3 s4 s5 s6
