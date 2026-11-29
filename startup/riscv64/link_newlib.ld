/* SPDX-FileCopyrightText: 2026 HI-REST and the HFIM contributors */
/* SPDX-License-Identifier: MIT */

/* RISC-V bare-metal linker script for the newlib runtime on QEMU virt.
 *
 * Counterpart to link.ld (the -nostdlib script). Differences required by
 * newlib's crt0/libc:
 *   - ENTRY is _boot (the shim), which falls into newlib _start.
 *   - __global_pointer$ defined (crt0 loads gp from it for -mcmodel=medany).
 *   - __BSS_START__/__BSS_END__ aliases: newlib crt0 memsets this range.
 *   - _end / end symbol + a heap gap: newlib sbrk grows the heap from _end.
 * Load base stays 0x80000000 (QEMU virt RAM), NOT SOFIA's 0x10000 OVPSim base.
 */
ENTRY(_boot)

MEMORY {
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 64M
}

SECTIONS {
    .text : { *(.text.boot) *(.text*) } > RAM
    .rodata : { *(.rodata*) *(.srodata*) } > RAM
    .data : { *(.data*) *(.sdata*) } > RAM

    . = ALIGN(8);
    PROVIDE(__global_pointer$ = . + 0x800);

    .bss : ALIGN(8) {
        __bss_start = .;
        __BSS_START__ = .;
        *(.bss*) *(.sbss*) *(COMMON)
        . = ALIGN(8);
        __bss_end = .;
        __BSS_END__ = .;
    } > RAM

    . = ALIGN(16);
    _end = .;
    PROVIDE(end = .);

    . += 0x100000;          /* 1 MiB heap for newlib sbrk */
    . = ALIGN(16);
    . += 0x4000;            /* 16 KiB stack */
    __stack_top = .;
}
