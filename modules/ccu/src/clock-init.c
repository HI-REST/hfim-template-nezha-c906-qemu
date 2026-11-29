/* SPDX-FileCopyrightText: 2026 HI-REST and the HFIM contributors */
/* SPDX-License-Identifier: MIT */

/**
 * Clock initialization stub for QEMU
 * 
 * On real D1 hardware, this configures PLLs and clocks.
 * On QEMU virt machine, clocks are already configured - this is a no-op.
 */

#include <stdint.h>
#include "clock-init.h"

void sys_clock_init(void) {
    /* QEMU virt machine doesn't need clock initialization */
}

void clk_enable_module_uart(uintptr_t addr, uint8_t uart_num) {
    /* QEMU UART doesn't need clock gating */
    (void)addr;
    (void)uart_num;
}
