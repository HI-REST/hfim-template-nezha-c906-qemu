/* SPDX-FileCopyrightText: 2026 HI-REST and the HFIM contributors */
/* SPDX-License-Identifier: MIT */

/**
 * Reset stub for QEMU
 */

void software_reset(void) {
    /* On QEMU, just halt */
    while(1) {
        __asm__ volatile("wfi");
    }
}
