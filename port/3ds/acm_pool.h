/* Which slot of the ADPCM decoder pool (game/src/lib/src/sound/acm.cpp) a new conversion stream takes.
 *
 * PORT(sound): the decomp stops a looping wave track or effect without closing its conversion stream. Windows
 * absorbs that; a fixed pool fills up, and then no wave track and no ADPCM effect can be decoded. A stream's handle
 * lives in one variable (the stream record's), so opening into a variable that still holds a slot means the old
 * stream is dead, and the new one takes its slot. tools/acm_pool_test.c checks it on the host. */
#ifndef FF7_3DS_ACM_POOL_H
#define FF7_3DS_ACM_POOL_H

/* owner[i] is the handle variable slot i was opened into, 0 for a free slot. Returns the slot for `want`, or -1. */
static inline int acm_pool_slot(const void *const *owner, int count, const void *want)
{
    int unused = -1;
    for (int i = 0; i < count; i++) {
        if (owner[i] == want)
            return i;
        if (!owner[i] && unused < 0)
            unused = i;
    }
    return unused;
}

#endif
