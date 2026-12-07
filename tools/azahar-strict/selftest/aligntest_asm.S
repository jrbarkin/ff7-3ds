    .arm
    .text
    .align 2
.macro CASE name, body:vararg
    .global fn_\name
    .type fn_\name, %function
fn_\name:
    push {r4, r5, lr}
    .global ALIGNTEST_\name
ALIGNTEST_\name:
    \body
    pop {r4, r5, pc}
.endm
    CASE ldr,    ldr r2, [r0]
    CASE str,    str r2, [r0]
    CASE ldrh,   ldrh r2, [r0]
    CASE strh,   strh r2, [r0]
    CASE ldrsh,  ldrsh r2, [r0]
    CASE ldrd,   ldrd r2, r3, [r0]
    CASE strd,   strd r2, r3, [r0]
    CASE ldm,    ldm r0, {r4, r5}
    CASE stm,    stm r0, {r4, r5}
    CASE vldr_s, vldr s0, [r0]
    CASE vstr_s, vstr s0, [r0]
    CASE vldr_d, vldr d0, [r0]
    CASE vstr_d, vstr d0, [r0]
    CASE vldm,   vldmia r0, {s0, s1}
    CASE vstm,   vstmia r0, {s0, s1}
    CASE ldrex,  ldrex r2, [r0]
    CASE strex,  strex r1, r2, [r0]
    CASE ldrexd, ldrexd r2, r3, [r0]
    CASE strexd, strexd r1, r2, r3, [r0]
    CASE ldrexh, ldrexh r2, [r0]
