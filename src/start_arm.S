    .syntax unified
    .arm
    .section .text
    .global _start
    .type _start, %function
_start:
    mov r0, sp
    ldr r1, [r0]
    add r2, r0, #4
    add r3, r2, r1, lsl #2
    add r3, r3, #4
    mov r0, r1
    mov r1, r2
    mov r2, r3
    bl c_main
    mov r7, #1
    svc #0
    .size _start, . - _start

    .section .note.GNU-stack,"",%progbits
