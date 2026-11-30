#!/bin/sh
# 建立 LWN 導讀第 1 週照原文重做的腳本（在這個資料夾裡執行：sh mkwrappers.sh）
# wrapper：第一行只有直譯器 show_info，看 kernel 怎麼改 argv
printf '#!./show_info\n' > wrapper
# wrapper_args：直譯器後面帶三個選項
printf '#!./show_info -a -b -c\n' > wrapper_args
# wrapper2～wrapper6：一層包一層，wrapperN 的直譯器是 wrapper(N-1)
printf '#!./wrapper\n' > wrapper2
for i in 3 4 5 6; do
	printf '#!./wrapper%d\n' $((i - 1)) > wrapper$i
done
chmod +x show_info.sh wrapper wrapper_args wrapper2 wrapper3 wrapper4 wrapper5 wrapper6
