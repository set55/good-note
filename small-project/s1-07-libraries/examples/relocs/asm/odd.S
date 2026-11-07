/* odd.S：C 編譯器平常不會產生、要手寫組合語言才看得到的重定位類型 */
	.data
	.globl	ext_sym            /* 不在這個檔案定義，當成外部符號 */
small:	.byte	ext_sym            /* R_X86_64_8：填 1 byte 的絕對位址 */
	.byte	ext_sym - .        /* R_X86_64_PC8：1 byte 的相對距離 */
	.word	ext_sym            /* R_X86_64_16 */
	.word	ext_sym - .        /* R_X86_64_PC16 */
	.quad	ext_sym - .        /* R_X86_64_PC64：8 byte 的相對距離 */
	.long	ext_sym@SIZE       /* R_X86_64_SIZE32：符號的大小（32 位元） */
	.quad	ext_sym@SIZE       /* R_X86_64_SIZE64：符號的大小（64 位元） */
	.quad	ext_sym@GOTOFF     /* R_X86_64_GOTOFF64：符號到 GOT 開頭的距離 */
	.quad	ext_sym@GOTPCREL   /* R_X86_64_GOTPCREL64 */
	.quad	ext_sym@GOTPLT     /* R_X86_64_GOTPLT64 */
	.reloc	., R_X86_64_NONE, ext_sym  /* R_X86_64_NONE：什麼都不做 */

	.text
	.globl	odd
odd:
	movl	ext_sym@GOT, %eax                       /* R_X86_64_GOT32：GOT 那格到 GOT 開頭的距離 */
	leaq	_GLOBAL_OFFSET_TABLE_(%rip), %rbx       /* R_X86_64_GOTPC32：到 GOT 開頭的 %rip 相對距離 */
	ret
