/* x86 integer semantics for the decomp code that relies on them, as plain C (and C++98) with no undefined behaviour.
 *
 * The PC game is MSVC x86 code. Where its result depends on what x86 does with an operand C leaves undefined, the
 * 3DS build must say so explicitly, or GCC for ARM gives a different value (and SEMCHECK=1 builds log the site):
 *
 *   shift counts  x86 SHL/SAR/SHR use the count modulo 32 (the low 5 bits of CL). ARM LSL/ASR/LSR by a register use
 *                 its low byte, so a count of 32..255 gives 0 (or all sign bits) where x86 shifts by count & 31.
 *   float args    MSVC __cdecl pushes a float argument as 4 bytes in the same stack slot as an int, so the decomp
 *                 can declare one parameter `float` in one file and `int` in another. The ARM hard-float ABI passes
 *                 floats in s0..s15 and ints in r0..r3 or on the stack: every declaration must agree with the
 *                 definition (tools/proto_abi_check.py checks), and a float meant for an int slot goes as its bits.
 *
 * Use these at the site that can see an out-of-range count, with a PORT(semantics) comment saying where the count
 * comes from. tools/x86_semantics_test.py checks them and the sites that use them on the host. */
#ifndef FF7_3DS_X86_SEMANTICS_H
#define FF7_3DS_X86_SEMANTICS_H

/* `value << count` as x86 SHL computes it: the count modulo 32, the bits shifted out of 32 dropped. */
static inline int X86_Shl32(int value, int count)
{
    return (int)((unsigned int)value << (count & 31));
}

/* `value >> count` (signed) as x86 SAR computes it: the count modulo 32, the sign bit shifted in. */
static inline int X86_Sar32(int value, int count)
{
    return value >> (count & 31);
}

/* The bits of a float as an x86 caller pushes them for a 4-byte argument slot. Some decomp functions take a float
 * in an int parameter (Gfx_EmitFlatRect's depth, AnimPlacement_SetScale's scale); a caller that has a float must pass
 * these bits, not the value converted to int. */
static inline int X86_FloatBits(float value)
{
    union { float f; int i; } u;
    u.f = value;
    return u.i;
}

#endif
