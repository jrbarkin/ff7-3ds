// src/ff7/chocobo/chocobo_bet_and_result_screens.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Betting and result screens of the chocobo minigame: resets and updates the bet screen
//   and its grid, draws numbers, legend and fade, and runs the result screen with place winners and
//   rankings.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/api/sound.h"
#include "ff7/api/chocobo.h"
#include "ff7/types/chocobo.h"
#include "ff7/enums/chocobo.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "ff7/gte.h"
#include "ff7/savemap.h"
#include "ff7/api/menu.h"
#include "lib/enums/file.h"
#include "lib/enums/sound.h"
#include "lib/codegen.h"
#include "ff7/api/field.h"
#include "ff7/types/field.h"
extern "C" {

// clang-format off
// GLOBAL: FF7 0x0097a440
unsigned char g_ChocoboBetBaseOffsets[16] EXE_DATA;
// GLOBAL: FF7 0x0097a450
unsigned char g_rawData_0097a450[64] EXE_DATA;
// GLOBAL: FF7 0x0097a490
int g_ChocoboBetConfig[2] EXE_DATA;
// GLOBAL: FF7 0x0097a498
struct ChocoboFadeHistory g_ChocoboFadeQuadData EXE_DATA;

// GLOBAL: FF7 0x0097a4a0
unsigned char g_rawData_0097a4a0[64] EXE_DATA;
// GLOBAL: FF7 0x0097a4e0
int g_ChocoboBetGridRows[6] EXE_DATA;
// GLOBAL: FF7 0x00e72ef0
int g_ChocoboBetScreenState = 0;
// GLOBAL: FF7 0x00e72ef4
int g_ChocoboWinningPairA = 0;
// GLOBAL: FF7 0x00e72ef8
int *g_pChocoboGil = 0;
unsigned char g_bssPad_00e72efc[4] = {0};
// GLOBAL: FF7 0x00e72f00
struct ChocoboQuadSprite g_ChocoboBetGridRecords0[5][3] = {0};
// GLOBAL: FF7 0x00e73338
int g_ChocoboFirstPlaceRacer = 0;
unsigned char g_bssPad_00e7333c[4] = {0};
// The three prize values of the bet screen, picked by Mini_ChocoboRaceBuildBetGrid.
// GLOBAL: FF7 0x00e73340
int g_ChocoboBetPrizes[3] = {0};

// GLOBAL: FF7 0x00e7334c
int g_ChocoboDebugTuneA = 0;
// GLOBAL: FF7 0x00e73350
int g_ChocoboDebugTuneB = 0;
// GLOBAL: FF7 0x00e73354
int g_ChocoboDebugTuneC = 0;
unsigned char g_bssPad_00e73358[8] = {0};
// GLOBAL: FF7 0x00e73360
struct ChocoboQuadSprite g_ChocoboBetGridRecords1[5][3] = {0};
// The three bets placed (row + 10 * column of the grid cell), -1 for a free slot.
// GLOBAL: FF7 0x00e73798
int g_ChocoboBetWork[3] = {0};

// GLOBAL: FF7 0x00e737a4
int g_ChocoboBetCursorHighlight = 0;
unsigned char g_bssPad_00e737a8[4] = {0};
// GLOBAL: FF7 0x00e737ac
int g_ChocoboBetSlotIndex = 0;
// GLOBAL: FF7 0x00e737b0
int g_ChocoboResultTimer = 0;
// GLOBAL: FF7 0x00e737b4
int g_ChocoboBetGridRow = 0;
// GLOBAL: FF7 0x00e737b8
int g_ChocoboBetGridCol = 0;
// GLOBAL: FF7 0x00e737bc
int g_ChocoboWinningPairB = 0;
// GLOBAL: FF7 0x00e737c0
struct ChocoboQuadSprite g_ChocoboBetGridRecords2[5][3] = {0};
// GLOBAL: FF7 0x00e73bf8
struct ChocoboBetSlot *g_pChocoboBetTableBase = 0;
// GLOBAL: FF7 0x00e73bfc
int g_ChocoboBetModelSpin = 0;
// GLOBAL: FF7 0x00e73c00
int g_ChocoboBetMoveSoundPending = 0;
// GLOBAL: FF7 0x00e73c04
int g_ChocoboBetClearedWord = 0;
// GLOBAL: FF7 0x00e73c08
int g_ChocoboBetStepIndex = 0;
// GLOBAL: FF7 0x00e73c0c
int g_ChocoboRacerProgress = 0;
// clang-format on

#pragma intrinsic(sqrt, atan2)

#pragma intrinsic(strcpy, strcat)

/*
 * Empty function; reads no state and makes no calls.
 */
// FUNCTION: FF7 0x00776370
void __cdecl Mini_ChocoboUnusedNoOp(void)
{
}
/*
 * Resets betting screen state, selection grids, available total, and timer values.
 */
// FUNCTION: FF7 0x00776375
void __cdecl Mini_ChocoboRaceResetBetScreen(void)
{
    g_pChocoboSoundCommand->soundCommand = SOUND_MUSIC_PLAY;
    g_pChocoboSoundCommand->soundArg = 0x3D;
    SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, 0, 0, 0, 0, 0, 0, 0);
    Mini_ChocoboRaceResetDebugTuningValues();
    Mini_ChocoboRaceBuildBetGrid();
    g_ChocoboBetStepIndex = 0;
    g_ChocoboBetGridRow = 0;
    g_ChocoboBetGridCol = g_ChocoboBetGridRow;
    g_ChocoboBetScreenState = g_ChocoboBetGridCol;
    g_ChocoboBetSlotIndex = 0;
    g_ChocoboBetWork[2] = 0xFFFFFFFF;
    g_ChocoboBetWork[1] = g_ChocoboBetWork[2];
    g_ChocoboBetWork[0] = g_ChocoboBetWork[1];
    g_ChocoboBetCursorHighlight = g_ChocoboBetWork[0];
    g_ChocoboBetClearedWord = 0;
}
/*
 * Resets debug tuning values for the chocobo minigame.
 */
// FUNCTION: FF7 0x0077642f
void __cdecl Mini_ChocoboRaceResetDebugTuningValues(void)
{
    g_ChocoboDebugTuneB = 0x384;
    g_ChocoboDebugTuneA = 0xF0;
    g_ChocoboDebugTuneC = 0x140;
}
/*
 * Updates betting screen navigation, payout display, selected tickets, and input transitions.
 */
