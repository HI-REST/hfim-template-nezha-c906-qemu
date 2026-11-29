/* SPDX-FileCopyrightText: 2026 HI-REST and the HFIM contributors */
/* SPDX-License-Identifier: MIT */

/* Minimal AArch64 startup for QEMU virt bare-metal */
.section .text.start
.global _start
_start:
    /* Enable FPU/SIMD: set CPACR_EL1.FPEN = 0b11 (bits 21:20) */
    mov x0, #(3 << 20)
    msr cpacr_el1, x0
    isb

    /* Zero BSS */
    ldr x0, =__bss_start
    ldr x1, =__bss_end
1:  cmp x0, x1
    b.hs 2f
    str xzr, [x0], #8
    b 1b
2:

    ldr x0, =__stack_top
    mov sp, x0
    bl main
3:  wfi
    b 3b
