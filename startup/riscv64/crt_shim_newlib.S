/* SPDX-FileCopyrightText: 2026 HI-REST and the HFIM contributors */
/* SPDX-License-Identifier: MIT */

/* Pre-crt0 boot shim for the newlib runtime on QEMU virt.
 *
 * The default -nostdlib path uses start.S (FIM's own minimal startup). This
 * shim is its counterpart for build_runtime: newlib, where newlib supplies the
 * real _start (crt0): gp setup, BSS zero, __libc_init_array, main, exit.
 *
 * QEMU virt enters bare-metal with sp undefined, but newlib's crt0 reads argc
 * from 0(sp). So we set sp/argc here, then fall into newlib's _start. This is
 * the ONLY FIM-provided code in the newlib build; everything after _start is
 * the same newlib runtime SOFIA links, so the binary matches SOFIA's startup
 * (crt0 + __libc_init_array) rather than diverging via FIM's own start.S.
 */
.section .text.boot
.global _boot
_boot:
    li   t0, (3 << 13)        /* mstatus.FS = Dirty: enable FPU (rv64imafdc) */
    csrs mstatus, t0
    la   sp, __stack_top
    addi sp, sp, -16
    sd   zero, 0(sp)          /* argc = 0 for newlib crt0 (lw a0,0(sp)) */
    sd   zero, 8(sp)          /* argv = NULL */
    j    _start               /* enter newlib crt0 */
