/* The libctru names port/3ds/fs_handles.c uses, for its host test (tools/fs_handles_test.c). LightLock is a spin lock
 * with libctru's values: 1 is unlocked, TryLock returns 0 when it got the lock. */
#ifndef FF7_3DS_HOST_STUB_FS_3DS_H
#define FF7_3DS_HOST_STUB_FS_3DS_H

#include <sched.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int64_t s64;
typedef int32_t Result;
typedef u32 Handle;
typedef u64 FS_Archive;
typedef enum { PATH_EMPTY = 1, PATH_BINARY, PATH_ASCII, PATH_UTF16 } FS_PathType;
typedef struct {
    FS_PathType type;
    u32 size;
    const void *data;
} FS_Path;
#define FS_OPEN_READ 1
#define FS_OPEN_WRITE 2
#define FS_OPEN_CREATE 4
#define R_FAILED(rc) ((rc) < 0)
#define R_SUCCEEDED(rc) ((rc) >= 0)
#define R_SUMMARY(rc) (((rc) >> 21) & 0x3F)
#define RS_OUTOFRESOURCE 3
#define RS_NOTFOUND 4

void svcSleepThread(s64 ns); /* the test counts the time, it does not pass */

typedef volatile int32_t LightLock;
static inline void LightLock_Init(LightLock *l)
{
    __atomic_store_n(l, 1, __ATOMIC_SEQ_CST);
}
static inline int LightLock_TryLock(LightLock *l)
{
    return __atomic_exchange_n(l, 0, __ATOMIC_SEQ_CST) != 1;
}
static inline void LightLock_Lock(LightLock *l)
{
    while (LightLock_TryLock(l))
        sched_yield();
}
static inline void LightLock_Unlock(LightLock *l)
{
    __atomic_store_n(l, 1, __ATOMIC_SEQ_CST);
}

#endif
