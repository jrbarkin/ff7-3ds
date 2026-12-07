/* ALIGNCHECK=1 builds only: the runtime half of GCC's -fsanitize=alignment (see the Makefile).
 *
 * GCC checks every typed load and store against its type's alignment and, on a miss, calls
 * __ubsan_handle_type_mismatch_v1 with a static record for that source location. There is no libubsan for
 * the 3DS, so this file is the handler: it logs each site once, as
 *   ALIGN <file>:<line>:<col> type=<type> align=<n> ptr=<address> kind=<check kind> pc=<caller>
 * and returns, so the access goes ahead as it does in a release build.
 *
 * On the 3DS's ARM11 a misaligned plain LDR/STR/LDRH/STRH works, but VLDR/VSTR, LDRD/STRD and LDM/STM raise an
 * alignment fault (a Luma "data abort" with DFSR 1). Which of the two a site compiles to is up to GCC, so
 * tools/align_report.py looks up each logged site's instructions in the release build. Azahar never faults,
 * so this log is the only way the emulator can show these. */
#ifdef FF7_3DS_ALIGNCHECK
#include "platform.h"

#include <3ds.h>
#include <stdint.h>

typedef struct {
    const char *file;
    uint32_t line;
    uint32_t column;
} AlignSrcLoc;

typedef struct {
    uint16_t kind;
    uint16_t info;
    char name[1];
} AlignTypeDesc;

typedef struct {
    AlignSrcLoc loc;
    const AlignTypeDesc *type;
    unsigned char log_alignment;
    unsigned char type_check_kind;
} AlignMismatchData;

#define ALIGN_SITES 8192

static const void *s_seen[ALIGN_SITES]; /* open addressing on the per-site record's address */
static int s_count;
static LightLock s_lock;
static int s_lockReady;

static int first_time(const void *site)
{
    uint32_t h = ((uint32_t)site >> 2) * 2654435761u;
    for (int i = 0; i < ALIGN_SITES; i++) {
        uint32_t k = (h + (uint32_t)i) & (ALIGN_SITES - 1);
        if (s_seen[k] == site)
            return 0;
        if (!s_seen[k]) {
            s_seen[k] = site;
            return 1;
        }
    }
    return 0; /* table full: stop logging */
}

static void report(AlignMismatchData *d, uintptr_t ptr, void *pc)
{
    uint32_t align = 1u << d->log_alignment;
    if (!ptr || !(ptr & (align - 1)))
        return; /* only misalignment is checked; a null pointer is not this check's business */
    if (!s_lockReady) {
        LightLock_Init(&s_lock);
        s_lockReady = 1;
    }
    LightLock_Lock(&s_lock);
    int fresh = first_time(d);
    if (fresh)
        s_count++;
    LightLock_Unlock(&s_lock);
    if (fresh)
        plat_log("ALIGN %s:%lu:%lu type=%s align=%lu ptr=%p kind=%u pc=%p (site %d)", d->loc.file ? d->loc.file : "?",
                 (unsigned long)d->loc.line, (unsigned long)d->loc.column, d->type ? d->type->name : "?",
                 (unsigned long)align, (void *)ptr, (unsigned)d->type_check_kind, pc, s_count);
}

void __ubsan_handle_type_mismatch_v1(AlignMismatchData *d, uintptr_t ptr)
{
    report(d, ptr, __builtin_return_address(0));
}

void __ubsan_handle_type_mismatch_v1_abort(AlignMismatchData *d, uintptr_t ptr)
{
    report(d, ptr, __builtin_return_address(0));
}
#endif
