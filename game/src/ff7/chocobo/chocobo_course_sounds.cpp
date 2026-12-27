// Contents: Course sound selection for the chocobo race: picks the long or short course sound list
//   and event table, then loads and releases those sounds.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/api/sound.h"
#include "ff7/api/chocobo.h"
extern "C" {

// clang-format off
// GLOBAL: FF7 0x0096e5c0
unsigned char g_ChocoboCourse0SoundIds[36] EXE_DATA;
// The long course's event table, returned by Mini_ChocoboSelectCourseSounds.
// GLOBAL: FF7 0x0096e5e8
unsigned char g_ChocoboCourse0SoundEvents[336] EXE_DATA;
// GLOBAL: FF7 0x0096e738
unsigned char g_ChocoboCourse1SoundIds[28] EXE_DATA;
// GLOBAL: FF7 0x0096e758
unsigned char g_ChocoboCourse1SoundEvents[288] EXE_DATA;
// GLOBAL: FF7 0x00e71664
struct ChocoboRacerEntity *g_pChocoboSoundCommand = 0;
// GLOBAL: FF7 0x00e71668
int *g_pChocoboCourseSoundIds = 0;
// GLOBAL: FF7 0x00e7166c
int g_ChocoboCourseSoundCount = 0;
// clang-format on

/*
 * Selects the sound-id list and event table for the long or short course.
 */
// FUNCTION: FF7 0x0076e1f0
void *__cdecl Mini_ChocoboSelectCourseSounds(int course)
{
    if (course == 0) {
        g_pChocoboCourseSoundIds = (int *)&g_ChocoboCourse0SoundIds;
        g_ChocoboCourseSoundCount = 9;
        return (void *)g_ChocoboCourse0SoundEvents;
    }
    g_pChocoboCourseSoundIds = (int *)&g_ChocoboCourse1SoundIds;
    g_ChocoboCourseSoundCount = 7;
    return (void *)g_ChocoboCourse1SoundEvents;
}
/*
 * Loads every sound selected for the current course.
 */
// FUNCTION: FF7 0x0076e22f
void __cdecl Mini_ChocoboLoadCourseSounds(void)
{
    int i;
    for (i = 0; i < g_ChocoboCourseSoundCount; i++) {
        SfxLoadIntoBuffer(g_pChocoboCourseSoundIds[i], 0);
    }
}
/*
 * Releases every sound selected for the current course.
 */
// FUNCTION: FF7 0x0076e26c
void __cdecl Mini_ChocoboReleaseCourseSounds(void)
{
    int i;
    for (i = 0; i < g_ChocoboCourseSoundCount; i++) {
        Sfx_ReleaseCachedBuffer(g_pChocoboCourseSoundIds[i], 0xf);
    }
}
} /* extern "C" */