// FUNCTION: FF7 0x00776452
void __cdecl Mini_ChocoboRaceUpdateBetScreen(void)
{
    int idx;
    int attempt;
    int cellRow;
    int colVal;

    g_ChocoboBetMoveSoundPending = 0;
    g_ChocoboSubmittedRecordCount = 0;
    Mini_ChocoboRaceUpdateBetGridCells(1);
    if (g_ChocoboFadeLevel > 255 && g_ChocoboFadeStep > 0) {
        g_ChocoboFadeStep = 0;
        *g_pChocoboGil -= *(int *)(g_ChocoboBetBaseOffsets + ((g_ChocoboRaceClass << 4) + g_ChocoboBetStepIndex * 4));
        g_ChocoboRacePhase = CHOCOBO_RACE_PHASE_START;
    }
    if (g_ChocoboRacePhase == CHOCOBO_RACE_PHASE_BET_SCREEN) {
        g_ChocoboFrameCounter++;
        g_ChocoboBetScreenState++;
        Mini_ChocoboPackInputLatches();
        if ((int)g_ChocoboPackedInputLatches != g_ChocoboPrevInputLatch) {
            if ((g_ChocoboPackedInputLatches & INPUT_START) != 0) {
                g_ChocoboFadeStep = 16;
            }
            g_ChocoboBetScreenState = 0;
            if ((g_ChocoboPackedInputLatches & INPUT_L1) != 0) {
                g_ChocoboViewedRacer--;
                if (g_ChocoboViewedRacer < 0) {
                    g_ChocoboViewedRacer = 5;
                }
                g_ChocoboBetMoveSoundPending = 0xFFFFFFFF;
            }
            if ((g_ChocoboPackedInputLatches & INPUT_L2) != 0 || (g_ChocoboPackedInputLatches & INPUT_R1) != 0) {
                g_ChocoboViewedRacer++;
                if (g_ChocoboViewedRacer >= 6) {
                    g_ChocoboViewedRacer = 0;
                }
                g_ChocoboBetMoveSoundPending = 0xFFFFFFFF;
            }
            if ((g_ChocoboPackedInputLatches & INPUT_CIRCLE) != 0 || (g_ChocoboPackedInputLatches & INPUT_SELECT) != 0) {
                if (g_ChocoboPlayerRides == 0) {
                    g_ChocoboBetMoveSoundPending = 0xFFFFFFFF;
                    for (attempt = 0; attempt < 3; attempt++) {
                        g_ChocoboBetSlotIndex++;
                        if (g_ChocoboBetSlotIndex > 2) {
                            g_ChocoboBetSlotIndex = 0;
                        }
                        if (g_ChocoboBetWork[g_ChocoboBetSlotIndex] == g_ChocoboBetGridCol * 10 + g_ChocoboBetGridRow) {
                            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[g_ChocoboBetGridCol][g_ChocoboBetGridRow].mode = CHOCOBO_BET_CELL_MODE_TURN_TO_BACK;
                            g_ChocoboBetWork[g_ChocoboBetSlotIndex] = 0xFFFFFFFF;
                            break;
                        }
                    }
                    if (attempt == 3) {
                        for (attempt = 0; attempt < 3; attempt++) {
                            g_ChocoboBetSlotIndex++;
                            if (g_ChocoboBetSlotIndex > 2) {
                                g_ChocoboBetSlotIndex = 0;
                            }
                            if (g_ChocoboBetWork[g_ChocoboBetSlotIndex] == -1 || g_ChocoboBetWork[g_ChocoboBetSlotIndex] == g_ChocoboBetGridCol * 10 + g_ChocoboBetGridRow) {
                                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[g_ChocoboBetGridCol][g_ChocoboBetGridRow].mode = CHOCOBO_BET_CELL_MODE_TURN_TO_FRONT;
                                g_ChocoboBetWork[g_ChocoboBetSlotIndex] = g_ChocoboBetGridCol * 10 + g_ChocoboBetGridRow;
                                break;
                            }
                        }
                        if (attempt == 3) {
                            g_ChocoboBetSlotIndex++;
                            if (g_ChocoboBetSlotIndex > 2) {
                                g_ChocoboBetSlotIndex = 0;
                            }
                            colVal = g_ChocoboBetWork[g_ChocoboBetSlotIndex] / 10;
                            cellRow = g_ChocoboBetWork[g_ChocoboBetSlotIndex] % 10;
                            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[colVal][cellRow].mode = CHOCOBO_BET_CELL_MODE_TURN_TO_BACK;
                            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[g_ChocoboBetGridCol][g_ChocoboBetGridRow].mode = CHOCOBO_BET_CELL_MODE_TURN_TO_FRONT;
                            g_ChocoboBetWork[g_ChocoboBetSlotIndex] = g_ChocoboBetGridCol * 10 + g_ChocoboBetGridRow;
                        }
                    }
                    g_ChocoboBetStepIndex = 0;
                    for (idx = 0; idx < 3; idx++) {
                        if (g_ChocoboBetWork[idx] != -1) {
                            g_ChocoboBetStepIndex++;
                        }
                    }
                    if ((unsigned int)(*g_pChocoboGil - *(int *)(g_ChocoboBetBaseOffsets + ((g_ChocoboRaceClass << 4) + g_ChocoboBetStepIndex * 4))) > (unsigned int)*g_pChocoboGil) {
                        (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[g_ChocoboBetGridCol][g_ChocoboBetGridRow].mode = CHOCOBO_BET_CELL_MODE_TURN_TO_BACK;
                        g_ChocoboBetWork[g_ChocoboBetSlotIndex] = 0xFFFFFFFF;
                        g_ChocoboBetStepIndex--;
                    }
                }
            }
        }
        if (g_ChocoboPlayerRides == 0 && g_ChocoboPrevInputLatch != (int)g_ChocoboPackedInputLatches) {
            if ((g_ChocoboPackedInputLatches & INPUT_LEFT) != 0) {
                g_ChocoboBetGridCol--;
                if (g_ChocoboBetGridCol < 0) {
                    g_ChocoboBetGridCol = 4;
                }
                g_ChocoboBetMoveSoundPending = 0xFFFFFFFF;
            }
            if ((g_ChocoboPackedInputLatches & INPUT_RIGHT) != 0) {
                g_ChocoboBetGridCol++;
                if (g_ChocoboBetGridCol > 4) {
                    g_ChocoboBetGridCol = 0;
                }
                g_ChocoboBetMoveSoundPending = 0xFFFFFFFF;
            }
            if ((g_ChocoboPackedInputLatches & INPUT_UP) != 0) {
                g_ChocoboBetGridRow--;
                if (g_ChocoboBetGridRow < 0) {
                    g_ChocoboBetGridRow = 2;
                }
                g_ChocoboBetMoveSoundPending = 0xFFFFFFFF;
            }
            if ((g_ChocoboPackedInputLatches & INPUT_DOWN) != 0) {
                g_ChocoboBetGridRow++;
                if (g_ChocoboBetGridRow > 2) {
                    g_ChocoboBetGridRow = 0;
                }
                g_ChocoboBetMoveSoundPending = 0xFFFFFFFF;
            }
        }
        g_ChocoboPrevInputLatch = g_ChocoboPackedInputLatches;
        if (g_ChocoboBetMoveSoundPending != 0) {
            g_pChocoboSoundCommand->soundCommand = SOUND_SFX_PLAY_1;
            g_pChocoboSoundCommand->soundArg = 0x40;
            g_pChocoboSoundCommand->soundParam1 = 1;
            SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, g_pChocoboSoundCommand->soundParam1, 0, 0, 0, 0, 0, 0);
            g_ChocoboBetMoveSoundPending = 0;
        }
        Mini_ChocoboEmitSpriteObject((struct ChocoboSpriteObject *)&g_ChocoboUiSpriteRecord);
        Mini_ChocoboEmitSpriteObject((struct ChocoboSpriteObject *)&g_ChocoboSpriteQueueRequest);
        Mini_ChocoboRaceUpdateSelectedRacerModelEntries(g_ChocoboViewedRacer);
        for (idx = 0; idx < 10; idx++) {
            if (idx == 6 || idx == 7) {
                if (g_ChocoboHudRaceClass == 1 || g_ChocoboHudRaceClass == 2) {
                    *(int *)(g_ChocoboBetScreenPanels2x + idx * 0x48) = 26;
                }
            }
            Mini_ChocoboEmitSpriteBatchQuad(&g_ChocoboBetScreenPanels[idx]);
            g_ChocoboSubmittedRecordCount++;
        }
        g_ChocoboSubmittedRecordCount++;
        for (idx = 0; idx < g_ChocoboBetScreenLabelCount; idx++) {
            Mini_ChocoboEmitSpriteBatchQuad(&g_ChocoboBetScreenLabels[idx]);
            g_ChocoboSubmittedRecordCount++;
        }
        Mini_ChocoboEmitSpriteBatchQuad(&g_ChocoboBetRacerSprites[g_ChocoboViewedRacer]);
        g_ChocoboSubmittedRecordCount++;
        g_ChocoboDrawNumberFn(*g_pChocoboGil - *(int *)(g_ChocoboBetBaseOffsets + ((g_ChocoboRaceClass << 4) + g_ChocoboBetStepIndex * 4)), 0x114, 0xD6);
        g_ChocoboDrawNumberFn(g_ChocoboRacers[g_ChocoboViewedRacer].topSpeed / 34, 0x11C, 0x2B);
        g_ChocoboDrawNumberFn(g_ChocoboRacers[g_ChocoboViewedRacer].stamina / 10, 0x11C, 0x42);
        Mini_ChocoboRaceDrawBetGridLegend();
        Mini_ChocoboDrawEncodedText((int)&g_ChocoboRacers[g_ChocoboViewedRacer].nameText, 6, 240, 88);
        Mini_ChocoboRaceUpdateFadeOverlay();
        Mini_ChocoboDrawFrame();
    }
}
/*
 * Renders an integer as single-scale digit primitives at specified coordinates.
 */
