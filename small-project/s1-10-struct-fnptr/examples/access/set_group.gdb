# set_group.gdb：停在 set_group，每執行一條指令就印出相關的暫存器與那個 byte
break set_group
run
printf "start: esi=%#x  byte=%#x\n", $esi, *(unsigned char *)$rdi
stepi
printf "andl $7:      esi=%#x\n", $esi
stepi
printf "leal:         eax=%#x\n", $eax
stepi
printf "movzbl:       esi=%#x\n", $esi
stepi
printf "andl $-57:    esi=%#x\n", $esi
stepi
printf "orl:          esi=%#x\n", $esi
stepi
printf "movb:         byte=%#x\n", *(unsigned char *)$rdi
continue
