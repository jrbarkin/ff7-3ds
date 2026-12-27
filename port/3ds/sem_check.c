/* Detectors for silent x86-vs-ARM semantic differences.
 *
 * 1. SEMCHECK=1 builds (-DFF7_3DS_SEMCHECK, see the Makefile): the runtime half of GCC's
 *    -fsanitize=float-cast-overflow,shift-exponent,integer-divide-by-zero. There is no libubsan for the 3DS, so
 *    this file holds the handlers. Each source site is logged once, as one line in ff7.log:
 *      SEMCHECK float-cast-overflow <file>:<line>:<col> value=<v> from='<type>' to='<type>' pc=<caller>
 *      SEMCHECK shift-exponent <file>:<line>:<col> lhs=<v> rhs=<v> type='<lhs type>' pc=<caller>
 *      SEMCHECK divide-by-zero <file>:<line>:<col> lhs=<v> rhs=0 type='<type>' pc=<caller>
 *    and the code carries on exactly as the release build does (no check, no trap).
 *    Why these three: the PC build's x86 code and ARM disagree silently on them. MSVC's float-to-int goes
 *    through _ftol (a 64-bit fistp, so an out-of-range value wraps modulo 2^32) while ARM VFP saturates, and
 *    an unsigned conversion of a negative float gives 0 on ARM. x86 masks a variable shift count to 5 bits,
 *    ARM uses the low 8 bits of the register (a count of 32..255 gives 0). Division by zero traps on x86 and
 *    returns a saturated value on ARM.
 *    Handler data layouts, checked against GCC 16.1 output (arm-none-eabi-gcc -S): every record starts with a
 *    SourceLocation {file, line, column}, then the types. A TypeDescriptor is {u16 kind, u16 info, name...};
 *    kind 0 is an integer (info = log2(bits) << 1 | signed), kind 1 a float (info = bits). A value of at most
 *    32 bits arrives in the argument register itself (a float as its bits); a 64-bit value arrives as a pointer.
 *
 * 2. DIV0, in ALL builds: __aeabi_idiv0 and __aeabi_ldiv0 override libgcc's weak versions. libgcc's division
 *    routines (_divsi3, _modsi3, _udivsi3, _umodsi3, _aeabi_ldivmod, _aeabi_uldivmod) load the saturated
 *    result into r0 (r0:r1) and tail-jump (a plain "b", so lr is still the caller's return address) to
 *    __aeabi_idiv0, which is a single "bx lr" (disassembly of libgcc.a(_dvmd_tls.o)). Ours saves every
 *    register a division routine can hand back (r0-r3), logs "DIV0 pc=<caller>" once per caller, restores them
 *    and returns with "bx lr": the same result in the same registers, so behaviour is unchanged. */
#include "platform.h"

#include <3ds.h>
#include <stdint.h>
#include <string.h>

#define SEM_SITES 4096 /* open addressing on the address of a per-site record or a caller pc */

static uint32_t s_div0Seen[SEM_SITES];
static LightLock s_lock;
static int s_lockReady;

static int first_time(uint32_t *table, uint32_t key)
{
    int fresh = 0;
    uint32_t h = (key >> 2) * 2654435761u;
    if (!s_lockReady) { /* the first report of a run is not racing another thread in practice */
        LightLock_Init(&s_lock);
        s_lockReady = 1;
    }
    LightLock_Lock(&s_lock);
    for (int i = 0; i < SEM_SITES; i++) {
        uint32_t k = (h + (uint32_t)i) & (SEM_SITES - 1);
        if (table[k] == key)
            break;
        if (!table[k]) {
            table[k] = key;
            fresh = 1;
            break;
        }
    }
    LightLock_Unlock(&s_lock);
    return fresh;
}

#define NOSAN __attribute__((no_sanitize("float-cast-overflow", "shift-exponent", "integer-divide-by-zero")))

NOSAN void ff7_sem_div0_log(uint32_t caller)
{
    if (caller && first_time(s_div0Seen, caller))
        plat_log("DIV0 pc=0x%08lx", (unsigned long)caller);
}

/* Must return with every register a division routine produces unchanged: r0-r3 (r0 alone for 32-bit, r0:r1
 * for the quotient and r2:r3 for the remainder of the 64-bit ones). Saves them and ip, keeps sp 8-aligned for
 * the C call, and finishes with the same "bx lr" as libgcc's. */
__asm__(".text\n"
        ".arm\n"
        ".global __aeabi_idiv0\n"
        ".global __aeabi_ldiv0\n"
        ".type __aeabi_idiv0, %function\n"
        ".type __aeabi_ldiv0, %function\n"
        "__aeabi_idiv0:\n"
        "__aeabi_ldiv0:\n"
        "    push {r0-r5, ip, lr}\n"
        "    mov r4, sp\n"
        "    bic sp, sp, #7\n"
        "    mov r0, lr\n"
        "    bl ff7_sem_div0_log\n"
        "    mov sp, r4\n"
        "    pop {r0-r5, ip, lr}\n"
        "    bx lr\n"
        ".size __aeabi_idiv0, .-__aeabi_idiv0\n");

#ifdef FF7_3DS_SEMCHECK
/* The Makefile passes -fsanitize-recover, so GCC calls the plain handlers and the code goes on. The _abort ones
 * (GCC declares them noreturn) log and then trap; nothing calls them in this build. */
