/* Host test of port/3ds/acm_pool.h, the ADPCM decoder's slot rule: a stream reopened into the same handle variable
 * without a close (a looping wave track that was stopped) must not use up another slot. tools/ci_selftests.py builds
 * and runs it:
 *     cc -O2 -Wall -I port/3ds tools/acm_pool_test.c -o acm_pool_test && ./acm_pool_test
 * Prints one line per case; exits 1 if any fails. */
#include <stdio.h>

#include "acm_pool.h"

#define SLOTS 16

static const void *owner[SLOTS];
static int failures;

static int open_stream(const void *handle)
{
    int i = acm_pool_slot(owner, SLOTS, handle);
    if (i >= 0)
        owner[i] = handle;
    return i;
}

static void check(const char *name, int ok)
{
    printf("%s %s\n", ok ? "ok  " : "FAIL", name);
    failures += !ok;
}

int main(void)
{
    static int music, effect, others[SLOTS];
    int ok = 1, first = open_stream(&music);
    for (int i = 0; i < 100; i++)
        ok &= open_stream(&music) == first;
    check("reopened into one handle 100 times without a close: one slot", ok);
    check("another handle gets another slot", open_stream(&effect) >= 0 && open_stream(&effect) != first);
    int taken = 0;
    for (int i = 0; i < SLOTS; i++)
        taken += open_stream(&others[i]) >= 0;
    check("the pool holds as many handles as it has slots, then refuses", taken == SLOTS - 2);
    owner[first] = 0; /* AcmStreamClose */
    check("a closed slot is taken again", open_stream(&others[SLOTS - 1]) == first);
    return failures != 0;
}
