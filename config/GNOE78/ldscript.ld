/*
 * Linker script for ngcld (SN Systems ProDG linker, GNU ld syntax).
 *
 * .vmtext is the code the game keeps in files/vmtext.bin and maps at
 * 0x7F004000 with Nintendo's VM library. tools/vmdol.py splits it back out of
 * the linked DOL.
 *
 * The rest reproduces the retail main.dol. .bss sits before the small-data
 * sections. The startup code sets r13 = _SDA_BASE_ (.sdata + 0x8000) and
 * r2 = r13 + 0x10000; .sdata2 is reached through r13 too.
 */
ENTRY(__start)

SECTIONS
{
	. = 0x7F004000;
	.vmtext : { *(.vmtext) }
	/* GCC constructor/destructor lists: -1, pointers in link order, 0. Walked by
	 * __do_global_ctors (fn_800121CC) from main. */
	. = ALIGN(32);
	.ctors : { *(.ctors) }
	. = ALIGN(32);
	.dtors : { *(.dtors) }

	. = 0x80003100;
	.init : { *(.init) }
	/* The startup files' code comes last, in an order of its own: toshi/TGFX_GC is
	 * in .text2, after game/DiscErrorText, although its data comes before
	 * (splits.txt, `rename:`). */
	.text : { *(.text) *(.text2) }
	.rodata : { *(.rodata) }
	.data : { *(.data) }
	.bss : { *(.bss) }
	. = ALIGN(32);
	.sdata : { *(.sdata) }
	.sbss : { *(.sbss) *(.sbss2) }
	. = ALIGN(32);
	.sdata2 : { *(.sdata2) }

	/* Names dtk gives the list starts (Metrowerks' linker defines them itself) */
	_ctors = ADDR(.ctors);
	_dtors = ADDR(.dtors);
	_SDA_BASE_ = ADDR(.sdata) + 0x8000;
	/* The SDK's low-memory globals that the code reads through symbols
	 * (ABS entries in symbols.txt, relocations in config.yml). */
	__OSBusClock = 0x800000F8;
	_SDA2_BASE_ = _SDA_BASE_ + 0x10000;
}
