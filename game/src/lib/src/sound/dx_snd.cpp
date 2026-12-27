// src/lib/src/sound/dx_snd.cpp
// Original: C:\lib\src\sound\dx_snd.cpp
// Contents: DirectSound wrapper: enumerates devices, opens the device, and creates, duplicates,
//   locks, unlocks, plays and stops sound buffers, with position, pan, volume and frequency
//   controls.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/api/mem.h"
#include "lib/types/sound.h"
#include <windows.h>
#include <string.h>
#include "lib/api/sound.h"
#include "platform.h"

/* DirectSound is replaced by the native NDSP buffers of port/3ds/sound_ndsp.c: every "buffer" handle the
 * game keeps in an int is a pointer to one (see win32/sound.h, SndBuf*). */
#pragma intrinsic(strlen, strcpy, memcpy)
extern "C" {
// The enumerated devices: a copy of each device GUID, its description and its driver module name.
// GLOBAL: FF7 0x00de6618
struct SoundDsDeviceSlot g_SoundDsDeviceSlots[20] = {0};
// GLOBAL: FF7 0x00de6708
int g_SoundDsDeviceCount = 0;
unsigned char g_bssPad_00de670c[4] = {0};
// GLOBAL: FF7 0x00de6710
DSCAPS g_SoundDsCaps = {0};
// The device is the NDSP service: nonzero once it is up. (Was the IDirectSound pointer.)
// GLOBAL: FF7 0x00de6770
int g_SoundDirectSound = 0;

/* Buffer handles are ints (native SndBuf pointers); the signatures match how sound.cpp declares them. */
int __stdcall DsEnumDevicesCallback(GUID *guid, const char *description, const char *module, void *context);
int DsOpenDevice(int window, GUID *guid);
DSCAPS *DsGetDeviceCaps(void);
int DsCreatePrimaryBuffer(WAVEFORMATEX *format);
int DsCreateSoundBuffer(int size, void *format);
int DsDuplicateSoundBuffer(int source);
void __cdecl DsReleaseBuffer(int buffer);
int DsLockBuffer(int buffer, int size, void *first, void *firstSize, int second, int secondSize, int offset);
void __cdecl DsUnlockBuffer(int buffer, int first, int firstSize, int second, int secondSize);
void __cdecl DsSetCurrentPosition(int buffer, int position);
unsigned int __cdecl DsGetCurrentPlayPosition(int buffer);
void __cdecl DsGetCurrentPositions(int buffer, unsigned int *play, unsigned int *write);
unsigned int __cdecl DsGetStatus(int buffer);
int DsPlayBuffer(int buffer, int flags);
void __cdecl DsStopBuffer(int buffer);
int DsSetPanMillibels(int buffer, int pan);
int DsSetVolumeMillibels(int buffer, int volume);
int DsSetFrequency(int buffer, int frequency);

/*
 * Enumerates the sound devices: the 3DS has one, the NDSP service.
 */
// FUNCTION: FF7 0x0074a0f0
int DsEnumerateDevices(void **out)
{
    *out = g_SoundDsDeviceSlots;
    g_SoundDsDeviceCount = 0;
    DsEnumDevicesCallback(0, "Nintendo 3DS NDSP", "ndsp", 0);
    return g_SoundDsDeviceCount;
}

/*
 * Frees allocated buffers for enumerated sound devices.
 */
// FUNCTION: FF7 0x0074a129
void __cdecl DsFreeEnumeratedDevices(void)
{
    int i;

    if (g_SoundDsDeviceCount == 0) {
        return;
    }
    for (i = 0; i < g_SoundDsDeviceCount; i++) {
        if (g_SoundDsDeviceSlots[i].buffer != 0) {
            // STRING: FF7 0x0096893c
            GameHeapFree(g_SoundDsDeviceSlots[i].buffer, "C:\\lib\\src\\sound\\dx_snd.cpp", 30);
            g_SoundDsDeviceSlots[i].buffer = 0;
        }
        if (g_SoundDsDeviceSlots[i].description != 0) {
            // STRING: FF7 0x00968958
            GameHeapFree(g_SoundDsDeviceSlots[i].description, "C:\\lib\\src\\sound\\dx_snd.cpp", 35);
            g_SoundDsDeviceSlots[i].description = 0;
        }
        if (g_SoundDsDeviceSlots[i].module != 0) {
            // STRING: FF7 0x00968974
            GameHeapFree(g_SoundDsDeviceSlots[i].module, "C:\\lib\\src\\sound\\dx_snd.cpp", 40);
            g_SoundDsDeviceSlots[i].module = 0;
        }
    }
}

/*
 * Callback invoked for each enumerated DirectSound device.
 */
// FUNCTION: FF7 0x0074a216
int __stdcall DsEnumDevicesCallback(GUID *guid, const char *description, const char *module, void *context)
{
    g_SoundDsDeviceSlots[g_SoundDsDeviceCount].buffer = 0;
    if (guid) {
        g_SoundDsDeviceSlots[g_SoundDsDeviceCount].buffer = (GUID *)GameHeapAllocRaw(16,
                                                                                         // STRING: FF7 0x00968990
                                                                                         "C:\\lib\\src\\sound\\dx_snd.cpp", 51);
        memcpy(g_SoundDsDeviceSlots[g_SoundDsDeviceCount].buffer, guid, sizeof(GUID));
    }
    g_SoundDsDeviceSlots[g_SoundDsDeviceCount].description = (char *)GameHeapAllocRaw(strlen(description) + 1,
                                                                                     // STRING: FF7 0x009689ac
                                                                                     "C:\\lib\\src\\sound\\dx_snd.cpp", 54);
    if (g_SoundDsDeviceSlots[g_SoundDsDeviceCount].description)
        strcpy(g_SoundDsDeviceSlots[g_SoundDsDeviceCount].description, description);
    g_SoundDsDeviceSlots[g_SoundDsDeviceCount].module = (char *)GameHeapAllocRaw(strlen(module) + 1,
                                                                                     // STRING: FF7 0x009689c8
                                                                                     "C:\\lib\\src\\sound\\dx_snd.cpp", 56);
    if (g_SoundDsDeviceSlots[g_SoundDsDeviceCount].module)
        strcpy(g_SoundDsDeviceSlots[g_SoundDsDeviceCount].module, module);
    g_SoundDsDeviceCount++;
    return 1;
}

/*
 * Brings up the native sound service (NDSP). The window handle and device GUID have no meaning here.
 */
// FUNCTION: FF7 0x0074a36b
int DsOpenDevice(int window, GUID *guid)
{
    g_SoundDirectSound = SndNdspEnsure();
    return g_SoundDirectSound != 0;
}

/*
 * Releases the sound device (NDSP itself is shut down by plat_sound_shutdown).
 */
// FUNCTION: FF7 0x0074a3fe
void DsReleaseDevice(void)
{
    g_SoundDirectSound = 0;
}

/*
 * Returns the device capabilities block (nothing in it is read by the port).
 */
// FUNCTION: FF7 0x0074a427
DSCAPS *DsGetDeviceCaps(void)
{
    g_SoundDsCaps.dwSize = sizeof(DSCAPS);
    return &g_SoundDsCaps;
}

/*
 * Creates the primary sound buffer; NDSP mixes to the hardware itself, so this is a placeholder handle.
 */
// FUNCTION: FF7 0x0074a472
int DsCreatePrimaryBuffer(WAVEFORMATEX *format)
{
    if (!g_SoundDirectSound)
        return 0;
    return SndBufCreatePrimary();
}

/*
 * Creates a secondary sound buffer of the specified size and format.
 */
// FUNCTION: FF7 0x0074a540
int DsCreateSoundBuffer(int size, void *format)
{
    if (!g_SoundDirectSound)
        return 0;
    return SndBufCreate((unsigned int)size, (const WAVEFORMATEX *)format);
}

/*
 * Duplicates an existing buffer; the duplicate shares the sample data.
 */
// FUNCTION: FF7 0x0074a5b7
int DsDuplicateSoundBuffer(int source)
{
    if (source && g_SoundDirectSound)
        return SndBufDuplicate(source);
    return 0;
}

/*
 * Releases a buffer.
 */
// FUNCTION: FF7 0x0074a606
void __cdecl DsReleaseBuffer(int buffer)
{
    if (buffer != 0)
        SndBufRelease(buffer);
}

/*
 * Locks a region of a buffer for writing audio samples. `first` receives the block pointer and
 * `firstSize` its size; `second` and `secondSize` (addresses, or 0) receive the wrapped block.
 */
// FUNCTION: FF7 0x0074a630
int DsLockBuffer(int buffer, int size, void *first, void *firstSize, int second, int secondSize, int offset)
{
    void *p1 = 0, *p2 = 0;
    unsigned long n1 = 0, n2 = 0;

    if (buffer && SndBufLock(buffer, (unsigned int)offset, (unsigned int)size, &p1, &n1, &p2, &n2)) {
        if (first)
            *(int *)first = (int)p1;
        if (firstSize)
            *(unsigned long *)firstSize = n1;
        if (second)
            *(int *)second = (int)p2;
        if (secondSize)
            *(unsigned long *)secondSize = n2;
        return 1;
    }
    return 0;
}

/*
 * Unlocks a previously locked buffer: the written samples are flushed to the DSP.
 */
// FUNCTION: FF7 0x0074a6f0
void __cdecl DsUnlockBuffer(int buffer, int first, int firstSize, int second, int secondSize)
{
    if (buffer != 0)
        SndBufUnlock(buffer);
}

/*
 * Sets the current play position in the buffer.
 */
// FUNCTION: FF7 0x0074a72a
void __cdecl DsSetCurrentPosition(int buffer, int position)
{
    if (buffer != 0)
        SndBufSetPosition(buffer, (unsigned int)position);
}

/*
 * Returns the current play cursor position in the buffer.
 */
// FUNCTION: FF7 0x0074a758
unsigned int __cdecl DsGetCurrentPlayPosition(int buffer)
{
    if (buffer != 0)
        return SndBufGetPosition(buffer);
    return 0;
}

/*
 * Returns the play and write cursors (replaces the IDirectSoundBuffer GetCurrentPosition calls).
 */
void __cdecl DsGetCurrentPositions(int buffer, unsigned int *play, unsigned int *write)
{
    unsigned int p = 0, w = 0;
    if (buffer != 0)
        SndBufGetPositions(buffer, &p, &w);
    if (play)
        *play = p;
    if (write)
        *write = w;
}

/*
 * Returns the buffer status bits (replaces IDirectSoundBuffer GetStatus): 1 playing, 4 looping.
 */
unsigned int __cdecl DsGetStatus(int buffer)
{
    if (buffer != 0)
        return SndBufGetStatus(buffer);
    return 0;
}

/*
 * Starts playback on the buffer; flags bit 0 loops it.
 */
// FUNCTION: FF7 0x0074a795
int DsPlayBuffer(int buffer, int flags)
{
    if (buffer)
        return SndBufPlay(buffer, flags & 1) ? 1 : 0;
    return 0;
}

/*
 * Stops playback on the buffer (the position is kept).
 */
// FUNCTION: FF7 0x0074a800
void __cdecl DsStopBuffer(int buffer)
{
    if (buffer != 0)
        SndBufStop(buffer);
}

/*
 * Sets panning attenuation in hundredths of a decibel.
 */
// FUNCTION: FF7 0x0074a82a
int DsSetPanMillibels(int buffer, int pan)
{
    if (pan < -10000 || pan > 10000)
        return 0;
    if (buffer)
        return SndBufSetPan(buffer, pan);
    return 0;
}

/*
 * Sets volume attenuation in hundredths of a decibel.
 */
// FUNCTION: FF7 0x0074a872
int DsSetVolumeMillibels(int buffer, int volume)
{
    if (volume < -10000 || volume > 0)
        return 0;
    if (buffer)
        return SndBufSetVolume(buffer, volume);
    return 0;
}

/*
 * Sets playback frequency for the buffer in Hertz.
 */
// FUNCTION: FF7 0x0074a8b7
int DsSetFrequency(int buffer, int frequency)
{
    if (frequency < 100 || frequency > 100000)
        return 0;
    if (buffer)
        return SndBufSetFrequency(buffer, (unsigned int)frequency);
    return 0;
}
} // extern "C"
