// src/ff7/field/src/field_model_init_tables.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Sets up the field model commands' runtime tables: marks the model light caches active
//   and copies the ROM sine/cosine, vector and index tables into their runtime copies.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/types/field.h"
#include "ff7/api/field.h"
extern "C" {

// clang-format off
/* 256 (sine, cosine) pairs of 4.12 fixed-point shorts, a step of 360/256 degrees; four
 * pairs a row. */
// GLOBAL: FF7 0x00908150
unsigned char g_FieldTrigTableRom[1024] EXE_DATA;
/* 240 unit vectors of four 4.12 fixed-point shorts (x, y, z, 0); two a row. */
// GLOBAL: FF7 0x00908550
unsigned char g_FieldUnitVectorTableRom[1920] EXE_DATA;
/* 34 rows of 7 index bytes, each row opened by 0x7E. */
// GLOBAL: FF7 0x00908cd0
unsigned char g_FieldIndexListARom[238] EXE_DATA;
/* 34 rows of 3 index bytes, each row opened by 0x7E. */
// GLOBAL: FF7 0x00908dc0
unsigned char g_FieldIndexListBRom[102] EXE_DATA;
// GLOBAL: FF7 0x00d000d0
FieldIndexListA g_FieldIndexListA = {0};
// GLOBAL: FF7 0x00d001c0
FieldUnitVectorTable g_FieldUnitVectorTable = {0};
// GLOBAL: FF7 0x00d00940
FieldTrigTable g_FieldTrigTable = {0};
// GLOBAL: FF7 0x00d00d40
FieldIndexListB g_FieldIndexListB = {0};
/* Field_ExecuteModelCommand reads two bytes per model from here, at + model * 2 + 2. */
// GLOBAL: FF7 0x00d00da8
unsigned char g_FieldModelCommandFlags[4] = {0};
unsigned char g_bssPad_00d00dac[4] = {0};
unsigned char g_bssPad_00d00db0[24] = {0};
// GLOBAL: FF7 0x00d00dc8
struct FieldRuntimeFlags g_FieldModelRuntimeFlags[15] = {0};
/* The runtime records are 16 of 0x3C bytes (0x00d00de8..0x00d011a8): the code reaches them as
 * index * 0x3C from here, over the 928 bytes of g_bssPad_00d00e08 too. */
// GLOBAL: FF7 0x00d00de8
unsigned char g_FieldModelRuntimeRecords[30] = {0};
unsigned char g_bssPad_00d00e08[928] = {0};
// clang-format on
/*
 * Marks the 18 field model light caches active and copies the ROM sine/cosine, vector and index
 * tables into their runtime copies.
 */
// FUNCTION: FF7 0x006496e0
void __cdecl Field_InitModelRuntimeTables(void)
{
    int i;

    for (i = 0; i < 18; i++) {
        g_FieldModelLightCaches[i].isActive = 1;
    }
    g_FieldTrigTable = (*(FieldTrigTable *)&g_FieldTrigTableRom);
    g_FieldUnitVectorTable = (*(FieldUnitVectorTable *)&g_FieldUnitVectorTableRom);
    g_FieldIndexListA = (*(FieldIndexListA *)&g_FieldIndexListARom);
    g_FieldIndexListB = (*(FieldIndexListB *)&g_FieldIndexListBRom);
}
} /* extern "C" */
