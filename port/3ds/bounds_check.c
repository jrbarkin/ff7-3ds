/* BOUNDSCHECK=1 builds (-DFF7_3DS_BOUNDSCHECK, see the Makefile): the runtime half of GCC's -fsanitize=bounds, for
 * which the 3DS has no libubsan. Every array index outside the declared array is logged once per source site,
 *   BOUNDS <file>:<line>:<col> index=<i> type='<array type>'
 * and the access then runs as in the release build. The decomp declares many arrays shorter than its code uses them;
 * tools/bounds_check.py explains when that matters and reads these lines (--log).
 * The record's layout is GCC 16.1's: a source location {file, line, column}, the array's type, the index's type. A
 * TypeDescriptor is {u16 kind, u16 info, name}. */
#ifdef FF7_3DS_BOUNDSCHECK
#include "platform.h"

#include <stdint.h>

typedef struct {
    uint16_t kind, info;
    char name[1];
} TypeDescriptor;

typedef struct {
    const char *file;
    uint32_t line, column;
    const TypeDescriptor *array, *index;
} OutOfBounds;

void __ubsan_handle_out_of_bounds(OutOfBounds *site, void *index)
{
    uint32_t line = __atomic_exchange_n(&site->line, 0, __ATOMIC_RELAXED); /* 0: this site has been logged */
    if (line)
        plat_log("BOUNDS %s:%lu:%lu index=%ld type=%s", site->file, (unsigned long)line, (unsigned long)site->column,
                 (long)(intptr_t)index, site->array->name);
}
#endif
