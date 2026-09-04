/**
 * Reset stub for QEMU
 */

void software_reset(void) {
    /* On QEMU, just halt */
    while(1) {
        __asm__ volatile("wfi");
    }
}