// FUNCTION: FF7 0x00776b8c
void __cdecl Mini_ChocoboDrawNumber1x(unsigned int number, int x, int y)
{
    int finished;
    int digitIdx;
    int digit;
    ChocoboSprite spriteBuf[11];
    finished = 0;
    g_ChocoboSubmittedRecordCount++;
    if (number == 0) {
        digitIdx = 0;
        spriteBuf[digitIdx] = *(ChocoboSprite *)&g_ChocoboDigitSprite1x;
        spriteBuf[digitIdx].f.x = x;
        spriteBuf[digitIdx].f.y = y;
        Mini_ChocoboEmitSpriteBatchQuad((ChocoboSpriteRecord *)spriteBuf);
        g_ChocoboSubmittedRecordCount++;
    } else {
        for (digitIdx = 0; digitIdx < 11 && finished == 0; digitIdx++) {
            spriteBuf[digitIdx] = *(ChocoboSprite *)&g_ChocoboDigitSprite1x;
            digit = number % 10;
            spriteBuf[digitIdx].f.x = x - digitIdx * 12;
            spriteBuf[digitIdx].f.y = y;
            if (number != 0) {
                spriteBuf[digitIdx].f.u = (digit << 4) + 8;
                spriteBuf[digitIdx].f.fu = (float)spriteBuf[digitIdx].f.u / 256.0f;
            } else {
                finished = 1;
            }
            if (number > 0) {
                number /= 10;
                Mini_ChocoboEmitSpriteBatchQuad((ChocoboSpriteRecord *)&spriteBuf[digitIdx]);
                g_ChocoboSubmittedRecordCount++;
            }
        }
    }
}
/*
 * Renders an integer as double-scale digit primitives at specified coordinates.
 */
// FUNCTION: FF7 0x00776d2b
void __cdecl Mini_ChocoboDrawNumber2x(unsigned int number, int x, int y)
{
    int finished;
    int digitIdx;
    int digit;
    ChocoboSprite spriteBuf[11];
    finished = 0;
    g_ChocoboSubmittedRecordCount++;
    if (number == 0) {
        digitIdx = 0;
        spriteBuf[digitIdx] = *(ChocoboSprite *)&g_ChocoboDigitSprite2x0To6;
        spriteBuf[digitIdx].f.x = x;
        spriteBuf[digitIdx].f.y = y;
        Mini_ChocoboEmitSpriteBatchQuad((ChocoboSpriteRecord *)spriteBuf);
        g_ChocoboSubmittedRecordCount++;
    } else {
        for (digitIdx = 0; digitIdx < 11 && finished == 0; digitIdx++) {
            digit = number % 10;
            if (digit < 7)
                spriteBuf[digitIdx] = *(ChocoboSprite *)&g_ChocoboDigitSprite2x0To6;
            else
                spriteBuf[digitIdx] = *(ChocoboSprite *)&g_ChocoboDigitSprite2x7To9;
            spriteBuf[digitIdx].f.x = x - digitIdx * 12;
            spriteBuf[digitIdx].f.y = y;
            if (number != 0) {
                if (digit < 7)
                    spriteBuf[digitIdx].f.u = (digit << 5) + 16;
                else
                    spriteBuf[digitIdx].f.u = ((digit - 7) << 5) + 120;
                spriteBuf[digitIdx].f.fu = (float)spriteBuf[digitIdx].f.u / 256.0f;
            } else {
                finished = 1;
            }
            if (number > 0) {
                number /= 10;
                Mini_ChocoboEmitSpriteBatchQuad((ChocoboSpriteRecord *)&spriteBuf[digitIdx]);
                g_ChocoboSubmittedRecordCount++;
            }
        }
    }
}
/*
 * Updates display entries for selected racer models and advances frame counters.
 */
// FUNCTION: FF7 0x00776f0d
void __cdecl Mini_ChocoboRaceUpdateSelectedRacerModelEntries(int racerIndex)
{
    char p[32];
    ChocoboRacer *rec;
    int pad;
    int btn;
    int v;
    int active;
    char w[64];
    int x;
    ChocoboRacerEntry *one;
    int i;
    int j;
    ChocoboRacerEntry *two;
    int k;
    char l[72];

    rec = &g_ChocoboRacers[racerIndex];
    if (rec->personality == CHOCOBO_PERSONALITY_DASHES_WHEN_SPURRED) {
        active = 1;
    } else {
        active = 0;
    }
    one = &g_pChocoboRacerTable[rec->lane];
    two = &g_pChocoboRacerTable[rec->tableIndex];
    if ((g_ChocoboPackedInputLatches & INPUT_R2) != 0) {
        btn = g_ChocoboPackedInputLatches >> 16;
        if ((btn & INPUT_LEFT) != 0) {
            g_ChocoboBetModelSpin = g_ChocoboBetModelSpin + 1;
        }
        if ((btn & INPUT_RIGHT) != 0) {
            g_ChocoboBetModelSpin = g_ChocoboBetModelSpin - 1;
        }
        if ((btn & INPUT_UP) != 0) {
            g_ChocoboBetConfig[0] = g_ChocoboBetConfig[0] + 1;
        }
        if ((btn & INPUT_DOWN) != 0) {
            g_ChocoboBetConfig[0] = g_ChocoboBetConfig[0] - 1;
        }
        if ((btn & INPUT_L1) != 0) {
            g_ChocoboBetConfig[1] = g_ChocoboBetConfig[1] + 1;
        }
        if ((btn & INPUT_L2) != 0) {
            g_ChocoboBetConfig[1] = g_ChocoboBetConfig[1] - 1;
        }
        if ((btn & INPUT_R1) != 0) {
            g_ChocoboDebugTuneB = g_ChocoboDebugTuneB - 0x14;
            if (g_ChocoboDebugTuneB < 150) {
                g_ChocoboDebugTuneB = 0x96;
            }
        }
        if ((btn & INPUT_R2) != 0) {
            g_ChocoboDebugTuneB = g_ChocoboDebugTuneB + 0x14;
            if (g_ChocoboDebugTuneB > 2048) {
                g_ChocoboDebugTuneB = 0x800;
            }
        }
        if ((btn & INPUT_SQUARE) != 0) {
            g_ChocoboDebugTuneC = g_ChocoboDebugTuneC - 0x14;
            if (g_ChocoboDebugTuneC < -0x400) {
                g_ChocoboDebugTuneC = -0x400;
            }
        }
        if ((btn & INPUT_CIRCLE) != 0) {
            g_ChocoboDebugTuneC = g_ChocoboDebugTuneC + 0x14;
            if (g_ChocoboDebugTuneC > 0x400) {
                g_ChocoboDebugTuneC = 0x400;
            }
        }
        if ((btn & INPUT_TRIANGLE) != 0) {
            g_ChocoboDebugTuneA = g_ChocoboDebugTuneA - 0x14;
            if (g_ChocoboDebugTuneA < -1024) {
                g_ChocoboDebugTuneA = -0x400;
            }
        }
        if ((btn & INPUT_CROSS) != 0) {
            g_ChocoboDebugTuneA = g_ChocoboDebugTuneA + 0x14;
            if (g_ChocoboDebugTuneA > 1024) {
                g_ChocoboDebugTuneA = 0x400;
            }
        }
        if ((btn & INPUT_SELECT) != 0) {
            Mini_ChocoboRaceResetDebugTuningValues();
        }
    } else if ((g_ChocoboFrameCounter & 2) != 0) {
        g_ChocoboBetModelSpin = g_ChocoboBetModelSpin + 1;
    }
    one->angleX = 0x100 - g_ChocoboBetConfig[0];
    two->angleX = one->angleX;
    one->yaw = 0x100 - g_ChocoboBetModelSpin;
    two->yaw = one->yaw;
    one->angleZ = 0x100 - g_ChocoboBetConfig[1];
    two->angleZ = one->angleZ;
    two->posY = one->posY;
    two->headingFlipped = 0;
    one->headingFlipped = 0;
    g_ChocoboRacerProgress = g_ChocoboRacerProgress + 0x100;
    if (g_ChocoboRacerProgress >> 8 >= one->animIndex) {
        g_ChocoboRacerProgress = g_ChocoboRacerProgress & 0xFF;
    }
    one->prevAnimId = one->animId;
    two->prevAnimId = two->animId;
    one->animId = active;
    one->position = g_ChocoboRacerProgress >> 8;
    two->animId = active;
    two->position = g_ChocoboRacerProgress >> 8;
    Mini_ChocoboSyncDisplayEntryToObject(one);
    Mini_ChocoboSyncDisplayEntryToObject(two);
}
/*
 * Populates 5x3 betting grid with randomized pairings and initializes cell render records.
 */
