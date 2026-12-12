ENTRY(_start)
SECTIONS {
 . = 0x80000000;
 .text : { *(.text.init) *(.text*) }
 .rodata : { *(.rodata*) }
 .data : { *(.sdata*) *(.data*) }
 . = ALIGN(8);
 __bss_start = .;
 .bss : { *(.sbss*) *(.bss*) *(COMMON) }
 . = ALIGN(8);
 __bss_end = .;
 . = ALIGN(16);
 . += 16384;
 __stack_top = .;
}
