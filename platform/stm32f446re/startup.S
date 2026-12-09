/* SPDX-License-Identifier: MIT */
.syntax unified
.cpu cortex-m4
.thumb

.section .text.Reset_Handler,"ax",%progbits
.global Reset_Handler
.type Reset_Handler, %function
.thumb_func
Reset_Handler:
    cpsid i

    /* Install the flash vector table explicitly before interrupts are enabled. */
    ldr r0, =0xE000ED08  /* SCB VTOR */
    ldr r1, =vector_table
    str r1, [r0]
    dsb
    isb

    ldr r0, =__data_load
    ldr r1, =__data_start
    ldr r2, =__data_end
.Lcopy_data:
    cmp r1, r2
    bhs .Lstart_bss
    ldr r3, [r0], #4
    str r3, [r1], #4
    b .Lcopy_data

.Lstart_bss:
    ldr r1, =__bss_start
    ldr r2, =__bss_end
    movs r3, #0
.Lzero_bss:
    cmp r1, r2
    bhs .Lstart_main
    str r3, [r1], #4
    b .Lzero_bss

.Lstart_main:
    cpsie i
    bl main
    b Default_Handler
.size Reset_Handler, . - Reset_Handler

.section .text.Default_Handler,"ax",%progbits
.global Default_Handler
.type Default_Handler, %function
.thumb_func
Default_Handler:
    b Default_Handler
.size Default_Handler, . - Default_Handler

.macro vector handler
    .weak \handler
    .thumb_set \handler, Default_Handler
    .word \handler
.endm

.section .isr_vector,"a",%progbits
.balign 512
.global vector_table
.type vector_table, %object
vector_table:
    .word __stack_top
    .word Reset_Handler
#include "interrupt_vectors.inc"
.size vector_table, . - vector_table
