// src/ff7/chocobo/chocobo_variant_table_select.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Selects one of the chocobo race lookup tables by variant value.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/types/chocobo.h"
#include "ff7/api/chocobo.h"
#include <math.h>
#include <string.h>
#include "ff7/gte.h"
extern "C" {

#pragma intrinsic(sqrt, atan2)

#pragma intrinsic(strcpy, strcat)
// clang-format off
// GLOBAL: FF7 0x00972a78
unsigned char g_ChocoboTrackTable40Variant0[240] EXE_DATA;
// GLOBAL: FF7 0x00972b68
unsigned char g_ChocoboTrackTable40Variant1[30112] EXE_DATA;
// clang-format on

/*
 * Mechanical two-way selector: returns the address of table 0 for variant of zero and table 1 otherwise.
 */
// FUNCTION: FF7 0x00771660
int __cdecl Mini_ChocoboGetSplineTableByVariant(int variant)
{
    if (variant == 0) {
        return (int)&g_ChocoboTrackTable40Variant0;
    } else {
        return (int)&g_ChocoboTrackTable40Variant1;
    }
}
} /* extern "C" */
