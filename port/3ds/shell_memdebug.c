/* Heap checker for debug builds: make MEMDEBUG=1.
 *
 * The Makefile then links with -Wl,--wrap for newlib's reentrant allocators, so every allocation
 * in the program (game, port, newlib, libctru) passes through here. Each block gets an 8-byte
 * canary after the requested size and a table entry with its size and the caller's address.
 * free/realloc check the canary and that the pointer is live; memdebug_check_all() (called by the
 * shell once per frame in MEMDEBUG builds) scans every live block. Problems are reported through
 * svcOutputDebugString, which Azahar writes to its log under Debug.Emulated, so reporting never
 * allocates. A bad free is reported and skipped so the run can continue to the next finding.
 * Addresses symbolize with: arm-none-eabi-addr2line -f -C -e build/target/ff7-3ds.elf <pc>. */
#include <3ds.h>
#include <reent.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#ifdef FF7_3DS_MEMDEBUG

void *__real__malloc_r(struct _reent *r, size_t n);
void __real__free_r(struct _reent *r, void *p);
void *__real__realloc_r(struct _reent *r, void *p, size_t n);
void *__real__calloc_r(struct _reent *r, size_t a, size_t b);
void *__real__memalign_r(struct _reent *r, size_t align, size_t n);

#define CANARY_BYTES 8
#define TABLE_BITS 18
#define TABLE_SIZE (1u << TABLE_BITS)
#define TOMB ((uintptr_t)1)

typedef struct {
    uintptr_t ptr; /* 0 empty, TOMB deleted */
    uint32_t size;
    uint32_t caller;
} Entry;

static Entry s_table[TABLE_SIZE];
/* memalign allocates a larger chunk through _malloc_r and frees the slack through _free_r; those
 * inner calls are newlib's own bookkeeping and pass straight through. */
static int s_inMemalign;
/* realloc may move a block through _malloc_r/_free_r; those nested calls are newlib bookkeeping too. */
static int s_inRealloc;
/* Set by the public malloc/free/calloc/realloc wrappers so reports name the program's call site,
 * not the newlib function that forwards to the _r variant. */
static uint32_t s_outerCaller;

static uint32_t take_caller(uint32_t inner)
{
    uint32_t c = s_outerCaller ? s_outerCaller : inner;
    s_outerCaller = 0;
    return c;
}
static RecursiveLock s_lock;
static int s_ready;
static uint32_t s_reports;
static const uint8_t k_canary[CANARY_BYTES] = {0xDE, 0xAD, 0xC0, 0xDE, 0xFE, 0xED, 0xFA, 0xCE};

static void lock(void)
{
    if (!s_ready) {
        RecursiveLock_Init(&s_lock);
        s_ready = 1;
    }
    RecursiveLock_Lock(&s_lock);
}
static void unlock(void) { RecursiveLock_Unlock(&s_lock); }

static void report(const char *fmt, ...)
{
    char buf[256];
    va_list ap;
    if (s_reports > 400)
        return;
    s_reports++;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof buf, fmt, ap); /* newlib vsnprintf into a fixed buffer: no malloc */
    va_end(ap);
    if (n > 0)
        svcOutputDebugString(buf, n < (int)sizeof buf ? n : (int)sizeof buf - 1);
}

static uint32_t slot_of(uintptr_t p) { return (uint32_t)((p >> 3) * 2654435761u) >> (32 - TABLE_BITS); }

static Entry *find(uintptr_t p)
{
    uint32_t i = slot_of(p);
    for (uint32_t k = 0; k < TABLE_SIZE; k++, i = (i + 1) & (TABLE_SIZE - 1)) {
        if (s_table[i].ptr == p)
            return &s_table[i];
        if (s_table[i].ptr == 0)
            return 0;
    }
    return 0;
}

static void insert(uintptr_t p, uint32_t size, uint32_t caller)
{
    uint32_t i = slot_of(p);
    for (uint32_t k = 0; k < TABLE_SIZE; k++, i = (i + 1) & (TABLE_SIZE - 1)) {
        if (s_table[i].ptr == 0 || s_table[i].ptr == TOMB) {
            s_table[i].ptr = p;
            s_table[i].size = size;
            s_table[i].caller = caller;
            return;
        }
    }
    report("memdebug: table full");
}

static void arm(void *p, size_t n) { memcpy((uint8_t *)p + n, k_canary, CANARY_BYTES); }

static int intact(const Entry *e) { return memcmp((const uint8_t *)e->ptr + e->size, k_canary, CANARY_BYTES) == 0; }