// FUNCTION: FF7 0x007772ae
void __cdecl Mini_ChocoboRaceBuildBetGrid(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[164];
        int swapIndexB;
        struct { unsigned char pad_to_4[0x4]; int swapIndexA; };
        struct { unsigned char pad_to_8[0x8]; int swapTmp; };
        struct { unsigned char pad_to_C[0xC]; int prizeTmp; };
        struct { unsigned char pad_to_10[0x10]; int betIndex; };
        struct { unsigned char pad_to_14[0x14]; int prizeFound; };
        struct { unsigned char pad_to_18[0x18]; int pickedBetValue; };
        struct { unsigned char pad_to_1C[0x1C]; int betCount; };
        struct { unsigned char pad_to_20[0x20]; int prizeIndex; };
        struct { unsigned char pad_to_24[0x24]; int prizeCount; };
        struct { unsigned char pad_to_28[0x28]; int *betStateBase; };
        struct { unsigned char pad_to_2C[0x2C]; int cellValues[15]; };
        struct { unsigned char pad_to_68[0x68]; int cellKinds[15]; };
    } frame;
#pragma pack(pop)

    frame.prizeIndex = 0;
    switch (g_ChocoboRaceClass) {
    case CHOCOBO_RACE_CLASS_C:
        g_pChocoboBetTableBase = g_ChocoboBetChoiceTable3;
        break;
    case CHOCOBO_RACE_CLASS_B:
        g_pChocoboBetTableBase = g_ChocoboBetChoiceTable2;
        break;
    case CHOCOBO_RACE_CLASS_A:
        g_pChocoboBetTableBase = g_ChocoboBetChoiceTable1;
        break;
    case CHOCOBO_RACE_CLASS_S:
        g_pChocoboBetTableBase = g_ChocoboBetChoiceTable0;
    }
    frame.betStateBase = (int *)g_pChocoboBetTableBase;
    frame.betCount = *frame.betStateBase;
    g_pChocoboBetTableBase++;
    frame.prizeCount = 0;
    g_ChocoboBetPrizes[2] = 0xFFFFFFFF;
    g_ChocoboBetPrizes[1] = g_ChocoboBetPrizes[2];
    g_ChocoboBetPrizes[0] = g_ChocoboBetPrizes[1];
    frame.prizeFound = 0;
    frame.pickedBetValue = 0xFFFFFFFF;
    while (frame.prizeCount != 3) {
        frame.betIndex = rand() % frame.betCount;
        if (g_pChocoboBetTableBase[frame.betIndex].betValue == g_ChocoboBetPrizes[0] || (g_pChocoboBetTableBase[frame.betIndex].betValue == g_ChocoboBetPrizes[1] || g_pChocoboBetTableBase[frame.betIndex].betValue == g_ChocoboBetPrizes[2])) {
            continue;
        }
        if (g_pChocoboBetTableBase[frame.betIndex].isLateGameOnly != 0) {
            if (frame.prizeFound != 0 && g_pChocoboBetTableBase[frame.betIndex].betPlaced != 0) {
                continue;
            }
            if (g_ChocoboLateGamePrizesEnabled != 0) {
                g_ChocoboBetPrizes[frame.prizeCount] = g_pChocoboBetTableBase[frame.betIndex].betValue;
                frame.prizeCount++;
            }
            if (g_pChocoboBetTableBase[frame.betIndex].betPlaced != 0) {
                frame.pickedBetValue = g_pChocoboBetTableBase[frame.betIndex].betValue;
                frame.prizeFound = 0xFFFFFFFF;
            }
        } else {
            if (frame.prizeFound != 0 && g_pChocoboBetTableBase[frame.betIndex].betPlaced != 0) {
                continue;
            }
            g_ChocoboBetPrizes[frame.prizeCount] = g_pChocoboBetTableBase[frame.betIndex].betValue;
            frame.prizeCount++;
            if (g_pChocoboBetTableBase[frame.betIndex].betPlaced != 0) {
                frame.pickedBetValue = g_pChocoboBetTableBase[frame.betIndex].betValue;
                frame.prizeFound = 0xFFFFFFFF;
            }
        }
        if (frame.prizeCount >= 3) {
            break;
        }
    }
    for (frame.prizeCount = 0; frame.prizeCount < 3; frame.prizeCount++) {
        for (frame.prizeIndex = 0; frame.prizeIndex < 2; frame.prizeIndex++) {
            if (g_ChocoboBetPrizes[frame.prizeIndex] > (&g_ChocoboBetPrizes[1])[frame.prizeIndex]) {
                frame.prizeTmp = g_ChocoboBetPrizes[frame.prizeIndex];
                g_ChocoboBetPrizes[frame.prizeIndex] = (&g_ChocoboBetPrizes[1])[frame.prizeIndex];
                (&g_ChocoboBetPrizes[1])[frame.prizeIndex] = frame.prizeTmp;
            }
        }
    }
    if (frame.pickedBetValue != -1) {
        if (g_ChocoboBetPrizes[0] == frame.pickedBetValue) {
            g_ChocoboBetPrizes[0] = g_ChocoboBetPrizes[2];
            g_ChocoboBetPrizes[2] = frame.pickedBetValue;
        } else if (g_ChocoboBetPrizes[1] == frame.pickedBetValue) {
            g_ChocoboBetPrizes[1] = g_ChocoboBetPrizes[2];
            g_ChocoboBetPrizes[2] = frame.pickedBetValue;
        }
    }
    for (frame.prizeCount = 0; frame.prizeCount < 7; frame.prizeCount++) {
        frame.cellValues[frame.prizeCount] = g_ChocoboBetPrizes[0];
        frame.cellKinds[frame.prizeCount] = 0;
    }
    for (frame.prizeCount = 7; frame.prizeCount < 12; frame.prizeCount++) {
        frame.cellValues[frame.prizeCount] = g_ChocoboBetPrizes[1];
        frame.cellKinds[frame.prizeCount] = 1;
    }
    for (frame.prizeCount = 12; frame.prizeCount < 15; frame.prizeCount++) {
        frame.cellValues[frame.prizeCount] = g_ChocoboBetPrizes[2];
        frame.cellKinds[frame.prizeCount] = 2;
    }
    for (frame.prizeCount = 0; frame.prizeCount < 100; frame.prizeCount++) {
        frame.swapIndexA = rand() % 15;
        frame.swapIndexB = rand() % 15;
        frame.swapTmp = frame.cellValues[frame.swapIndexA];
        frame.cellValues[frame.swapIndexA] = frame.cellValues[frame.swapIndexB];
        frame.cellValues[frame.swapIndexB] = frame.swapTmp;
        frame.swapTmp = frame.cellKinds[frame.swapIndexA];
        frame.cellKinds[frame.swapIndexA] = frame.cellKinds[frame.swapIndexB];
        frame.cellKinds[frame.swapIndexB] = frame.swapTmp;
    }
    for (frame.prizeIndex = 0; frame.prizeIndex < 3; frame.prizeIndex++) {
        for (frame.prizeCount = 0; frame.prizeCount < 5; frame.prizeCount++) {
            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[frame.prizeCount][frame.prizeIndex].state = CHOCOBO_BET_CELL_EDGE_ON;
            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[frame.prizeCount][frame.prizeIndex].slide = 0;
            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[frame.prizeCount][frame.prizeIndex].showPrize = 0;
            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[frame.prizeCount][frame.prizeIndex].prize = (char)frame.cellValues[frame.prizeCount + frame.prizeIndex * 5];
            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[frame.prizeCount][frame.prizeIndex].tier = (char)frame.cellKinds[frame.prizeCount + frame.prizeIndex * 5];
            (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[frame.prizeCount][frame.prizeIndex].mode = CHOCOBO_BET_CELL_MODE_TURN_TO_BACK;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].kind = 4;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].colorB = 0x80;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].colorG = 0x80;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].colorR = 0x80;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].v = 0;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].u = 0;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].fv = 0.0f;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].fu = 0.0f;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].depth = 0.9555f;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].palette = 0;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].outerHeight = 34;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].outerWidth = 34;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].texVOffset = 0.53125f;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].texUOffset = 0.53125f;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].quadHeight = 34.0f;
            g_ChocoboBetGridRecords1[frame.prizeCount][frame.prizeIndex].quadWidth = 34.0f;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].kind = 0xB;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].colorB = 0x80;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].colorG = 0x80;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].colorR = 0x80;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].u = frame.prizeCount * 34;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].v = frame.prizeIndex * 34 + 0x11;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].fu = (float)g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].u / 256.0f;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].fv = (float)g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].v / 128.0f;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].depth = 0.9444f;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].palette = 0;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].outerHeight = 34;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].outerWidth = 34;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].texUOffset = 0.13f;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].texVOffset = 0.27f;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].quadHeight = 34.0f;
            g_ChocoboBetGridRecords2[frame.prizeCount][frame.prizeIndex].quadWidth = 34.0f;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].kind = 9;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].colorB = 0x80;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].colorG = 0x80;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].colorR = 0x80;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].u = 0;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].v = 0;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].fu = 0.0f;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].fv = 0.0f;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].depth = 0.9333f;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].palette = 0;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].outerHeight = 34;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].outerWidth = 34;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].texUOffset = 0.53f;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].texVOffset = 0.27f;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].quadHeight = 34.0f;
            g_ChocoboBetGridRecords0[frame.prizeCount][frame.prizeIndex].quadWidth = 34.0f;
        }
    }
    g_pChocoboGil = &gSavemap.gil;
    g_ChocoboViewedRacer = 0;
}
/*
 * Updates and renders the 5x3 grid of animation and betting records.
 */
