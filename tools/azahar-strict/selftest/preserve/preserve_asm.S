@ Register/flag preservation test for the ALIGNFAULT far path (strict Azahar build).
@ void fn_preserve(void *addr /*r0*/, u32 *after /*r1*/)
@ Loads known values into r2,r3,r6-r12,lr, d0-d15 and NZCV, runs ONE ldm from addr (misaligned ->
@ the JIT's alignment check calls out to Azahar), then dumps r1-r12, lr, d0-d15 and APSR to after[].
@ The C side checks that everything except r4/r5 (the ldm destinations) kept its value and that
@ r4/r5 hold the bytes at addr. Whole body is one basic block, so the JIT keeps values in host
@ registers across the call-out.
    .arm
    .text
    .align 2
    .global fn_preserve
    .type fn_preserve, %function
fn_preserve:
    push {r4-r11, lr}
    vpush {d8-d15}
    push {r1}
    mov r1, r0
.irp n, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15
    ldr r2, =(0xD0000A0B + (\n << 20))
    ldr r3, =(0xE0000C0D + (\n << 20))
    vmov d\n, r2, r3
.endr
    ldr r2, =0x22222222
    ldr r3, =0x33333333
    ldr r6, =0x66666666
    ldr r7, =0x77777777
    ldr r8, =0x88888888
    ldr r9, =0x99999999
    ldr r10, =0xAAAAAAAA
    ldr r11, =0xBBBBBBBB
    ldr r12, =0xCCCCCCCC
    ldr lr, =0xEEEEEEEE
    msr APSR_nzcvq, #0x90000000
    .global PRESERVE_ldm
PRESERVE_ldm:
    ldm r1, {r4, r5}
    mrs r0, APSR
    push {r0}
    ldr r0, [sp, #4]          @ after[]
    stmia r0!, {r1-r12, lr}   @ 13 words
    vstmia r0!, {d0-d15}      @ 32 words
    pop {r1}
    str r1, [r0]              @ APSR
    add sp, sp, #4
    vpop {d8-d15}
    pop {r4-r11, pc}
    .ltorg

@ void fn_flush(void *addr): one more misaligned ldm at its own PC; its ALIGNFAULT line is logged at
@ Error level, which makes Azahar flush the log file (Debug lines before it are otherwise buffered).
    .global fn_flush
    .type fn_flush, %function
fn_flush:
    push {r4, r5, lr}
    .global PRESERVE_flush
PRESERVE_flush:
    ldm r0, {r4, r5}
    pop {r4, r5, pc}
