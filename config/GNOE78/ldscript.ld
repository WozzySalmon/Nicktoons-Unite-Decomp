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

	. = 0x80003100;
	.init : { *(.init) }
	.text : { *(.text) }
	.rodata : { *(.rodata) }
	.data : { *(.data) }
	.bss : { *(.bss) }
	. = ALIGN(32);
	.sdata : { *(.sdata) }
	.sbss : { *(.sbss) *(.sbss2) }
	. = ALIGN(32);
	.sdata2 : { *(.sdata2) }

	_SDA_BASE_ = ADDR(.sdata) + 0x8000;
	_SDA2_BASE_ = _SDA_BASE_ + 0x10000;
}