// FUNCTION: FF7 0x00777df4
void __cdecl Mini_ChocoboRaceUpdateBetGridCells(int showPairResults)
{
    int col;
    int row;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 5; col++) {
            switch ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].mode) {
            case CHOCOBO_BET_CELL_MODE_IDLE:
                break;
            case CHOCOBO_BET_CELL_MODE_TURN_TO_FRONT:
                switch ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state) {
                case CHOCOBO_BET_CELL_EDGE_ON:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide = 0;
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_FRONT_OPENING;
                    break;
                case CHOCOBO_BET_CELL_FRONT:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].mode = 0xFF;
                    break;
                case CHOCOBO_BET_CELL_BACK:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide = 0x10;
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_BACK_CLOSING;
                    break;
                case CHOCOBO_BET_CELL_FRONT_CLOSING:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_FRONT_OPENING;
                    break;
                case CHOCOBO_BET_CELL_BACK_OPENING:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_BACK_CLOSING;
                }
                break;
            case CHOCOBO_BET_CELL_MODE_TURN_TO_BACK:
                switch ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state) {
                case CHOCOBO_BET_CELL_EDGE_ON:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide = 0;
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_BACK_OPENING;
                    break;
                case CHOCOBO_BET_CELL_FRONT:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide = 0x10;
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_FRONT_CLOSING;
                    break;
                case CHOCOBO_BET_CELL_BACK:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].mode = 0xFF;
                    break;
                case CHOCOBO_BET_CELL_FRONT_OPENING:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_FRONT_CLOSING;
                    break;
                case CHOCOBO_BET_CELL_BACK_CLOSING:
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_BACK_OPENING;
                }
            }
            switch ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state) {
            case CHOCOBO_BET_CELL_FRONT_CLOSING:
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].face = 0;
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide -= 2;
                if ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide <= 0) {
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_EDGE_ON;
                }
                break;
            case CHOCOBO_BET_CELL_FRONT_OPENING:
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].face = 0;
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide += 2;
                if ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide >= 16) {
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_FRONT;
                }
                break;
            case CHOCOBO_BET_CELL_BACK_CLOSING:
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].face = 0xFF;
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide -= 2;
                if ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide <= 0) {
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_EDGE_ON;
                }
                break;
            case CHOCOBO_BET_CELL_BACK_OPENING:
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].face = 0xFF;
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide += 2;
                if ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide >= 16) {
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].state = CHOCOBO_BET_CELL_BACK;
                }
            }
            g_ChocoboBetGridRecords1[col][row].x0 = g_ChocoboBetGridRecords1[col][row].x2 = col * 0x22 + 0x17 - (((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide << 4) / 16);
            g_ChocoboBetGridRecords1[col][row].x1 = g_ChocoboBetGridRecords1[col][row].x3 = col * 0x22 + (((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide << 4) / 16) + 0x17;
            if (g_ChocoboPlayerRides != 0 && showPairResults != 0) {
                if (g_ChocoboPairResultGridMap[row * 5 + col].stateA == 0 || g_ChocoboPairResultGridMap[row * 5 + col].stateB == 0) {
                    (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].mode = CHOCOBO_BET_CELL_MODE_TURN_TO_FRONT;
                }
            } else if (col == g_ChocoboBetGridCol && row == g_ChocoboBetGridRow && g_ChocoboBetCursorHighlight != 0) {
                g_ChocoboBetGridRecords1[col][row].colorR = g_ChocoboBetGridRecords1[col][row].colorB = g_ChocoboBetGridRecords1[col][row].colorG = ((g_ChocoboBetScreenState & 8) != 0 ? 0x60 : 0) + 0x50;
            } else {
                g_ChocoboBetGridRecords1[col][row].colorB = 0x80;
                g_ChocoboBetGridRecords1[col][row].colorG = 0x80;
                g_ChocoboBetGridRecords1[col][row].colorR = 0x80;
            }
            if ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].face == 0) {
                g_ChocoboBetGridRecords1[col][row].kind = 5;
                g_ChocoboBetGridRecords1[col][row].y0 = row * 0x22 + 0x29 - ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide / 4) + 4;
                g_ChocoboBetGridRecords1[col][row].y1 = row * 0x22 + ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide / 4) + 0x25;
                g_ChocoboBetGridRecords1[col][row].y2 = row * 0x22 + ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide / 4) + 0x47;
                g_ChocoboBetGridRecords1[col][row].y3 = row * 0x22 + 0x4B - ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide / 4) + 4;
            } else {
                g_ChocoboBetGridRecords1[col][row].kind = 4;
                g_ChocoboBetGridRecords1[col][row].y0 = row * 0x22 + ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide / 4) + 0x25;
                g_ChocoboBetGridRecords1[col][row].y1 = row * 0x22 + 0x29 - ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide / 4) + 4;
                g_ChocoboBetGridRecords1[col][row].y2 = row * 0x22 + 0x4B - ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide / 4) + 4;
                g_ChocoboBetGridRecords1[col][row].y3 = row * 0x22 + ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].slide / 4) + 0x47;
            }
            g_ChocoboBetGridRecords2[col][row].x0 = g_ChocoboBetGridRecords1[col][row].x0;
            g_ChocoboBetGridRecords2[col][row].x1 = g_ChocoboBetGridRecords1[col][row].x1;
            g_ChocoboBetGridRecords2[col][row].x2 = g_ChocoboBetGridRecords1[col][row].x2;
            g_ChocoboBetGridRecords2[col][row].x3 = g_ChocoboBetGridRecords1[col][row].x3;
            g_ChocoboBetGridRecords2[col][row].y0 = g_ChocoboBetGridRecords1[col][row].y0;
            g_ChocoboBetGridRecords2[col][row].y1 = g_ChocoboBetGridRecords1[col][row].y1;
            g_ChocoboBetGridRecords2[col][row].y2 = g_ChocoboBetGridRecords1[col][row].y2;
            g_ChocoboBetGridRecords2[col][row].y3 = g_ChocoboBetGridRecords1[col][row].y3;
            Mini_ChocoboEmitSpriteBatchCornerQuad((ChocoboSpriteRecord *)&g_ChocoboBetGridRecords1[col][row]);
            if (g_ChocoboUiContext != 0) {
                Mini_ChocoboEmitInsetRect((ChocoboSpriteRecord *)&g_ChocoboBetGridRecords1[col][row]);
            }
            Mini_ChocoboEmitSpriteBatchCornerQuad((ChocoboSpriteRecord *)&g_ChocoboBetGridRecords2[col][row]);
            if ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].showPrize != 0) {
                g_ChocoboBetGridRecords0[col][row].x0 = g_ChocoboBetGridRecords1[col][row].x0;
                g_ChocoboBetGridRecords0[col][row].x1 = g_ChocoboBetGridRecords1[col][row].x1;
                g_ChocoboBetGridRecords0[col][row].x2 = g_ChocoboBetGridRecords1[col][row].x2;
                g_ChocoboBetGridRecords0[col][row].x3 = g_ChocoboBetGridRecords1[col][row].x3;
                g_ChocoboBetGridRecords0[col][row].y0 = g_ChocoboBetGridRecords1[col][row].y0;
                g_ChocoboBetGridRecords0[col][row].y1 = g_ChocoboBetGridRecords1[col][row].y1;
                g_ChocoboBetGridRecords0[col][row].y2 = g_ChocoboBetGridRecords1[col][row].y2;
                g_ChocoboBetGridRecords0[col][row].y3 = g_ChocoboBetGridRecords1[col][row].y3;
                g_ChocoboBetGridRecords0[col][row].v = (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].tier * 0x22;
                switch ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[col][row].tier) {
                case CHOCOBO_BET_TIER_HIGH:
                    g_ChocoboBetGridRecords0[col][row].fv = 0.27f;
                    break;
                case CHOCOBO_BET_TIER_MAX:
                    g_ChocoboBetGridRecords0[col][row].fv = 0.53f;
                    break;
                default:
                    g_ChocoboBetGridRecords0[col][row].fv = 0.0f;
                }
                Mini_ChocoboEmitSpriteBatchCornerQuad((ChocoboSpriteRecord *)&g_ChocoboBetGridRecords0[col][row]);
            }
        }
    }
}
/*
 * Resets chocobo result state, sound commands, and determines place winners.
 */
