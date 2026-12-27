// src/lib/src/mem/mem_fill_copy_routines.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Memory fill and copy routines: byte, word, dword and RGB fills and copies with aligned
//   fast paths and 2D row variants, plus small value-replication helpers.
//   Bodies preserve retail's inline x86 string/register sequences.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include <string.h>
#include "lib/crt.h"
#include "lib/api/mem.h"
extern "C" {

#pragma data_seg(".u69str")
#pragma data_seg(".u69ptr")
#pragma data_seg()

/*
 * Fills a destination memory buffer with a repeated byte value.
 */
// FUNCTION: FF7 0x0069bc10
void __cdecl Mem_FillBytes(int value, int byteCount, int dst)
{
    if (byteCount > 0) {
        memset((void *)dst, (unsigned char)value, (unsigned int)byteCount);
    }
}

/*
 * Fills memory with a repeated 16-bit word value using aligned DWORD stores.
 */
// FUNCTION: FF7 0x0069bc2f
int __cdecl Mem_FillWordsFast(int value, int count, int destination)
{
    /* retail fills count>>1 words (count is a byte count) and returns the end pointer */
    unsigned int n = (count > 0) ? ((unsigned int)count >> 1) : 0;
    unsigned char *d = (unsigned char *)destination;
    unsigned short w = (unsigned short)value;
    unsigned int i;
    for (i = 0; i < n; i++) {
        memcpy(d + i * 2, &w, 2);
    }
    return (int)(d + n * 2);
}

/*
 * Fills memory with a repeated byte value using aligned DWORD stores.
 */
// FUNCTION: FF7 0x0069bc84
int __cdecl Mem_FillBytesFast(int value, int count, int destination)
{
    unsigned char *d = (unsigned char *)destination;
    if (count > 0) {
        memset(d, (unsigned char)value, (unsigned int)count);
        d += count;
    }
    return (int)d;
}

/*
 * Stores repeated 24-bit RGB triplets into a destination buffer.
 */
// FUNCTION: FF7 0x0069bcc7
unsigned char *__cdecl Mem_FillRgbTriplets(unsigned char r, unsigned char g, unsigned char b, int count, unsigned char *destination)
{
    unsigned char *d = destination;
    while (count > 0) {
        d[0] = r;
        d[1] = g;
        d[2] = b;
        d += 3;
        count--;
    }
    return d;
}

/*
 * Fills destination memory with a 32-bit DWORD value over a byte length.
 */
// FUNCTION: FF7 0x0069bcf8
void __cdecl Mem_FillDwordsByByteCount(int value, int byteCount, int dst)
{
    unsigned int n = (unsigned int)byteCount >> 2;
    unsigned char *d = (unsigned char *)dst;
    unsigned int i;
    for (i = 0; i < n; i++) {
        memcpy(d + i * 4, &value, 4);
    }
}

/*
 * Copies memory using aligned DWORD transfers when size exceeds threshold.
 */
// FUNCTION: FF7 0x0069bd1a
void __cdecl Mem_CopyBytesFast(int count, void *dst, const void *src)
{
    if (count > 0) {
        memmove(dst, src, (unsigned int)count);
    }
}

/*
 * Copies memory in 16-bit word increments with alignment handling.
 */
// FUNCTION: FF7 0x0069bd57
void __cdecl Mem_CopyWordsAlignedByByteCount(int byteCount, void *destination, void *source)
{
    if (byteCount > 0) {
        memmove(destination, source, (unsigned int)byteCount & ~1u); /* whole words only */
    }
}

/*
 * Copies memory in 32-bit DWORD increments for a given byte count.
 */
// FUNCTION: FF7 0x0069bd93
void __cdecl Mem_CopyDwordsByByteCount(int byteCount, void *destination, void *source)
{
    memmove(destination, source, ((unsigned int)byteCount >> 2) * 4);
}

/*
 * Copies a specified count of 32-bit DWORDs from source to destination.
 */
// FUNCTION: FF7 0x0069bdac
void __cdecl Mem_CopyDwords(int dwordCount, void *destination, void *source)
{
    if (dwordCount > 0) {
        memmove(destination, source, (unsigned int)dwordCount * 4);
    }
}

/*
 * Fills 2D byte rows with a repeated byte value using row stride.
 */
// FUNCTION: FF7 0x0069bdc2
void *__cdecl Mem_FillByteRows(int value, int width, int rows, int stride, void *destination)
{
    unsigned char *d = (unsigned char *)destination;
    while (rows-- > 0) {
        if (width > 0) {
            memset(d, (unsigned char)value, (unsigned int)width);
        }
        d += width + stride;
    }
    return d;
}

/*
 * Fills 2D word rows with a repeated 16-bit word value using row stride.
 */
// FUNCTION: FF7 0x0069bdee
void *__cdecl Mem_FillWordRows(int value, int width, int rows, int stride, void *destination)
{
    unsigned char *d = (unsigned char *)destination;
    unsigned int n = (unsigned int)width >> 1;
    unsigned short w = (unsigned short)value;
    unsigned int i;
    while (rows-- > 0) {
        for (i = 0; i < n; i++) {
            memcpy(d + i * 2, &w, 2);
        }
        d += n * 2 + stride;
    }
    return d;
}

/*
 * Fills 2D RGB image rows with 24-bit color triplets using row stride.
 */
// FUNCTION: FF7 0x0069be1d
int __cdecl Mem_FillRgbRows(int red, int green, int blue, int width, int height, int stride, int destination)
{
    unsigned char *d = (unsigned char *)destination;
    int x;
    while (height-- > 0) {
        for (x = 0; x < width; x++) {
            d[0] = (unsigned char)red;
            d[1] = (unsigned char)green;
            d[2] = (unsigned char)blue;
            d += 3;
        }
        d += stride;
    }
    return (int)d;
}

/*
 * Fills 2D DWORD rows with a repeated 32-bit value using row stride.
 */
// FUNCTION: FF7 0x0069be5f
void *__cdecl Mem_FillDwordRows(int value, int width, int rows, int stride, void *destination)
{
    unsigned char *d = (unsigned char *)destination;
    unsigned int n = (unsigned int)width >> 2;
    unsigned int i;
    while (rows-- > 0) {
        for (i = 0; i < n; i++) {
            memcpy(d + i * 4, &value, 4);
        }
        d += n * 4 + stride;
    }
    return d;
}

/*
 * Copies 2D byte rows between source and destination using individual strides.
 */
// FUNCTION: FF7 0x0069be8e
unsigned char *__cdecl Mem_CopyByteRows(int width, int rows, int sourceStride, int destinationStride, unsigned char *source, unsigned char *destination)
{
    unsigned char *s = source;
    unsigned char *d = destination;
    while (rows-- > 0) {
        if (width > 0) {
            memmove(d, s, (unsigned int)width);
        }
        s += width + sourceStride;
        d += width + destinationStride;
    }
    return s;
}

/*
 * Copies 2D word rows between source and destination using individual strides.
 */
// FUNCTION: FF7 0x0069bec3
unsigned short *__cdecl Mem_CopyWordRows(int width, int rows, int sourceStride, int destinationStride, unsigned short *source, unsigned short *destination)
{
    unsigned char *s = (unsigned char *)source;
    unsigned char *d = (unsigned char *)destination;
    unsigned int n = ((unsigned int)width >> 1) * 2;
    while (rows-- > 0) {
        memmove(d, s, n);
        s += n + sourceStride;
        d += n + destinationStride;
    }
    return (unsigned short *)s;
}

/*
 * Copies 2D DWORD rows between source and destination using individual strides.
 */
// FUNCTION: FF7 0x0069befb
void *__cdecl Mem_CopyDwordRows(int byteWidth, int rows, int sourceStride, int destinationStride, void *source, void *destination)
{
    unsigned char *s = (unsigned char *)source;
    unsigned char *d = (unsigned char *)destination;
    unsigned int n = ((unsigned int)byteWidth >> 2) * 4;
    while (rows-- > 0) {
        memmove(d, s, n);
        s += n + sourceStride;
        d += n + destinationStride;
    }
    return s;
}

/*
 * Multiplies an integer value by three using LEA arithmetic.
 */
// FUNCTION: FF7 0x0069bf33
int __cdecl Blit_MultiplyByThree(int value)
{
    return value * 3;
}

/*
 * Replicates a byte value across low and high 16-bit halves of a DWORD.
 */
// FUNCTION: FF7 0x0069bf4d
int __cdecl Blit_ReplicateByteToDword(int value)
{
    unsigned int b = (unsigned int)value & 0xFF;
    unsigned int lo = ((unsigned int)value & 0xFFFF0000u) | (b << 8) | b;
    return (int)((lo << 16) | lo);
}

/*
 * Replicates a 16-bit word into both words of a 32-bit DWORD.
 */
// FUNCTION: FF7 0x0069bf6d
int __cdecl Blit_ReplicateWordToDword(int value)
{
    return (int)(((unsigned int)value << 16) | (unsigned int)value);
}
} /* extern "C" */
