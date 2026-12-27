// src/lib/src/graphics/graphics_blend_record_lookup.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Searches the driver's blend-mode record tables for the entry that matches a capability
//   word or a blend mode, which resolves the Direct3D blend settings.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/types/graphics.h"
#include "lib/api/graphics.h"
#include "lib/crt.h"
#include "lib/codegen.h"
extern "C" {

// clang-format off
// clang-format on


// GLOBAL: FF7 0x009196c8
unsigned char g_GfxDefaultBlendRecords[264] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x009197d0
int g_BlendRecordCounts[6] EXE_DATA;
// Each entry points at the blend records for that blend mode (0 for modes without any).
// GLOBAL: FF7 0x009197e8
void * g_BlendRecordTables[6] = {(void *)g_GfxDefaultBlendRecords, (void *)(g_GfxDefaultBlendRecords + 0x48), (void *)(g_GfxDefaultBlendRecords + 0xb8), (void *)(g_GfxDefaultBlendRecords + 0xe0), 0, 0};
// clang-format on


/*
 * Walks count blend records starting at first and returns the first one the driver's capability
 * words allow, or null.
 */
// FUNCTION: FF7 0x006b76f0
void *__cdecl Gfx_FindSupportedBlendRecord(int count, GfxBlendRecord *first, GfxBlendCaps *caps)
{
    GfxBlendRecord *rec;
    int found;
    int n;

    found = 0;
    rec = first;
    for (n = 0; n < count; n++) {
        if ((rec->maskA & caps->maskA) != 0 && (rec->maskB & caps->maskB) != 0) {
            if (rec->enabled != 0) {
                if ((caps->flags & 4) != 0) {
                    found = 1;
                    break;
                }
            } else {
                if ((caps->flags & 1) != 0) {
                    found = 1;
                    break;
                }
            }
        }
        rec++;
    }
    if (found == 0) {
        rec = 0;
    }
    return (void *)rec;
}

/*
 * Looks up the record count and the record array for a blend mode in g_BlendRecordCounts and
 * g_BlendRecordTables, and asks Gfx_FindSupportedBlendRecord for the first record the driver
 * allows. Returns null for modes without records.
 */
// FUNCTION: FF7 0x006b779f
void *__cdecl Gfx_FindBlendModeRecordD3D(int mode, GfxBlendCaps *caps)
{
    void *hit;
    void *list;
    int count;

    hit = 0;
    count = g_BlendRecordCounts[mode];
    list = g_BlendRecordTables[mode];
    if (list != 0) {
        hit = Gfx_FindSupportedBlendRecord(count, (GfxBlendRecord *)list, caps);
    }
    return hit;
}
} /* extern "C" */