// FUNCTION: FF7 0x00778a3c
void __cdecl Mini_ChocoboRaceBeginResultScreen(void)
{
    unsigned short i;

    g_ChocoboBetCursorHighlight = 0xFFFFFFFF;
    g_ChocoboResultTimer = 0;
    g_pChocoboSoundCommand->soundCommand = SOUND_MUSIC_VOLUME_TRANS;
    g_pChocoboSoundCommand->soundArg = 0x1E;
    g_pChocoboSoundCommand->soundParam1 = 0x1E;
    SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, g_pChocoboSoundCommand->soundParam1, 0, 0, 0, 0, 0, 0);
    Mini_ChocoboRaceSendSoundCommand23();
    g_ChocoboFadeStep = 0xFFFFFFF0;
    g_ChocoboFadeLevel = 0xFF;
    g_ChocoboBetClearedWord = 0;
    g_pChocoboSoundCommand->soundCommand = SOUND_MUSIC_PLAY;
    g_pChocoboSoundCommand->soundArg = 0;
    SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, 0, 0, 0, 0, 0, 0, 0);
    for (i = 0; i < 6; i++) {
        if (g_ChocoboRacers[i].place == 1) {
            g_ChocoboWinningPairA = i;
            g_ChocoboFirstPlaceRacer = g_ChocoboWinningPairA;
        }
        if (g_ChocoboRacers[i].place == 2) {
            g_ChocoboWinningPairB = i;
        }
    }
    if (g_ChocoboWinningPairA > g_ChocoboWinningPairB) {
        i = (short)g_ChocoboWinningPairA;
        g_ChocoboWinningPairA = g_ChocoboWinningPairB;
        g_ChocoboWinningPairB = i;
    }
    for (i = 0; i < 16; i++) {
        if (g_ChocoboWinningPairA == g_ChocoboPairResultGridMap[i].stateA && g_ChocoboWinningPairB == g_ChocoboPairResultGridMap[i].stateB) {
            break;
        }
    }
    if (i == 16) {
        i = 0;
    }
    g_ChocoboBetGridCol = g_ChocoboPairResultGridMap[i].resultA;
    g_ChocoboBetGridRow = g_ChocoboPairResultGridMap[i].resultB;
}
/*
 * Updates chocobo race result screen display, racer rankings, and transition pacing.
 */
