#!/bin/sh
# run.sh：每一種結束方式跑一次，印出 $?（被訊號殺掉時，shell 會先印一行 Aborted、Segmentation fault 之類的訊息）
./die;          echo "正常 return 0      → $?"
./die ret3;     echo "return 3           → $?"
./die ret300;   echo "return 300         → $?"
./die abort;    echo "abort()            → $?"
./die segv;     echo "讀位址 0           → $?"
./die fpe;      echo "整數除以 0         → $?"
./die pause & pid=$!; sleep 0.2; kill -INT  $pid; wait $pid; echo "kill -INT（Ctrl+C）→ $?"
./die pause & pid=$!; sleep 0.2; kill -TERM $pid; wait $pid; echo "kill（預設 TERM）  → $?"
./die pause & pid=$!; sleep 0.2; kill -KILL $pid; wait $pid; echo "kill -9            → $?"
./nosuch 2>/dev/null; echo "找不到命令         → $?"
printf 'x\n' > noexec.txt; ./noexec.txt 2>/dev/null; echo "找到了但不能執行   → $?"
