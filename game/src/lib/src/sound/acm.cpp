// src/lib/src/sound/acm.cpp
// Original: C:\lib\src\sound\acm.cpp
// Contents: Wrapper around the Windows Audio Compression Manager: sets up PCM output formats,
//   queries decoded and source sizes, and opens, converts, prepares and closes conversion streams.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include <windows.h>
#include <mmsystem.h>
#include "lib/api/sound.h"
#include "lib/types/sound.h"
#include "lib/enums/sound.h"
#include <string.h>
#include "acm_pool.h"
extern "C" {

struct SoundAcmStreamHeader;
void __cdecl AcmMakePcm16Format(unsigned int bytes, void *source, void *destination);

/* Five-argument stdcall callback that does nothing. */
// FUNCTION: FF7 0x0074a900
void __stdcall AcmUnusedNoOpCallback(int context, int param, int thirdParam, int fourthParam, int fifthParam)
{
    int value;

    value = param;
}

/*
 * Copies source into destination, then sets format tag WAVE_FORMAT_PCM and 16 bits per sample, recomputes
 * block alignment and average bytes per second from channels/sample rate, and clears cbSize.
 */
// FUNCTION: FF7 0x0074a910
void __cdecl AcmMakePcm16Format(unsigned int bytes, void *source, void *destination)
{
    *(WAVEFORMATEX *)destination = *(WAVEFORMATEX *)source;
    ((WAVEFORMATEX *)destination)->wFormatTag = SOUND_WAVE_FORMAT_PCM;
    ((WAVEFORMATEX *)destination)->wBitsPerSample = 16;
    ((WAVEFORMATEX *)destination)->nBlockAlign = (((WAVEFORMATEX *)destination)->nChannels * ((WAVEFORMATEX *)destination)->wBitsPerSample) / 8;
    ((WAVEFORMATEX *)destination)->nAvgBytesPerSec = ((WAVEFORMATEX *)destination)->nSamplesPerSec * ((WAVEFORMATEX *)destination)->nBlockAlign;
    ((WAVEFORMATEX *)destination)->cbSize = 0;
}
#pragma intrinsic(memset)

/* The Audio Compression Manager is replaced by a native Microsoft ADPCM decoder. An "ACM stream"
 * handle is a pointer into a small fixed pool of decoder states, kept in an int as the callers
 * expect. Closing only marks the slot free, so the game's repeated closes of one handle (it closes
 * a primed stream and again when the stream ends) stay harmless. */
struct AcmAdpcmStream {
    int inUse;
    int channels;
    int blockAlign;
    int samplesPerBlock;
    int coefCount;
    short coef[16][2];
};

#define ACM_POOL_SIZE 16
static AcmAdpcmStream s_acmPool[ACM_POOL_SIZE];
static const void *s_acmOwner[ACM_POOL_SIZE]; /* PORT: the handle variable of each stream, see acm_pool.h */

static const short s_acmAdpcmStdCoef[7][2] = {{256, 0}, {512, -256}, {0, 0}, {192, 64}, {240, 0}, {460, -208}, {392, -232}};
static const int s_acmAdpcmAdapt[16] = {230, 230, 230, 230, 307, 409, 512, 614, 768, 614, 512, 409, 307, 230, 230, 230};

static short AcmRead16(const unsigned char *p)
{
    return (short)(p[0] | (p[1] << 8));
}

static int AcmStreamValid(const AcmAdpcmStream *stream)
{
    return stream >= s_acmPool && stream < s_acmPool + ACM_POOL_SIZE && stream->inUse != 0;
}

static int AcmSizeConvert(AcmAdpcmStream *stream, unsigned int inputSize, unsigned int *outputSize)
{
    unsigned int blocks, rem, frames;
    int ch;

    if (!AcmStreamValid(stream))
        return ACMERR_NOTPOSSIBLE;
    ch = stream->channels;
    blocks = inputSize / (unsigned int)stream->blockAlign;
    rem = inputSize % (unsigned int)stream->blockAlign;
    frames = blocks * (unsigned int)stream->samplesPerBlock;
    if (rem >= (unsigned int)(7 * ch))
        frames += 2 + (rem - 7 * ch) * 2 / (unsigned int)ch;
    *outputSize = frames * (unsigned int)ch * 2;
    return 0;
}

static int AcmSizeSourceForDecoded(AcmAdpcmStream *stream, unsigned int outputBytes, unsigned int *inputSize)
{
    unsigned int frames, blocks;

    if (!AcmStreamValid(stream))
        return ACMERR_NOTPOSSIBLE;
    frames = outputBytes / (unsigned int)(stream->channels * 2);
    blocks = frames / (unsigned int)stream->samplesPerBlock;
    if (blocks == 0 && frames != 0)
        blocks = 1;
    *inputSize = blocks * (unsigned int)stream->blockAlign;
    return 0;
}

/* Decodes one (possibly partial) block; returns the sample frames written, 0 if it does not fit. */
static unsigned int AcmDecodeBlock(AcmAdpcmStream *stream, const unsigned char *src, unsigned int srcBytes, short *dst, unsigned int dstFrames)
{
    int ch = stream->channels;
    int bpred[2], delta[2], s1[2], s2[2];
    unsigned int frames, n, c, pos;
    int i;

    if (srcBytes < (unsigned int)(7 * ch))
        return 0;
    frames = 2 + (srcBytes - 7 * ch) * 2 / (unsigned int)ch;
    if (frames > (unsigned int)stream->samplesPerBlock)
        frames = (unsigned int)stream->samplesPerBlock;
    if (frames > dstFrames)
        return 0;
    pos = 0;
    for (c = 0; c < (unsigned int)ch; c++) {
        bpred[c] = src[pos++];
        if (bpred[c] >= stream->coefCount)
            bpred[c] = stream->coefCount - 1;
    }
    for (c = 0; c < (unsigned int)ch; c++, pos += 2)
        delta[c] = AcmRead16(src + pos);
    for (c = 0; c < (unsigned int)ch; c++, pos += 2)
        s1[c] = AcmRead16(src + pos);
    for (c = 0; c < (unsigned int)ch; c++, pos += 2)
        s2[c] = AcmRead16(src + pos);
    for (c = 0; c < (unsigned int)ch; c++)
        dst[c] = (short)s2[c];
    for (c = 0; c < (unsigned int)ch; c++)
        dst[ch + c] = (short)s1[c];
    n = 2;
    /* Two nibbles per byte, high first: mono = two samples, stereo = left then right. */
    for (i = 0; n < frames; i++) {
        int nibbles[2];
        unsigned char b = src[pos + i];
        nibbles[0] = b >> 4;
        nibbles[1] = b & 15;
        for (c = 0; c < 2 && n < frames; c++) {
            int ci = ch == 2 ? (int)c : 0;
            int nib = nibbles[c];
            int sn = nib >= 8 ? nib - 16 : nib;
            int pred = ((s1[ci] * stream->coef[bpred[ci]][0]) + (s2[ci] * stream->coef[bpred[ci]][1])) / 256; /* truncates toward zero, as the Microsoft codec does */
            pred += sn * delta[ci];
            if (pred > 32767)
                pred = 32767;
            else if (pred < -32768)
                pred = -32768;
            s2[ci] = s1[ci];
            s1[ci] = pred;
            delta[ci] = (s_acmAdpcmAdapt[nib] * delta[ci]) >> 8;
            if (delta[ci] < 16)
                delta[ci] = 16;
            dst[n * ch + ci] = (short)pred;
            if (ch == 1 || c == 1)
                n++;
        }
    }
    return frames;
}

/*
 * Queries output buffer size needed for decoding given input size.
 */
// FUNCTION: FF7 0x0074a992
unsigned int __cdecl AcmGetDecodedSize(int stream, unsigned int inputSize)
{
    unsigned int outputSize;

    if (MmCheckError(AcmSizeConvert((AcmAdpcmStream *)stream, inputSize, &outputSize),
                     // STRING: FF7 0x00968bf8
                     "C:\\lib\\src\\sound\\acm.cpp", 78)) {
        return outputSize;
    }
    return 0;
}

/*
 * Queries source buffer size needed to produce decoded size.
 */
// FUNCTION: FF7 0x0074a9c8
unsigned int __cdecl AcmGetSourceSizeForDecoded(int stream, unsigned int inputSize)
{
    unsigned int outputSize;

    if (MmCheckError(AcmSizeSourceForDecoded((AcmAdpcmStream *)stream, inputSize, &outputSize),
                     // STRING: FF7 0x00968c14
                     "C:\\lib\\src\\sound\\acm.cpp", 91)) {
        return outputSize;
    }
    return 0;
}

/*
 * Opens a conversion stream: here a native Microsoft ADPCM decoder for the source format (the
 * WAVEFORMATEX followed by wSamplesPerBlock, wNumCoef and the coefficient pairs). The stream
 * handle is a pointer to the decoder state, stored through `output`.
 */
// FUNCTION: FF7 0x0074a9fe
int __cdecl AcmStreamOpen(int output, int sourceFormat, int destinationFormat, int mode)
{
    const unsigned char *fmt = (const unsigned char *)sourceFormat;
    AcmAdpcmStream *stream;
    int error = 0;
    int i;

    stream = 0;
    i = acm_pool_slot(s_acmOwner, ACM_POOL_SIZE, (const void *)output);
    if (i >= 0)
        stream = &s_acmPool[i];
    if (stream == 0 || fmt == 0) {
        error = MMSYSERR_NOMEM;
    } else {
        memset(stream, 0, sizeof(*stream));
        stream->channels = AcmRead16(fmt + 2);
        stream->blockAlign = AcmRead16(fmt + 12);
        stream->samplesPerBlock = AcmRead16(fmt + 18);
        stream->coefCount = AcmRead16(fmt + 20);
        if (AcmRead16(fmt + 16) < 4 || stream->coefCount <= 0) {
            /* no extra data: the seven standard coefficient pairs */
            stream->coefCount = 7;
            for (i = 0; i < 7; i++) {
                stream->coef[i][0] = s_acmAdpcmStdCoef[i][0];
                stream->coef[i][1] = s_acmAdpcmStdCoef[i][1];
            }
        } else {
            if (stream->coefCount > 16)
                stream->coefCount = 16;
            for (i = 0; i < stream->coefCount; i++) {
                stream->coef[i][0] = AcmRead16(fmt + 22 + i * 4);
                stream->coef[i][1] = AcmRead16(fmt + 24 + i * 4);
            }
        }
        if ((stream->channels != 1 && stream->channels != 2) || stream->blockAlign <= 0 || stream->samplesPerBlock <= 0)
            error = ACMERR_NOTPOSSIBLE;
        else
            stream->inUse = 1;
        s_acmOwner[stream - s_acmPool] = stream->inUse ? (const void *)output : 0;
    }
    if (error != 0) {
        *(int *)output = 0;
    } else {
        *(int *)output = (int)stream;
    }
    switch (mode) {
    case SOUND_ACM_OPEN_SYNC:
        return MmCheckError(error,
                            // STRING: FF7 0x00968c30
                            "C:\\lib\\src\\sound\\acm.cpp", 106);
    case SOUND_ACM_OPEN_ASYNC:
        return MmCheckError(error,
                            // STRING: FF7 0x00968c4c
                            "C:\\lib\\src\\sound\\acm.cpp", 109);
    }
    return 0;
}

/*
 * Converts the header's source buffer to 16-bit PCM in its destination buffer, whole blocks first
 * and a final partial block when whole-stream conversion is asked for, then stores the byte counts
 * used in the header (cbSrcLengthUsed at +0x14, cbDstLengthUsed at +0x24).
 */
// FUNCTION: FF7 0x0074aa76
void __cdecl AcmStreamConvert(int stream, void *header, int mode)
{
    AcmAdpcmStream *s = (AcmAdpcmStream *)stream;
    unsigned char *h = (unsigned char *)header;
    const unsigned char *src;
    short *dst;
    unsigned int srcLeft, dstFrames, usedSrc = 0, usedDst = 0, frames;
    int error = 0;

    if (!AcmStreamValid(s) || h == 0) {
        error = ACMERR_NOTPOSSIBLE;
    } else {
        src = (const unsigned char *)*(unsigned int *)(h + 0x0C);
        srcLeft = *(unsigned int *)(h + 0x10);
        dst = (short *)*(unsigned int *)(h + 0x1C);
        dstFrames = *(unsigned int *)(h + 0x20) / (unsigned int)(s->channels * 2);
        while (srcLeft >= (unsigned int)s->blockAlign) {
            frames = AcmDecodeBlock(s, src, (unsigned int)s->blockAlign, dst, dstFrames);
            if (frames == 0)
                break;
            src += s->blockAlign;
            srcLeft -= (unsigned int)s->blockAlign;
            usedSrc += (unsigned int)s->blockAlign;
            dst += frames * (unsigned int)s->channels;
            dstFrames -= frames;
            usedDst += frames * (unsigned int)s->channels * 2;
        }
        if (mode == SOUND_ACM_CONVERT_WHOLE && srcLeft >= (unsigned int)(7 * s->channels) && srcLeft < (unsigned int)s->blockAlign) {
            frames = AcmDecodeBlock(s, src, srcLeft, dst, dstFrames);
            if (frames != 0) {
                usedSrc += srcLeft;
                usedDst += frames * (unsigned int)s->channels * 2;
            }
        }
        *(unsigned int *)(h + 0x14) = usedSrc;
        *(unsigned int *)(h + 0x24) = usedDst;
    }
    MmCheckError(error,
                 // STRING: FF7 0x00968c68
                 "C:\\lib\\src\\sound\\acm.cpp", 147);
}

/*
 * Initializes ACMSTREAMHEADER structure for stream conversion (nothing to prepare natively).
 */
// FUNCTION: FF7 0x0074aad8
int __cdecl AcmStreamPrepare(int stream, SoundAcmStreamHeader *header, int source, int sourceBytes, int destination, int destinationBytes)
{
    memset(header, 0, 0x54);
    header->structSize = 84;
    header->source = source;
    header->sourceBytes = sourceBytes;
    header->destination = destination;
    header->destinationBytes = destinationBytes;
    return MmCheckError(0,
                        // STRING: FF7 0x00968ca0
                        "C:\\lib\\src\\sound\\acm.cpp", 165);
}

/*
 * Unprepares an ACM stream header (nothing to undo natively).
 */
// FUNCTION: FF7 0x0074ab3a
int __cdecl AcmStreamUnprepare(int stream, int header)
{
    return MmCheckError(0,
                        // STRING: FF7 0x00968cbc
                        "C:\\lib\\src\\sound\\acm.cpp", 170);
}

/*
 * Closes a conversion stream: frees its decoder slot.
 */
// FUNCTION: FF7 0x0074ab61
int __cdecl AcmStreamClose(int stream)
{
    if (AcmStreamValid((AcmAdpcmStream *)stream)) {
        ((AcmAdpcmStream *)stream)->inUse = 0;
        s_acmOwner[(AcmAdpcmStream *)stream - s_acmPool] = 0;
    }
    return MmCheckError(0,
                        // STRING: FF7 0x00968cd8
                        "C:\\lib\\src\\sound\\acm.cpp", 175);
}
} /* extern "C" */