// FUNCTION: FF7 0x00778c5d
void __cdecl Mini_ChocoboRaceUpdateResultScreen(void)
{
    int unusedValue; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int rank;
    int rowIdx;
    int column;
    int laneIndex;
    int yCell;
    int cellXIdx;
    int xIdx;
    int betX;
    int yIdx;
    int betY;
    int unused; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */

    g_ChocoboSubmittedRecordCount = 0;
    Mini_ChocoboRaceUpdateBetGridCells(0);
    for (rank = 0; rank < 6; rank++) {
        for (laneIndex = 0; laneIndex < 6; laneIndex++) {
            if (g_ChocoboRacers[laneIndex].place == rank + 1) {
                Mini_ChocoboDrawEncodedText((int)&g_ChocoboRacers[laneIndex].nameText, 7, 220, g_ChocoboBetGridRows[rank]);
                g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].x2 = 298;
                g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].x0 = 298;
                g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].x3 = 314;
                g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].x1 = 314;
                g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].y2 = (short)g_ChocoboBetGridRows[rank];
                g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].y0 = g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].y2;
                g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].y3 = g_ChocoboBetGridRows[rank] + 16;
                g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].y1 = g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane].y3;
                Mini_ChocoboEmitSpriteBatchQuad((ChocoboSpriteRecord *)&g_ChocoboResultDisplaySpriteRecords.sprites[g_ChocoboRacers[laneIndex].lane]);
                g_ChocoboSubmittedRecordCount++;
            }
        }
    }
    if (g_ChocoboResultTimer == 10) {
        g_pChocoboSoundCommand->soundCommand = SOUND_SFX_PLAY_CH1;
        g_pChocoboSoundCommand->soundArg = 0x40;
        g_pChocoboSoundCommand->soundParam1 = 0x84;
        SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, g_pChocoboSoundCommand->soundParam1, 0, 0, 0, 0, 0, 0);
    }
    if (g_ChocoboResultTimer == 10) {
        for (rowIdx = 0; rowIdx < 3; rowIdx++) {
            for (column = 0; column < 5; column++) {
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[column][rowIdx].mode = (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[column][rowIdx].face != 0 ? CHOCOBO_BET_CELL_MODE_TURN_TO_FRONT : CHOCOBO_BET_CELL_MODE_TURN_TO_BACK;
            }
        }
    }
    if (g_ChocoboResultTimer == 30 && g_ChocoboPlayerRides != 0 && g_ChocoboFirstPlaceRacer != g_ChocoboRacers[0].lane) {
        for (yCell = 0; yCell < 3; yCell++) {
            for (cellXIdx = 0; cellXIdx < 5; cellXIdx++) {
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[cellXIdx][yCell].mode = CHOCOBO_BET_CELL_MODE_TURN_TO_FRONT;
            }
        }
    }
    if (g_ChocoboResultTimer == 110) {
        for (yIdx = 0; yIdx < 3; yIdx++) {
            for (xIdx = 0; xIdx < 5; xIdx++) {
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[xIdx][yIdx].mode = (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[xIdx][yIdx].face != 0 ? CHOCOBO_BET_CELL_MODE_TURN_TO_FRONT : CHOCOBO_BET_CELL_MODE_TURN_TO_BACK;
            }
        }
    }
    if (g_ChocoboResultTimer == 115) {
        for (betY = 0; betY < 3; betY++) {
            for (betX = 0; betX < 5; betX++) {
                (*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[betX][betY].showPrize = 0xFF;
            }
        }
        if ((*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[g_ChocoboBetGridCol][g_ChocoboBetGridRow].face != 0) {
            gSavemap.chocoboBetPrize = (char)g_ChocoboBetPrizeSaveIds[(*(struct ChocoboBetCell (*)[5][3])&g_ChocoboBetGrid)[g_ChocoboBetGridCol][g_ChocoboBetGridRow].prize];
        }
        gSavemap.chocoboRacePlace = g_ChocoboRacers[0].place - 1;
    }
    g_ChocoboResultTimer++;
    g_ChocoboFrameCounter++;
    g_ChocoboBetScreenState += 2;
    Mini_ChocoboPackInputLatches();
    if ((int)g_ChocoboPackedInputLatches != g_ChocoboPrevInputLatch && (g_ChocoboPackedInputLatches & (INPUT_START | INPUT_TRIANGLE | INPUT_CIRCLE | INPUT_CROSS | INPUT_SQUARE)) != 0 && g_ChocoboResultTimer >= 160) {
        g_ChocoboFadeStep = 16;
    }
    if (g_ChocoboFadeLevel > 255 && g_ChocoboFadeStep > 0) {
        g_ChocoboFadeStep = 0;
        g_pChocoboSoundCommand->soundCommand = SOUND_MUSIC_VOLUME_TRANS;
        g_pChocoboSoundCommand->soundArg = 0x1E;
        g_pChocoboSoundCommand->soundParam1 = 0x1E;
        SoundDispatchCommand((short)g_pChocoboSoundCommand->soundCommand, g_pChocoboSoundCommand->soundArg, g_pChocoboSoundCommand->soundParam1, 0, 0, 0, 0, 0, 0);
        g_ChocoboRacePhase = CHOCOBO_RACE_PHASE_EXIT;
    }
    if (g_ChocoboRacePhase == CHOCOBO_RACE_PHASE_RESULT_SCREEN) {
        Mini_ChocoboEmitSpriteObject((struct ChocoboSpriteObject *)&g_ChocoboUiSpriteRecord);
        Mini_ChocoboEmitSpriteObject((struct ChocoboSpriteObject *)&g_ChocoboSpriteQueueRequest);
        for (rank = 0; rank < 9; rank++) {
            Mini_ChocoboEmitSpriteBatchQuad(&g_ChocoboResultScreenPanels[rank]);
            g_ChocoboSubmittedRecordCount++;
        }
        for (rank = 0; rank < 11; rank++) {
            Mini_ChocoboEmitSpriteBatchQuad(&g_ChocoboResultScreenLabels[rank]);
            g_ChocoboSubmittedRecordCount++;
        }
        g_ChocoboResultLayout[g_ChocoboWinningPairA].screenY = 213;
        g_ChocoboResultLayout[g_ChocoboWinningPairA].rowHeight = 10;
        Mini_ChocoboEmitSpriteBatchQuad((ChocoboSpriteRecord *)&g_ChocoboResultLayout[g_ChocoboWinningPairA]);
        g_ChocoboSubmittedRecordCount++;
        g_ChocoboResultLayout[g_ChocoboWinningPairB].screenY = 243;
        g_ChocoboResultLayout[g_ChocoboWinningPairB].rowHeight = 10;
        Mini_ChocoboEmitSpriteBatchQuad((ChocoboSpriteRecord *)&g_ChocoboResultLayout[g_ChocoboWinningPairB]);
        g_ChocoboSubmittedRecordCount++;
        g_ChocoboSubmittedRecordCount++;
        Mini_ChocoboRaceDrawBetGridLegend();
        Mini_ChocoboRaceUpdateFadeOverlay();
        Mini_ChocoboDrawFrame();
    }
}
/*
 * Renders prize names and icons for the betting grid legend display.
 */
// FUNCTION: FF7 0x007792cd
void __cdecl Mini_ChocoboRaceDrawBetGridLegend(void)
{
    int i;

    Mini_ChocoboDrawEncodedText((g_ChocoboBetPrizes[0] << 4) + (int)g_ChocoboRacePrizeNames, 0xE, 37, 172);
    Mini_ChocoboDrawEncodedText((g_ChocoboBetPrizes[1] << 4) + (int)g_ChocoboRacePrizeNames, 0xE, 37, 192);
    Mini_ChocoboDrawEncodedText((g_ChocoboBetPrizes[2] << 4) + (int)g_ChocoboRacePrizeNames, 0xE, 37, 212);
    for (i = 0; i < 3; i++) {
        ((struct ChocoboQuadSprite *)&g_ChocoboHudLayoutEntries)[i].x2 = 15;
        ((struct ChocoboQuadSprite *)&g_ChocoboHudLayoutEntries)[i].x0 = 15;
        g_ChocoboHudLayoutEntries[i].posX = i * 21 + 169;
        g_ChocoboHudLayoutEntries[i].prevPosX = g_ChocoboHudLayoutEntries[i].posX;
        ((struct ChocoboQuadSprite *)&g_ChocoboHudLayoutEntries)[i].x3 = 31;
        ((struct ChocoboQuadSprite *)&g_ChocoboHudLayoutEntries)[i].x1 = 31;
        g_ChocoboHudLayoutEntries[i].posY = i * 21 + 185;
        g_ChocoboHudLayoutEntries[i].prevPosY = g_ChocoboHudLayoutEntries[i].posY;
        Mini_ChocoboEmitSpriteBatchQuad((ChocoboSpriteRecord *)&((struct ChocoboQuadSprite *)&g_ChocoboHudLayoutEntries)[i]);
        g_ChocoboSubmittedRecordCount++;
    }
}
/*
 * Draws encoded string with scaling mode coordinate adjustments.
 */
// FUNCTION: FF7 0x0077941b
void __cdecl Mini_ChocoboDrawEncodedText(int encodedText, int reserved, int x, int y)
{
    if (g_ChocoboUiScalingMode == 2) {
        Menu_DrawEncodedString2x(x << 1, y * 2 + 8, (unsigned char *)encodedText, 7, 0.44f);
    } else {
        Menu_DrawEncodedString1x(x, y + 4, (unsigned char *)encodedText, 7, 0.44f);
    }
}
/*
 * Updates screen fade level and submits black fullscreen fade rectangle.
 */
// FUNCTION: FF7 0x0077946a
void __cdecl Mini_ChocoboRaceUpdateFadeOverlay(void)
{
    if (g_ChocoboFadeLevel != 0) {
        g_ChocoboFadeQuadData.newFade = (char)g_ChocoboFadeLevel;
        g_ChocoboFadeQuadData.midFade = g_ChocoboFadeQuadData.newFade;
        g_ChocoboFadeQuadData.oldFade = g_ChocoboFadeQuadData.midFade;
        Mini_ChocoboEmitBlackSpriteRect((struct ChocoboBlackSpriteRect *)&g_ChocoboFadeQuadData);
    }
    g_ChocoboFadeLevel += g_ChocoboFadeStep;
    if (g_ChocoboFadeLevel < 0) {
        g_ChocoboFadeLevel = 0;
        g_ChocoboFadeStep = 0;
    } else if (g_ChocoboFadeLevel > 256) {
        g_ChocoboFadeLevel = 256;
    }
}
} /* extern "C" */

extern "C" {

struct ChocoboHudLayoutEntry;
// GLOBAL: FF7 0x0097a4f8
unsigned char g_ChocoboBetScreenLabels2x[780] EXE_DATA;
unsigned char g_rawData_0097a804[4] = {0x00, 0x00, 0xe4, 0x42};
// GLOBAL: FF7 0x0097a808
unsigned char g_rawData_0097a808[8] EXE_DATA;
// GLOBAL: FF7 0x0097a810
unsigned char g_ChocoboResultScreenLabels2x[780] EXE_DATA;
unsigned char g_rawData_0097ab1c[4] = {0x00, 0x00, 0xc0, 0x41};
// GLOBAL: FF7 0x0097ab20
unsigned char g_rawData_0097ab20[8] EXE_DATA;
// GLOBAL: FF7 0x0097ab28
unsigned char g_ChocoboBetRacerSprites2x[420] EXE_DATA;
unsigned char g_rawData_0097accc[4] = {0x00, 0x00, 0x20, 0x42};
// GLOBAL: FF7 0x0097acd0
unsigned char g_rawData_0097acd0[8] EXE_DATA;
// GLOBAL: FF7 0x0097acd8
unsigned char g_ChocoboBetScreenLabels1x[708] EXE_DATA;
unsigned char g_rawData_0097af9c[4] = {0x00, 0x00, 0x00, 0x42};
// GLOBAL: FF7 0x0097afa0
unsigned char g_rawData_0097afa0[8] EXE_DATA;
// GLOBAL: FF7 0x0097afa8
unsigned char g_ChocoboResultScreenLabels1x[780] EXE_DATA;
unsigned char g_rawData_0097b2b4[4] = {0x00, 0x00, 0x40, 0x41};
// GLOBAL: FF7 0x0097b2b8
unsigned char g_rawData_0097b2b8[8] EXE_DATA;
// GLOBAL: FF7 0x0097b2c0
unsigned char g_ChocoboBetRacerSprites1x[420] EXE_DATA;
unsigned char g_rawData_0097b464[4] = {0x00, 0x00, 0xa0, 0x41};
// GLOBAL: FF7 0x0097b468
unsigned char g_rawData_0097b468[8] EXE_DATA;
// GLOBAL: FF7 0x0097b470
struct ChocoboPairResult g_ChocoboPairResultGridMap[15] EXE_DATA;
// GLOBAL: FF7 0x0097b4e8
int g_ChocoboUiSpriteRecord[18] EXE_DATA;
// GLOBAL: FF7 0x0097b530
int g_ChocoboSpriteQueueRequest[18] EXE_DATA;
// clang-format on
// The three 72-byte sprite templates.
// clang-format off
// Complete 72-byte sprite template, copied by aggregate assignment.
// GLOBAL: FF7 0x0097b578
int g_ChocoboDigitSprite2x0To6[18] EXE_DATA = {0, 0, ((int)&g_FieldModelLightCaches[12].lightCache[0x6fac]), 0, 0, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0, 0, 0, 0x00000000, 0, 0, 0, 0, 0x00000000};

// Complete 72-byte sprite template, copied by aggregate assignment.
// GLOBAL: FF7 0x0097b5c0
int g_ChocoboDigitSprite2x7To9[18] EXE_DATA;

// Complete 72-byte sprite template, copied by aggregate assignment.
// GLOBAL: FF7 0x0097b608
int g_ChocoboDigitSprite1x[18] EXE_DATA;
// The chocobo result screen's six 72-byte sprite records: chocobo_bet_and_result_screens.cpp
// writes the position and corner fields of record i and submits record i of this array.
// GLOBAL: FF7 0x0097b650
ChocoboResultSpriteTable g_ChocoboResultDisplaySpriteRecords EXE_DATA;
// GLOBAL: FF7 0x0097b800
unsigned char g_ChocoboResultRacerSprites2x[420] EXE_DATA;
unsigned char g_rawData_0097b9a4[4] = {0x00, 0x00, 0x20, 0x42};
// GLOBAL: FF7 0x0097b9a8
unsigned char g_rawData_0097b9a8[8] EXE_DATA;
// GLOBAL: FF7 0x0097b9b0
unsigned char g_ChocoboResultRacerSprites1x[420] EXE_DATA;
unsigned char g_rawData_0097bb54[4] = {0x00, 0x00, 0xa0, 0x41};
// GLOBAL: FF7 0x0097bb58
unsigned char g_rawData_0097bb58[8] EXE_DATA;
// GLOBAL: FF7 0x0097bb60
int g_ChocoboBetPrizeSaveIds[24] EXE_DATA;
// GLOBAL: FF7 0x0097bbc0
struct ChocoboHudLayoutEntry g_ChocoboHudLayoutEntries[3] EXE_DATA;
// GLOBAL: FF7 0x0097bc98
unsigned char g_ChocoboResultScreenPanels2x[636] EXE_DATA;
unsigned char g_rawData_0097bf14[4] = {0x00, 0x00, 0x2e, 0x43};
// GLOBAL: FF7 0x0097bf18
unsigned char g_rawData_0097bf18[8] EXE_DATA;
// GLOBAL: FF7 0x0097bf20
unsigned char g_ChocoboResultScreenPanels1x[636] EXE_DATA;
unsigned char g_rawData_0097c19c[4] = {0x00, 0x00, 0x2e, 0x43};
// GLOBAL: FF7 0x0097c1a0
unsigned char g_rawData_0097c1a0[8] EXE_DATA;
// GLOBAL: FF7 0x0097c1a8
unsigned char g_ChocoboBetScreenPanels2x[708] EXE_DATA;
unsigned char g_rawData_0097c46c[4] = {0x00, 0x00, 0x2e, 0x43};
// clang-format off
// GLOBAL: FF7 0x0097c470
unsigned char g_rawData_0097c470[8] EXE_DATA;
// clang-format on
// clang-format on
// Data-only object: it holds the chocobo HUD layouts and sprite templates and has no code.
} /* extern "C" */
