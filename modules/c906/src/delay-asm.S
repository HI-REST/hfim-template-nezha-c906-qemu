/* SPDX-FileCopyrightText: 2026 HI-REST and the HFIM contributors */
/* SPDX-License-Identifier: MIT */


.global get_arch_counter_asm 
get_arch_counter_asm: 
    csrr a0, time 
    ret 



