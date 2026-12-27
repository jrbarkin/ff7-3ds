/* The few libctru names port/3ds/file_fdcache.c uses, for its host test (tools/file_text_test.c). u32 is as wide as a
 * pointer here, because the cache checks buffers by address. The test defines svcQueryMemory. */
#ifndef FF7_3DS_HOST_STUB_3DS_H
#define FF7_3DS_HOST_STUB_3DS_H

#include <stdint.h>

typedef uintptr_t u32;
typedef struct { int unused; } RecursiveLock;
#define RecursiveLock_Init(l) ((void)(l))
#define RecursiveLock_Lock(l) ((void)(l))
#define RecursiveLock_Unlock(l) ((void)(l))

typedef struct { u32 base_addr, size, perm, state; } MemInfo;
typedef struct { u32 flags; } PageInfo;
enum { MEMSTATE_FREE, MEMSTATE_RESERVED, MEMSTATE_IO, MEMSTATE_LOCKED, MEMSTATE_PRIVATE };
enum { MEMPERM_READ = 1, MEMPERM_WRITE = 2 };
#define R_FAILED(rc) ((rc) < 0)
int svcQueryMemory(MemInfo *info, PageInfo *page, u32 addr);

#endif
