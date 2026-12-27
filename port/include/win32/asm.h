/* Win32/DirectX/CRT types and constants needed only by the "asm" area. Owned by that area. */
#pragma once

/* Helpers that stand in for x87 instructions the decomp used through inline assembly. */

/* x87 FIST/FISTP with the default control word: round to nearest-even; out-of-range or NaN gives
 * the "integer indefinite" value 0x80000000 (ARM's own conversion would saturate instead).
 * Adding and subtracting 1.5 * 2^52 rounds a double to nearest-even without a libm call. */
static inline int Fistp(double v)
{
    if (!(v > -2147483648.5 && v < 2147483647.5)) {
        return (int)0x80000000;
    }
    double r = v + 6755399441055744.0;
    r = r - 6755399441055744.0;
    return (int)r;
}