typedef struct {
    const char *file;
    uint32_t line;
    uint32_t column;
} SemSrcLoc;

typedef struct {
    uint16_t kind; /* 0 integer, 1 float */
    uint16_t info;
    char name[1];
} SemTypeDesc;

typedef struct {
    SemSrcLoc loc;
    const SemTypeDesc *from, *to;
} SemFloatCastData;

typedef struct {
    SemSrcLoc loc;
    const SemTypeDesc *lhs, *rhs;
} SemShiftData;

typedef struct {
    SemSrcLoc loc;
    const SemTypeDesc *type;
} SemOverflowData;

#define SEM_TYPE_BITS(t) ((t)->kind == 1 ? (t)->info : 1u << ((t)->info >> 1))

static uint32_t s_seen[SEM_SITES];

static int type_bits(const SemTypeDesc *t)
{
    return t ? (int)SEM_TYPE_BITS(t) : 32;
}

/* One integer operand as a 64-bit value: a value of 32 bits or fewer is the register, sign-extended when the
 * type is signed; a wider one is passed by address. */
NOSAN static int64_t int_value(const SemTypeDesc *t, uintptr_t v)
{
    int bits = type_bits(t);
    int isSigned = t && (t->info & 1);
    if (bits > 32) {
        int64_t r;
        memcpy(&r, (const void *)v, sizeof r);
        return r;
    }
    if (bits < 32) {
        uint32_t m = (1u << bits) - 1;
        uint32_t u = (uint32_t)v & m;
        if (isSigned && (u & (1u << (bits - 1))))
            u |= ~m;
        return isSigned ? (int64_t)(int32_t)u : (int64_t)u;
    }
    return isSigned ? (int64_t)(int32_t)v : (int64_t)(uint32_t)v;
}

NOSAN static double float_value(const SemTypeDesc *t, uintptr_t v)
{
    if (type_bits(t) == 32) {
        float f;
        uint32_t u = (uint32_t)v;
        memcpy(&f, &u, sizeof f);
        return f;
    }
    double d;
    memcpy(&d, (const void *)v, sizeof d); /* a double (or wider) comes by address */
    return d;
}

static const char *tname(const SemTypeDesc *t)
{
    return t ? t->name : "?";
}

NOSAN static int fresh_site(const void *data)
{
    return first_time(s_seen, (uint32_t)data);
}

NOSAN static void float_cast(SemFloatCastData *d, uintptr_t from, void *pc)
{
    if (!fresh_site(d))
        return;
    plat_log("SEMCHECK float-cast-overflow %s:%lu:%lu value=%.9g from=%s to=%s pc=%p", d->loc.file ? d->loc.file : "?",
             (unsigned long)d->loc.line, (unsigned long)d->loc.column, float_value(d->from, from), tname(d->from),
             tname(d->to), pc);
}

NOSAN static void shift(SemShiftData *d, uintptr_t lhs, uintptr_t rhs, void *pc)
{
    if (!fresh_site(d))
        return;
    plat_log("SEMCHECK shift-exponent %s:%lu:%lu lhs=%lld rhs=%lld type=%s pc=%p", d->loc.file ? d->loc.file : "?",
             (unsigned long)d->loc.line, (unsigned long)d->loc.column, (long long)int_value(d->lhs, lhs),
             (long long)int_value(d->rhs, rhs), tname(d->lhs), pc);
}

NOSAN static void divrem(SemOverflowData *d, uintptr_t lhs, uintptr_t rhs, void *pc)
{
    if (!fresh_site(d))
        return;
    int64_t r = int_value(d->type, rhs);
    plat_log("SEMCHECK %s %s:%lu:%lu lhs=%lld rhs=%lld type=%s pc=%p", r == 0 ? "divide-by-zero" : "division-overflow",
             d->loc.file ? d->loc.file : "?", (unsigned long)d->loc.line, (unsigned long)d->loc.column,
             (long long)int_value(d->type, lhs), (long long)r, tname(d->type), pc);
}

NOSAN void __ubsan_handle_float_cast_overflow(void *d, void *from)
{
    float_cast((SemFloatCastData *)d, (uintptr_t)from, __builtin_return_address(0));
}

NOSAN void __ubsan_handle_float_cast_overflow_abort(void *d, void *from)
{
    float_cast((SemFloatCastData *)d, (uintptr_t)from, __builtin_return_address(0));
    __builtin_trap();
}

NOSAN void __ubsan_handle_shift_out_of_bounds(void *d, void *lhs, void *rhs)
{
    shift((SemShiftData *)d, (uintptr_t)lhs, (uintptr_t)rhs, __builtin_return_address(0));
}

NOSAN void __ubsan_handle_shift_out_of_bounds_abort(void *d, void *lhs, void *rhs)
{
    shift((SemShiftData *)d, (uintptr_t)lhs, (uintptr_t)rhs, __builtin_return_address(0));
    __builtin_trap();
}

NOSAN void __ubsan_handle_divrem_overflow(void *d, void *lhs, void *rhs)
{
    divrem((SemOverflowData *)d, (uintptr_t)lhs, (uintptr_t)rhs, __builtin_return_address(0));
}

NOSAN void __ubsan_handle_divrem_overflow_abort(void *d, void *lhs, void *rhs)
{
    divrem((SemOverflowData *)d, (uintptr_t)lhs, (uintptr_t)rhs, __builtin_return_address(0));
    __builtin_trap();
}
#endif
