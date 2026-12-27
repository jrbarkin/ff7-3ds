// src/ff7/field/src/field_head_trig_table.cpp
// Data-only object: .data 0x00908e30..0x00909230. No code.
// A data-only member of the field library, which its neighbour field_head_mesh_commands.cpp never references:
// the field head-mesh trigonometry table.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/types/field.h"
#include "lib/types/graphics.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "lib/api/graphics.h"
#include "ff7/api/field.h"
#include "ff7/enums/field.h"
extern "C" {

// clang-format off
// GLOBAL: FF7 0x00908e30
struct FieldHeadTrigTable g_FieldHeadTrigTable EXE_DATA;
// clang-format on

} /* extern "C" */
