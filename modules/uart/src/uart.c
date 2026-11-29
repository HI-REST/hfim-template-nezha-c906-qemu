/* SPDX-FileCopyrightText: 2026 HI-REST and the HFIM contributors */
/* SPDX-License-Identifier: MIT */

/**
 * UART driver for QEMU virt machine (16550 compatible)
 * 
 * This is a simplified UART driver for QEMU simulation.
 * It uses the standard 16550 UART at 0x10000000.
 */

#include "uart.h"

struct uart_control *uart0_ctl;

/* 16550 UART registers for virt machine */
#define UART_RBR  0x00  /* Receive Buffer Register */
#define UART_THR  0x00  /* Transmit Holding Register */
#define UART_IER  0x01  /* Interrupt Enable Register */
#define UART_FCR  0x02  /* FIFO Control Register */
#define UART_LCR  0x03  /* Line Control Register */
#define UART_MCR  0x04  /* Modem Control Register */
#define UART_LSR  0x05  /* Line Status Register */
#define UART_MSR  0x06  /* Modem Status Register */

/* LSR bits */
#define LSR_DR    0x01  /* Data Ready */
#define LSR_THRE  0x20  /* Transmit Holding Register Empty */

struct uart_control *uart_init(int port, int set_gpio) {
    (void)set_gpio;  /* GPIO not needed for QEMU virt */
    
    volatile uint8_t *base = (volatile uint8_t *)(UART0_BASE + port * 0x100);
    
    /* For QEMU virt, the UART is already configured and ready to use */
    /* Just enable FIFO */
    base[UART_FCR] = 0x07;  /* Enable FIFO, clear TX/RX */
    
    /* Set 8N1 */
    base[UART_LCR] = 0x03;  /* 8 data bits, 1 stop bit, no parity */
    
    /* Enable DTR and RTS */
    base[UART_MCR] = 0x03;
    
    struct uart_control *ctl = (struct uart_control *)base;
    if (port == 0) {
        uart0_ctl = ctl;
    }
    return ctl;
}

void uart_putc(struct uart_control *ctl, char c) {
    volatile uint8_t *base = (volatile uint8_t *)ctl;
    
    /* Wait for transmit holding register to be empty */
    while ((base[UART_LSR] & LSR_THRE) == 0) {}
    
    base[UART_THR] = c;
}

char uart_getc(struct uart_control *ctl) {
    volatile uint8_t *base = (volatile uint8_t *)ctl;
    
    /* Wait for data ready */
    while ((base[UART_LSR] & LSR_DR) == 0) {}
    
    return base[UART_RBR];
}

int uart_has_data(struct uart_control *ctl) {
    volatile uint8_t *base = (volatile uint8_t *)ctl;
    return (base[UART_LSR] & LSR_DR) != 0;
}

/* Stub functions for compatibility - not used in QEMU */
void uart_clock_init(int port) { (void)port; }
void uart_set_gpio(int port) { (void)port; }
void uart_set_gpio_input(int port) { (void)port; }
void uart_interrupt_enable_set(struct uart_control *ctl, uint32_t val) { 
    volatile uint8_t *base = (volatile uint8_t *)ctl;
    base[UART_IER] = val & 0xFF;
}
uint32_t uart_interrupt_enable_get(struct uart_control *ctl) {
    volatile uint8_t *base = (volatile uint8_t *)ctl;
    return base[UART_IER];
}
void uart_get_interrupt_identity(struct uart_control *ctl, int *fifo_enabled, enum uart_interrupt_id *interrupt_id) {
    (void)ctl; (void)fifo_enabled; (void)interrupt_id;
}