static void check_entry(const Entry *e, const char *when, uint32_t at)
{
    if (!intact(e))
        report("memdebug: OVERRUN past %u-byte block %p allocated by pc %08lx, found at %s (pc %08lx)",
               (unsigned)e->size, (void *)e->ptr, (unsigned long)e->caller, when, (unsigned long)at);
}

static void *track(void *p, size_t n, uint32_t caller)
{
    if (p) {
        arm(p, n);
        insert((uintptr_t)p, (uint32_t)n, caller);
    }
    return p;
}

void *__wrap__malloc_r(struct _reent *r, size_t n)
{
    uint32_t inner = (uint32_t)__builtin_return_address(0);
    lock();
    if (s_inMemalign || s_inRealloc) {
        void *q = __real__malloc_r(r, n);
        unlock();
        return q;
    }
    uint32_t caller = take_caller(inner);
    void *p = track(__real__malloc_r(r, n + CANARY_BYTES), n, caller);
    unlock();
    return p;
}

void *__wrap__calloc_r(struct _reent *r, size_t a, size_t b)
{
    uint32_t inner = (uint32_t)__builtin_return_address(0);
    size_t n = a * b;
    lock();
    uint32_t caller = take_caller(inner);
    void *p = __real__malloc_r(r, n + CANARY_BYTES);
    if (p)
        memset(p, 0, n);
    track(p, n, caller);
    unlock();
    return p;
}

void *__wrap__memalign_r(struct _reent *r, size_t align, size_t n)
{
    uint32_t inner = (uint32_t)__builtin_return_address(0);
    lock();
    uint32_t caller = take_caller(inner);
    s_inMemalign++;
    void *p = __real__memalign_r(r, align, n + CANARY_BYTES);
    s_inMemalign--;
    track(p, n, caller);
    unlock();
    return p;
}

void __wrap__free_r(struct _reent *r, void *p)
{
    uint32_t inner = (uint32_t)__builtin_return_address(0);
    if (!p)
        return;
    lock();
    if (s_inMemalign || s_inRealloc) {
        __real__free_r(r, p);
        unlock();
        return;
    }
    uint32_t caller = take_caller(inner);
    Entry *e = find((uintptr_t)p);
    if (!e) {
        report("memdebug: free of %p that is not a live block (double free or bad pointer), pc %08lx", p,
               (unsigned long)caller);
        unlock();
        return; /* skip it so the heap stays usable */
    }
    check_entry(e, "free", caller);
    e->ptr = TOMB;
    __real__free_r(r, p);
    unlock();
}

void *__wrap__realloc_r(struct _reent *r, void *p, size_t n)
{
    uint32_t inner = (uint32_t)__builtin_return_address(0);
    if (!p)
        return __wrap__malloc_r(r, n);
    lock();
    uint32_t caller = take_caller(inner);
    Entry *e = find((uintptr_t)p);
    if (!e) {
        report("memdebug: realloc of %p that is not a live block, pc %08lx", p, (unsigned long)caller);
        unlock();
        return 0;
    }
    check_entry(e, "realloc", caller);
    e->ptr = TOMB;
    s_inRealloc++;
    void *q = __real__realloc_r(r, p, n + CANARY_BYTES);
    s_inRealloc--;
    if (!q) {
        insert((uintptr_t)p, e->size, e->caller); /* old block is still valid */
        unlock();
        return 0;
    }
    track(q, n, caller);
    unlock();
    return q;
}

void *__real_malloc(size_t n);
void __real_free(void *p);
void *__real_calloc(size_t a, size_t b);
void *__real_realloc(void *p, size_t n);
void *__wrap_malloc(size_t n)
{
    lock();
    s_outerCaller = (uint32_t)__builtin_return_address(0);
    void *p = __real_malloc(n);
    unlock();
    return p;
}
void __wrap_free(void *p)
{
    lock();
    s_outerCaller = (uint32_t)__builtin_return_address(0);
    __real_free(p);
    unlock();
}
void *__wrap_calloc(size_t a, size_t b)
{
    lock();
    s_outerCaller = (uint32_t)__builtin_return_address(0);
    void *p = __real_calloc(a, b);
    unlock();
    return p;
}
void *__wrap_realloc(void *p, size_t n)
{
    lock();
    s_outerCaller = (uint32_t)__builtin_return_address(0);
    void *q = __real_realloc(p, n);
    unlock();
    return q;
}

void memdebug_check_all(void)
{
    lock();
    for (uint32_t i = 0; i < TABLE_SIZE; i++) {
        if (s_table[i].ptr > TOMB && !intact(&s_table[i])) {
            check_entry(&s_table[i], "periodic scan", 0);
            arm((void *)s_table[i].ptr, s_table[i].size); /* re-arm so each overrun is reported once */
        }
    }
    unlock();
}

#else

void memdebug_check_all(void) {}

#endif
