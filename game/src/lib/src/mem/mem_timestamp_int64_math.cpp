// src/lib/src/mem/mem_timestamp_int64_math.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: 64-bit arithmetic on split dword values, the timestamp counter read, and the timestamp
//   frequency calibration.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/types/mem.h"
#include <string.h>
#include "lib/api/mem.h"
#include <3ds.h>
#include "platform.h"
extern "C" {


/*
 * Reads the CPU timestamp counter (RDTSC, emitted as raw bytes) into value.
 */
// FUNCTION: FF7 0x00660370
void __cdecl ReadTimestampCounter(Timestamp64 *value)
{
    /* The ARM11 has no RDTSC. The 3DS system tick (SYSCLOCK_ARM11, 268,111,856 Hz) stands in for it:
     * its rate matches the Pentium II-class TSC the game was tuned on, so the cycle-count constants
     * baked into the frame limiters (10000, 274088.3, 358484.5, ...) keep their retail-sized meaning. */
    unsigned long long now = svcGetSystemTick();
    value->lo = (unsigned int)now;
    value->hi = (int)(now >> 32);
}

/*
 * Adds addend into accumulator as a 64-bit sum: lo first, then hi with carry.
 */
// FUNCTION: FF7 0x00660385
void __cdecl Add64(Timestamp64 *addend, Timestamp64 *accumulator)
{
    unsigned long long a = ((unsigned long long)(unsigned int)addend->hi << 32) | addend->lo;
    unsigned long long b = ((unsigned long long)(unsigned int)accumulator->hi << 32) | accumulator->lo;
    b += a;
    accumulator->lo = (unsigned int)b;
    accumulator->hi = (int)(b >> 32);
}

/*
 * Subtracts right from left as 64-bit values and stores the difference in result.
 */
// FUNCTION: FF7 0x006603a0
void __cdecl Sub64(Timestamp64 *left, Timestamp64 *right, Timestamp64 *result)
{
    unsigned long long a = ((unsigned long long)(unsigned int)left->hi << 32) | left->lo;
    unsigned long long b = ((unsigned long long)(unsigned int)right->hi << 32) | right->lo;
    a -= b;
    result->lo = (unsigned int)a;
    result->hi = (int)(a >> 32);
}

/*
 * Orders two 64-bit keys: by the signed hi first, then by the unsigned lo. Returns 1, 0 or -1
 * in the strcmp convention.
 */
// FUNCTION: FF7 0x006603c3
int __cdecl Compare64(Timestamp64 *keyA, Timestamp64 *keyB)
{
    int result;

    if (keyA->hi == keyB->hi) {
        if (keyA->lo == keyB->lo) {
            result = 0;
        } else if (keyA->lo > keyB->lo) {
            result = 1;
        } else {
            result = 0xFFFFFFFF;
        }
    } else if (keyA->hi > keyB->hi) {
        result = 1;
    } else {
        result = 0xFFFFFFFF;
    }
    return result;
}

/*
 * Returns the signed high dword times 4294967296.0 plus the unsigned low dword as a double.
 */
// FUNCTION: FF7 0x0066042d
double __cdecl CombineSplitValueToFloat(Timestamp64 *value)
{
    return value->hi * 4294967296.0 + value->lo;
}

/*
 * Stores value/4294967296.0 converted to int in parts->hi, then stores the residual after
 * subtracting that high contribution converted to int in parts->lo.
 */
// FUNCTION: FF7 0x00660457
void __cdecl SplitFloatToSplitValue(double value, Timestamp64 *parts)
{
    parts->hi = (int)(value / 4294967296.0);
    parts->lo = (int)(value - (double)parts->hi * 4294967296.0);
}

/*
 * Waits until timeGetTime is sufficiently far from wrap, waits for a tick change, reads a
 * timestamp, busy-waits until more than 1000 milliseconds have elapsed, reads a second timestamp,
 * writes their two-dword difference through result and returns its double conversion. It returns
 * the measured count, not a count divided by actual elapsed time.
 */
// FUNCTION: FF7 0x00660489
double __cdecl Timer_CalibrateTscFrequency(Timestamp64 *result)
{
    /* ReadTimestampCounter reads the system tick, whose frequency is the fixed SYSCLOCK_ARM11, so the
     * one-second measurement the PC did is not needed. */
    result->lo = SYSCLOCK_ARM11;
    result->hi = 0;
    return CombineSplitValueToFloat(result);
}
} /* extern "C" */
