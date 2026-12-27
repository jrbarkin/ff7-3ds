// src/ff7/submarine/sub_record_update_and_draw.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: Updates the submarine object records (angles, timed effect slots, activation flags),
//   fills the route tables, and draws record outlines and projected strip batches. Its .data is
//   0x00987018..0x0098A6E8: its own three words, the HUD's initialized globals and the working level
//   block. sub_module_lifecycle.obj references g_SubmarineWorkingLevelParams (0x009884F8) first,
//   then g_SubmarineEffectActive, then the HUD code, so the member that holds 0x009884F8 loads
//   right after the lifecycle member and is this one (its .text 0x0078CBD0 precedes the HUD's).

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/types/graphics.h"
#include "ff7/api/submarine.h"
#include "lib/api/graphics.h"
#include "ff7/types/submarine.h"
#include "ff7/enums/submarine.h"
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <mmsystem.h>
#include "ff7/gte.h"

extern "C" {

#pragma intrinsic(abs)
// clang-format off
// GLOBAL: FF7 0x00987018
int g_SubmarinePitchThresholdLow = 2560;
// GLOBAL: FF7 0x0098701c
int g_SubmarinePitchThresholdHigh = 2896;
// The zero word 0x00987024 is its grown extent: an 8-byte object keeps the next definition at 0x00987028.
// GLOBAL: FF7 0x00987020
int g_SubmarineEffectActive[2] EXE_DATA;
// GLOBAL: FF7 0x00987028
int g_SubmarineHudScale = 96;
// GLOBAL: FF7 0x0098702c
int g_SubmarineHudFlag = 1;
// sub_module_lifecycle.cpp clears and this TU tests): grouped in one struct so the trailing zero words stay in .data.
// GLOBAL: FF7 0x00987030
struct SubmarineHudParams g_SubmarineHudParams EXE_DATA;
// Submarine HUD range pair (1024, 1000) stored as two 16-bit shorts at 0x0098703C.
// GLOBAL: FF7 0x0098703c
struct SubmarineHudRange g_SubmarineHudRange = {1024, 1000};
// GLOBAL: FF7 0x00987040
int g_SubmarineHudOffset = 512;
// GLOBAL: FF7 0x00987044
int g_SubmarineHudOrigin = (-128);
// The camera fields 0x987048..0x987058: the shorts 0x987048 and 0x98704C with the zero short after each
// (0x98704A/0x98704E), the int 0x987050 and the shorts 0x987054/0x987056; the zero ones were shadow
// COMMONs. One 16-byte definition (s14 round): VC5 starts an object of 8 bytes or more 8-aligned.
// GLOBAL: FF7 0x00987048
struct SubmarineHudConfig g_SubmarineScreenShake EXE_DATA;
// 30-byte HUD atlas coordinate template copied at submarine mission start.
// GLOBAL: FF7 0x00987058
unsigned char g_SubmarineHudAtlasCoords[32] EXE_DATA;
// GLOBAL: FF7 0x00987078
SubmarineState g_SubmarineState EXE_DATA;
// GLOBAL: FF7 0x00987408
struct SubmarineRadialOffset g_SubmarineOffsetTable[6] EXE_DATA;
// GLOBAL: FF7 0x00987438
unsigned char g_SubmarineIndexTable[32] EXE_DATA;
// GLOBAL: FF7 0x00987458
unsigned char g_SubmarinePointColors[32] EXE_DATA;
// GLOBAL: FF7 0x00987478
extern "C" unsigned char g_SubmarineConnectorColor0[4] = {0xc0, 0xc0, 0xc0, 0x7f};
extern "C" unsigned char g_rawData_0098747c[4] = {0x60, 0x60, 0x60, 0x7f};
// GLOBAL: FF7 0x00987480
extern "C" {
unsigned char g_rawData_00987480[72] EXE_DATA;
}
// GLOBAL: FF7 0x009874c8
unsigned char g_SubmarineConnectorColor1[4] = {0xc0, 0xc0, 0xc0, 0x7f};
extern "C" unsigned char g_rawData_009874cc[4] = {0x00, 0x60, 0x60, 0x7f};
// GLOBAL: FF7 0x009874d0
extern "C" { unsigned char g_rawData_009874d0[16] EXE_DATA; }
// GLOBAL: FF7 0x009874e0
int g_SubmarineTorpedoLaunchOffsetFactor = 16;
// GLOBAL: FF7 0x009874e4
int g_SubmarineTorpedoForwardOffsetFactor = 4;
// GLOBAL: FF7 0x009874e8
int g_SubmarineTorpedoInitialSpeed = 16;
// The working map.
// clang-format off
// GLOBAL: FF7 0x009874f0
unsigned char g_SubmarineWorkingMap[4097] EXE_DATA;
// clang-format on

// The working level record 0x9884F8..0x988CF8 (SubmarineLevelBlock's layout), in pieces.
// GLOBAL: FF7 0x009884f8
int g_SubmarineWorkingLevelParams[3] EXE_DATA;
// GLOBAL: FF7 0x00988504
int g_SubmarineWorkingLevelLimit = 350;
// clang-format off
// GLOBAL: FF7 0x00988508
unsigned char g_rawData_00988508[8] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00988510
int g_SubmarineWorkingLevelAngles[2] EXE_DATA;
// clang-format off
unsigned char g_rawData_00988518[4] = {0x00, 0x02, 0x00, 0x00};
// clang-format on
// GLOBAL: FF7 0x0098851c
int g_SubmarineWorkingLevelStep = 16384;
// clang-format off
// GLOBAL: FF7 0x00988520
unsigned char g_SubmarineWorkingLevelVector[8] EXE_DATA;
// GLOBAL: FF7 0x00988528
unsigned char g_rawData_00988528[24] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00988540
int g_SubmarineWorkingLevelDepth = 12288;
unsigned char g_rawData_00988544[4] = {0x01, 0x00, 0x00, 0x00};
// clang-format off
// GLOBAL: FF7 0x00988548
unsigned char g_rawData_00988548[484] EXE_DATA;
unsigned char g_rawData_0098872c[4] = {0xec, 0xff, 0xff, 0xff};
// GLOBAL: FF7 0x00988730
unsigned char g_rawData_00988730[32] EXE_DATA;
// GLOBAL: FF7 0x00988750
unsigned char g_rawData_00988750[1448] EXE_DATA;
// clang-format on

// The working route table, the model descriptors and the LUTs. Both biased LUT zero-index paths read the adjacent object before the LUT: g_SubmarineWorkingLevelRouteTable's last
// record for g_SubmarineModelIndicesA[-64], g_SubmarineModelIndicesA's tail for g_SubmarineModelIndicesB[-64].
// GLOBAL: FF7 0x00988cf8
int g_SubmarineWorkingLevelRouteTable[128][8] EXE_DATA;
// GLOBAL: FF7 0x00989cf8
SubmarineModelDescriptor g_SubmarineModelDescriptors[4] EXE_DATA = {
    {&g_SubmarineEndingTable3, &g_SubmarineEndingTable4, &g_SubmarineEndingTable7, 0},
    {&g_SubmarineEndingTable3, &g_SubmarineEndingTable4, &g_SubmarineEndingTable6, 0},
    {&g_SubmarineEndingTable0, &g_SubmarineEndingTable1, &g_SubmarineEndingTable2, 0},
    {&g_SubmarineEndingTable3, &g_SubmarineEndingTable4, &g_SubmarineEndingTable5, 0},
};
// GLOBAL: FF7 0x00989d38
short g_SubmarineModelBoundMinX = -8;
// GLOBAL: FF7 0x00989d3c
short g_SubmarineModelBoundMaxX = 8;
// GLOBAL: FF7 0x00989d40
short g_SubmarineModelBoundMinY = -8;
// GLOBAL: FF7 0x00989d44
short g_SubmarineModelBoundMaxY = 8;
// GLOBAL: FF7 0x00989d48
int g_SubmarineModelColorMask = 0x00FFFFFF;
// GLOBAL: FF7 0x00989d4c
int g_SubmarineModelParamA = 896;
// GLOBAL: FF7 0x00989d50
int g_SubmarineModelParamB = 1156;
// The square-root table of the fixed-point vector normalisers (Submarine_NormalizeVectorInPlace,
// Submarine_NormalizeVectorFixed and the distance code): entry n - 64 is 4096 * sqrt(n / 64) for a
// squared length normalised into 64..255 (4096 .. 8175). Not model indices, whatever the name says.
// GLOBAL: FF7 0x00989d58
unsigned short g_SubmarineModelIndicesA[192] EXE_DATA;
// The reciprocal square-root table beside it: entry n - 64 is 4096 / sqrt(n / 64) (4096 .. 2052),
// the factor the normalisers scale each component by. Its name is kept for the same reason.
// GLOBAL: FF7 0x00989ed8
unsigned short g_SubmarineModelIndicesB[192] EXE_DATA;

// clang-format off
// GLOBAL: FF7 0x0098a058
unsigned char g_rawData_0098a058[332] EXE_DATA;
// GLOBAL: FF7 0x0098a1a8
unsigned char g_SubmarineModelVertexData[1344] EXE_DATA;
// clang-format on

#pragma intrinsic(strcpy, strcat)

void __cdecl Submarine_BuildProjectedStripBatches(void);

// Scans twelve 112-byte submarine records and processes those with either low activation flag set.
// Forms target-minus-position shifted right 12 in a shared data block, normalizes it and derives a
// perpendicular using fixed-point cross products against up to three fallback reference vectors.
// Computes horizontal magnitude through the bit-count helper and lookup table, derives pitch and
// yaw with Submarine_Atan2Fixed and clears roll; reads the installed rotation matrix pointer but
// does not use it.
// FUNCTION: FF7 0x0078cbd0
void __cdecl Submarine_ComputeRecordPitchYaw(void)
{
    struct {
        int leadingBits;
        int scaleShift;
        int squaredZ;
        int horizontal;
        VECTOR cross;
        int offsetZ;
        SubmarineRelativeRecord *relRecord;
        VECTOR fallback;
        int offsetY;
        VECTOR direction;
        int offsetX;
        SubmarineContactRecord *modelData;
        PsxMatrix *rotMatrix;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    frame.rotMatrix = GetInstalledRotMatrixPtr();
    frame.relRecord = (SubmarineRelativeRecord *)Gfx_GetPsxScratchpadPtr(0);
    frame.modelData = (SubmarineContactRecord *)&g_SubmarineModelVertexData;
    do {
        if ((frame.modelData->flags & 3) == 0) { /* empty first arm: lib/codegen.h */
        } else {
            frame.relRecord->offset.x = (frame.modelData->timedKey->waypointX - frame.modelData->posX) >> 12;
            frame.relRecord->offset.y = (frame.modelData->timedKey->waypointY - frame.modelData->posY) >> 12;
            frame.relRecord->offset.z = (frame.modelData->timedKey->waypointZ - frame.modelData->posZ) >> 12;
            Submarine_NormalizeVectorInPlace(&frame.relRecord->offset);
            frame.direction.vx = frame.relRecord->offset.x;
            frame.direction.vy = frame.relRecord->offset.y;
            frame.direction.vz = frame.relRecord->offset.z;
            frame.fallback.vx = g_SubmarineUpVectorX;
            frame.fallback.vy = g_SubmarineUpVectorY;
            frame.fallback.vz = g_SubmarineUpVectorZ;
            CrossProductFixed12(&frame.direction, &frame.fallback, &frame.cross);
            frame.relRecord->side.x = frame.cross.vx;
            frame.relRecord->side.y = frame.cross.vy;
            frame.relRecord->side.z = frame.cross.vz;
            if (Submarine_NormalizeVectorInPlace(&frame.relRecord->side) == 0) {
                frame.fallback.vx = g_SubmarineState.copyVector;
                frame.fallback.vy = g_SubmarineState.copyVectorY;
                frame.fallback.vz = g_SubmarineState.copyVectorZ;
                CrossProductFixed12(&frame.direction, &frame.fallback, &frame.cross);
                frame.relRecord->side.x = frame.cross.vx;
                frame.relRecord->side.y = frame.cross.vy;
                frame.relRecord->side.z = frame.cross.vz;
                if (Submarine_NormalizeVectorInPlace(&frame.relRecord->side) == 0) {
                    frame.fallback.vx = g_SubmarineState.seedVector;
                    frame.fallback.vy = g_SubmarineState.seedVectorY;
                    frame.fallback.vz = g_SubmarineState.seedVectorZ;
                    CrossProductFixed12(&frame.direction, &frame.fallback, &frame.cross);
                    frame.relRecord->side.x = frame.cross.vx;
                    frame.relRecord->side.y = frame.cross.vy;
                    frame.relRecord->side.z = frame.cross.vz;
                    Submarine_NormalizeVectorInPlace(&frame.relRecord->side);
                }
            }
            frame.offsetX = frame.relRecord->offset.x;
            frame.offsetY = 0;
            frame.offsetZ = frame.relRecord->offset.z;
            frame.cross.vx = frame.offsetX * frame.offsetX;
            frame.cross.vz = frame.offsetZ * frame.offsetZ;
            frame.horizontal = frame.cross.vx;
            frame.squaredZ = frame.cross.vz;
            frame.horizontal += frame.squaredZ;
            frame.leadingBits = Bit_CountLeadingSignBits(frame.horizontal);
            frame.leadingBits = frame.leadingBits >> 1 << 1;
            frame.scaleShift = (0x1F - frame.leadingBits) / 2;
            if (frame.leadingBits == 0x20) {
                frame.horizontal = 0;
            }
            if (frame.leadingBits < 0x18) {
                frame.horizontal >>= 24 - frame.leadingBits;
            } else {
                frame.horizontal <<= frame.leadingBits - 0x18;
            }
            frame.horizontal = g_SubmarineModelIndicesA[frame.horizontal - 64] << frame.scaleShift >> 12;
            frame.modelData->angleC = -Submarine_Atan2Fixed(frame.relRecord->offset.y, frame.horizontal);
            frame.modelData->angleD = -Submarine_Atan2Fixed(frame.relRecord->side.z, frame.relRecord->side.x);
            frame.modelData->angleE = 0;
        }

        frame.modelData++;
    } while ((unsigned int)frame.modelData < (unsigned int)&g_SubmarineLevel0Map);
}
/* Fixed-point 2-argument arc tangent calculating angle in 0..4095 range. */
// FUNCTION: FF7 0x0078ce96
int __cdecl Submarine_Atan2Fixed(int x, int y)
{
    // These names place the four locals at the original VC5 stack offsets.
    int result;
    int absY;
    int xabs;
    int swap;

    result = 0;
    if (x < 0) {
        xabs = -x;
    } else {
        xabs = x;
    }
    if (y < 0) {
        absY = -y;
    } else {
        absY = y;
    }
    if (absY == 0) {
        if (xabs == 0) {
            return 0;
        }
        result = 0x400;
        /* goto kept: the original jumps to a stub after the function end that jumps on; falling out of the if jumps directly */
        goto signs;
    } else {
        swap = 0;
        if (xabs >= absY) {
            swap = absY;
            absY = xabs;
            xabs = swap;
            swap = 1;
        }
        result = ArcTangentFixed(xabs, absY);
        if (swap == 1) {
            result = 0x400 - result;
        }
    }
signs:
    if (y < 0) {
        result = 0x800 - result;
    }
    if (x < 0) {
        result = -result;
    }
    return result;
}

// Computes squared vector magnitude, derives its even normalization exponent, indexes two fixed
// tables and scales all three input components in place by the selected reciprocal-like factor and
// shift. Returns that factor; the second table-derived local value is computed but unused.
// FUNCTION: FF7 0x0078cf5e
int __cdecl Submarine_NormalizeVectorInPlace(SubmarineVec3Int *vector)
{
    int ySquared;
    int dstZPow;
    int unusedSpace; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
    int xSquared;
    int vx;
    int signFlags;
    int totalSq;
    int reciprocal;
    int expBits;
    int zComp;
    int vecY;

    vx = vector->x;
    vecY = vector->y;
    zComp = vector->z;
    xSquared = vx * vx;
    ySquared = vecY * vecY;
    dstZPow = zComp * zComp;
    totalSq = xSquared + ySquared + dstZPow;
    signFlags = Bit_CountLeadingSignBits(totalSq);
    signFlags = signFlags >> 1 << 1;
    expBits = ((0x1F - signFlags) / 2);
    if (signFlags == 0x20) {
        totalSq = 0;
    }
    if (signFlags < 0x18) {
        totalSq >>= 24 - signFlags;
    } else {
        totalSq <<= signFlags - 0x18;
    }
    reciprocal = g_SubmarineModelIndicesB[totalSq - 64];
    totalSq = g_SubmarineModelIndicesA[totalSq - 64];
    xSquared = vx * reciprocal;
    ySquared = vecY * reciprocal;
    dstZPow = zComp * reciprocal;
    totalSq = totalSq << expBits >> 12;
    vx = xSquared;
    vecY = ySquared;
    zComp = dstZPow;
    vector->x = vx >> expBits;
    vector->y = vecY >> expBits;
    vector->z = zComp >> expBits;
    return reciprocal;
}

// Updates twelve 0x70-byte submarine records. Active records turn pitch and heading toward their
// wrapped targets by signed steps of 4 and 8, recompute a fixed-point direction, move using
// current speed and approach target speed. Out-of-bounds movement clears motion bit 1 and sets bit
// 2, skipping all later processing for that record. Bit 32 records descend toward terrain, alter
// angles and position, then clear themselves and update counters. Computes waypoint distance,
// camera-relative distance, normalized direction and threshold flags through lookup tables;
// follows the next waypoint when close. Nonpositive health enters the terrain descent state.
// Otherwise services four timed effect slots, potentially initializes a free effect record among
// indices 16 through 31, maintains proximity-dependent state and timers, and decrements or rearms
// effect slots. The first free effect record terminates the search even when distance prevents
// initialization.
// FUNCTION: FF7 0x0078d092
void __cdecl Submarine_UpdateObjectRecords(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        int slotTimer;
        struct { unsigned char pad_to_4[0x4]; int timerIndex; };
        struct { unsigned char pad_to_8[0x8]; int rangeMargin; };
        struct { unsigned char pad_to_C[0xC]; int flightPosZ; };
        struct { unsigned char pad_to_10[0x10]; int flightPosX; };
        struct { unsigned char pad_to_14[0x14]; int flightIndex; };
        struct { unsigned char pad_to_18[0x18]; int slotIndex; };
        struct { unsigned char pad_to_1C[0x1C]; int dotResult; };
        struct { unsigned char pad_to_20[0x20]; int dirZ; };
        struct { unsigned char pad_to_24[0x24]; int dirY; };
        struct { unsigned char pad_to_28[0x28]; int dirX; };
        struct { unsigned char pad_to_2C[0x2C]; int playerLeadingBits; };
        struct { unsigned char pad_to_30[0x30]; int playerScaleShift; };
        struct { unsigned char pad_to_34[0x34]; int playerSquareZ; };
        struct { unsigned char pad_to_38[0x38]; int playerSquareY; };
        struct { unsigned char pad_to_3C[0x3C]; int playerDz; };
        struct { unsigned char pad_to_40[0x40]; int playerDy; };
        struct { unsigned char pad_to_44[0x44]; int playerDx; };
        struct { unsigned char pad_to_48[0x48]; int playerDistance; };
        struct { unsigned char pad_to_4C[0x4C]; int leadingBits; };
        struct { unsigned char pad_to_50[0x50]; int scaleShift; };
        struct { unsigned char pad_to_54[0x54]; int squareZ; };
        struct { unsigned char pad_to_58[0x58]; int squareY; };
        struct { unsigned char pad_to_5C[0x5C]; int distance; };
        struct { unsigned char pad_to_60[0x60]; int waypointDz; };
        struct { unsigned char pad_to_64[0x64]; int waypointDy; };
        struct { unsigned char pad_to_68[0x68]; int waypointDx; };
        struct { unsigned char pad_to_6C[0x6C]; int gridCell; };
        struct { unsigned char pad_to_70[0x70]; int terrainHeight; };
        struct { unsigned char pad_to_74[0x74]; int speedDelta; };
        struct { unsigned char pad_to_78[0x78]; int nextPosZ; };
        struct { unsigned char pad_to_7C[0x7C]; int nextPosY; };
        struct { unsigned char pad_to_80[0x80]; int nextPosX; };
        struct { unsigned char pad_to_84[0x84]; int speed; };
        struct { unsigned char pad_to_88[0x88]; short sinB; };
        struct { unsigned char pad_to_8C[0x8C]; short sinA; };
        struct { unsigned char pad_to_90[0x90]; short cosB; };
        struct { unsigned char pad_to_94[0x94]; short cosA; };
        struct { unsigned char pad_to_98[0x98]; int currentAngle; };
        struct { unsigned char pad_to_9C[0x9C]; int targetAngle; };
        struct { unsigned char pad_to_A0[0xA0]; int angleDelta; };
        struct { unsigned char pad_to_A4[0xA4]; int directionX; };
        struct { unsigned char pad_to_A8[0xA8]; int directionY; };
        struct { unsigned char pad_to_AC[0xAC]; int directionZ; };
        struct { unsigned char pad_to_B4[0xB4]; int recordIndex; };
        struct { unsigned char pad_to_B8[0xB8]; short dirShortX; };
        struct { unsigned char pad_to_BA[0xBA]; short dirShortY; };
        struct { unsigned char pad_to_BC[0xBC]; short dirShortZ; };
        struct { unsigned char pad_to_BE[0xBE]; short negDirShortX; };
        struct { unsigned char pad_to_C0[0xC0]; short negDirShortY; };
        struct { unsigned char pad_to_C2[0xC2]; short negDirShortZ; };
        struct { unsigned char pad_to_C4[0xC4]; short zeroA; };
        struct { unsigned char pad_to_C6[0xC6]; short zeroB; };
        struct { unsigned char pad_to_C8[0xC8]; short zeroC; };
        struct { unsigned char pad_to_D8[0xD8]; int vecZ; };
        struct { unsigned char pad_to_DC[0xDC]; int vecY; };
        struct { unsigned char pad_to_E0[0xE0]; int vecX; };
        struct { unsigned char pad_to_E4[0xE4]; SubmarineContactRecord *record; };
        struct { unsigned char pad_to_E8[0xE8]; int normScale; };
        struct { unsigned char pad_to_EC[0xEC]; int velocityX; };
        struct { unsigned char pad_to_F0[0xF0]; int velocityY; };
        struct { unsigned char pad_to_F4[0xF4]; int velocityZ; };
        struct { unsigned char pad_to_FC[0xFC]; int basisX; };
        struct { unsigned char pad_to_100[0x100]; int rightBasisY; };
        struct { unsigned char pad_to_104[0x104]; int rightBasisZ; };
        struct {
            unsigned char pad[268];
            VECTOR value;
        } product;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
#pragma pack(pop)

    frame.recordIndex = 0;
    frame.record = (SubmarineContactRecord *)&g_SubmarineModelVertexData;
    do {
        if ((frame.record->flags & 3) != 0) {
            frame.targetAngle = frame.record->angleC + 0x1000 & 0xFFF;
            frame.currentAngle = frame.record->angleA + 0x1000 & 0xFFF;
            frame.angleDelta = frame.targetAngle - frame.currentAngle;
            if (frame.angleDelta > 0x800) {
                frame.angleDelta -= 0x1000 /* 360 deg */;
            }
            if (frame.angleDelta < (-2048)) {
                frame.angleDelta += 0x1000 /* 360 deg */;
            }
            if (frame.angleDelta > 0) {
                frame.angleDelta = 4;
            } else if (frame.angleDelta < 0) {
                frame.angleDelta = 0xFFFFFFFC;
            }
            frame.currentAngle += frame.angleDelta;
            if (frame.currentAngle > 0x800) {
                frame.currentAngle -= 0x1000 /* 360 deg */;
            }
            if (frame.currentAngle < (-2048)) {
                frame.currentAngle += 0x1000 /* 360 deg */;
            }
            frame.record->angleA = (short)frame.currentAngle;
            frame.targetAngle = frame.record->angleD + 0x1000 & 0xFFF;
            frame.currentAngle = frame.record->angleB + 0x1000 & 0xFFF;
            frame.angleDelta = frame.targetAngle - frame.currentAngle;
            if (frame.angleDelta > 0x800) {
                frame.angleDelta -= 0x1000 /* 360 deg */;
            }
            if (frame.angleDelta < (-2048)) {
                frame.angleDelta += 0x1000 /* 360 deg */;
            }
            if (frame.angleDelta > 0) {
                frame.angleDelta = 8;
            } else if (frame.angleDelta < 0) {
                frame.angleDelta = 0xFFFFFFF8;
            }
            frame.currentAngle += frame.angleDelta;
            if (frame.currentAngle > 0x800) {
                frame.currentAngle -= 0x1000 /* 360 deg */;
            }
            if (frame.currentAngle < (-2048)) {
                frame.currentAngle += 0x1000 /* 360 deg */;
            }
            frame.record->angleB = (short)frame.currentAngle;
            frame.sinA = SinFixed(frame.record->angleA + 0x1000 & 0xFFF);
            frame.cosA = CosFixed(frame.record->angleA + 0x1000 & 0xFFF);
            frame.sinB = SinFixed(frame.record->angleB + 0x1000 & 0xFFF);
            frame.cosB = CosFixed(frame.record->angleB + 0x1000 & 0xFFF);
            frame.record->velocityX = frame.cosA * frame.sinB >> 12;
            frame.record->velocityY = -frame.sinA;
            frame.record->velocityZ = frame.cosA * frame.cosB >> 12;
        }
        if ((frame.record->flags & 1) != 0) {
            frame.speed = frame.record->speed;
            frame.nextPosX = frame.record->posX + (frame.record->velocityX * frame.speed >> 12);
            frame.nextPosY = frame.record->posY + (frame.record->velocityY * frame.speed >> 12);
            frame.nextPosZ = frame.record->posZ + (frame.record->velocityZ * frame.speed >> 12);
            if (frame.nextPosX < (-8388608) || (frame.nextPosX > 8388608 || (frame.nextPosY < 0 || (frame.nextPosY > 4194304 || (frame.nextPosZ < (-8388608) || frame.nextPosZ > 8388608))))) {
                frame.record->flags = frame.record->flags & 0xFFFFFFFE | 2;
                continue;
            }
            frame.record->posX = frame.nextPosX;
            frame.record->posY = frame.nextPosY;
            frame.record->posZ = frame.nextPosZ;
            frame.speedDelta = frame.record->timer - frame.speed;
            if (frame.speedDelta < -8 || frame.speedDelta > 8) {
                frame.speedDelta = frame.speedDelta / 8;
            } else if (frame.speedDelta > 0) {
                frame.speedDelta = 1;
            } else if (frame.speedDelta < 0) {
                frame.speedDelta = 0xFFFFFFFF;
            }
            frame.speed += frame.speedDelta;
            frame.record->speed = frame.speed;
        } else if ((frame.record->flags & 0x20) != 0) {
            frame.gridCell = ((0x800 - (frame.record->posZ >> 12)) / 64 << 6) + ((frame.record->posX >> 12) + 0x800) / 64;
            frame.terrainHeight = g_SubmarineGridCellTable[frame.gridCell].height << 12;
            if (frame.record->posY < frame.terrainHeight) {
                frame.record->posY += 2048;
                if (frame.record->angleA > (-768)) {
                    frame.record->angleA -= 4;
                }
                if (frame.record->heightOffset > (-768)) {
                    frame.record->heightOffset -= 4;
                    frame.record->posX += (frame.record->velocityX) / 4;
                    frame.record->posZ += (frame.record->velocityZ) / 4;
                }
            } else {
                frame.record->flags = 0;
                g_SubmarineEffectCount1++;
                g_SubmarineActiveSlotCount--;
            }
        }
        if ((frame.record->flags & 1) != 0) {
            frame.waypointDx = frame.record->timedKey->waypointX - frame.record->posX >> 12;
            frame.waypointDy = frame.record->timedKey->waypointY - frame.record->posY >> 12;
            frame.waypointDz = frame.record->timedKey->waypointZ - frame.record->posZ >> 12;
            frame.vecX = frame.waypointDx;
            frame.vecY = frame.waypointDy;
            frame.vecZ = frame.waypointDz;
            frame.product.value.vx = frame.vecX * frame.vecX;
            frame.product.value.vy = frame.vecY * frame.vecY;
            frame.product.value.vz = frame.vecZ * frame.vecZ;
            frame.distance = frame.product.value.vx;
            frame.squareY = frame.product.value.vy;
            frame.squareZ = frame.product.value.vz;
            frame.distance += frame.squareY;
            frame.distance += frame.squareZ;
            frame.leadingBits = Bit_CountLeadingSignBits(frame.distance);
            frame.leadingBits = frame.leadingBits >> 1 << 1;
            frame.scaleShift = (0x1F - frame.leadingBits) / 2;
            if (frame.leadingBits == 0x20) {
                frame.distance = 0;
            }
            if (frame.leadingBits < 0x18) {
                frame.distance >>= 24 - frame.leadingBits;
            } else {
                frame.distance <<= frame.leadingBits - 0x18;
            }
            frame.distance = g_SubmarineModelIndicesA[frame.distance - 64] << frame.scaleShift >> 12;
            frame.record->elapsed = frame.distance;
        }
        if ((frame.record->flags & 3) != 0) {
            frame.playerDx = frame.record->posX - g_SubmarineState.player.posX >> 12;
            frame.playerDy = frame.record->posY - g_SubmarineState.player.posY >> 12;
            frame.playerDz = frame.record->posZ - g_SubmarineState.player.posZ >> 12;
            frame.vecX = frame.playerDx;
            frame.vecY = frame.playerDy;
            frame.vecZ = frame.playerDz;
            frame.product.value.vx = frame.vecX * frame.vecX;
            frame.product.value.vy = frame.vecY * frame.vecY;
            frame.product.value.vz = frame.vecZ * frame.vecZ;
            frame.record->playerDx = (short)frame.playerDx;
            frame.record->playerDy = (short)frame.playerDy;
            frame.record->playerDz = (short)frame.playerDz;
            frame.playerDistance = frame.product.value.vx;
            frame.playerSquareY = frame.product.value.vy;
            frame.playerSquareZ = frame.product.value.vz;
            frame.playerDistance += frame.playerSquareY;
            frame.playerDistance += frame.playerSquareZ;
            frame.vecX = frame.playerDx;
            frame.vecY = frame.playerDy;
            frame.vecZ = frame.playerDz;
            frame.playerLeadingBits = Bit_CountLeadingSignBits(frame.playerDistance);
            frame.playerLeadingBits = frame.playerLeadingBits >> 1 << 1;
            frame.playerScaleShift = (0x1F - frame.playerLeadingBits) / 2;
            if (frame.playerLeadingBits == 0x20) {
                frame.playerDistance = 0;
            }
            if (frame.playerLeadingBits < 0x18) {
                frame.playerDistance >>= 24 - frame.playerLeadingBits;
            } else {
                frame.playerDistance <<= frame.playerLeadingBits - 0x18;
            }
            frame.normScale = g_SubmarineModelIndicesB[frame.playerDistance - 64];
            frame.playerDistance = g_SubmarineModelIndicesA[frame.playerDistance - 64];
            frame.product.value.vx = frame.vecX * frame.normScale;
            frame.product.value.vy = frame.vecY * frame.normScale;
            frame.product.value.vz = frame.vecZ * frame.normScale;
            frame.record->magnitude = frame.playerDistance << frame.playerScaleShift >> 12;
            frame.dirX = frame.product.value.vx;
            frame.dirY = frame.product.value.vy;
            frame.dirZ = frame.product.value.vz;
            frame.dirX >>= frame.playerScaleShift;
            frame.dirY >>= frame.playerScaleShift;
            frame.dirZ >>= frame.playerScaleShift;
            frame.dirShortX = frame.dirX & 0xFFFF;
            frame.dirShortY = frame.dirY & 0xFFFF;
            frame.dirShortZ = frame.dirZ & 0xFFFF;
            frame.negDirShortX = -frame.dirX & 0xFFFF;
            frame.negDirShortY = -frame.dirY & 0xFFFF;
            frame.negDirShortZ = -frame.dirZ & 0xFFFF;
            frame.zeroA = 0;
            frame.zeroB = 0;
            frame.zeroC = 0;
            frame.directionX = g_SubmarineState.directionX;
            frame.directionY = g_SubmarineState.directionY;
            frame.directionZ = g_SubmarineState.directionZ;
            frame.product.value.vx = frame.dirShortX * frame.directionX + frame.dirShortY * frame.directionY + frame.dirShortZ * frame.directionZ >> 12;
            frame.basisX = g_SubmarineState.rightBasisX;
            frame.rightBasisY = g_SubmarineState.rightBasisY;
            frame.rightBasisZ = g_SubmarineState.rightBasisZ;
            frame.velocityX = frame.record->velocityX;
            frame.velocityY = frame.record->velocityY;
            frame.velocityZ = frame.record->velocityZ;
            frame.dotResult = frame.product.value.vx;
            frame.product.value.vx = frame.dirShortX * frame.basisX + frame.dirShortY * frame.rightBasisY + frame.dirShortZ * frame.rightBasisZ >> 12;
            if (frame.dotResult < g_SubmarinePitchThresholdLow) {
                frame.record->flags &= 0xFFFFFFFB;
            } else {
                frame.record->flags |= 4;
            }
            frame.record->dotResultA = frame.dotResult;
            frame.dotResult = frame.product.value.vx;
            frame.product.value.vy = frame.negDirShortX * frame.velocityX + frame.negDirShortY * frame.velocityY + frame.negDirShortZ * frame.velocityZ >> 12;
            frame.record->dotResultB = frame.dotResult;
            frame.dotResult = frame.product.value.vy;
            if (frame.dotResult < g_SubmarinePitchThresholdHigh) {
                frame.record->flags &= 0xFFFFFFF7;
            } else {
                frame.record->flags |= 8;
            }
        }
        if ((frame.record->flags & 3) == 0) {
            continue;
        }
        {
            if (frame.record->slotWeight <= 0) {
                frame.record->flags = 0x20;
                frame.record->state = SUBMARINE_CONTACT_NONE;
                frame.record->frameCount = 0;
                frame.record->slotWeight = 0;
                g_SubmarineActiveSlotCount++;
            } else {
                if (frame.record->elapsed < frame.record->timedKey->time) {
                    frame.record->timedKey = frame.record->timedKey->nextKey;
                    frame.record->timer = frame.record->timedKey->timerValue;
                }
                if ((frame.record->flags & 8) != 0 && g_SubmarineEffectActive[0] != 0 && frame.record->state != 0) {
                    frame.slotIndex = 0;
                    do {
                        if (frame.record->effectSlots[frame.slotIndex] == SUBMARINE_LAUNCHER_READY) {
                            frame.flightIndex = 16;
                            do {
                                if (g_SubmarineFlightRecords[frame.flightIndex].state == SUBMARINE_FLIGHT_IDLE) {
                                    if (frame.record->magnitude < 512) {
                                        g_SubmarineFlightRecords[frame.flightIndex].posX = frame.record->posX;
                                        g_SubmarineFlightRecords[frame.flightIndex].posY = frame.record->posY;
                                        g_SubmarineFlightRecords[frame.flightIndex].posZ = frame.record->posZ;
                                        g_SubmarineFlightRecords[frame.flightIndex].shortPosX = frame.record->posX >> 12;
                                        g_SubmarineFlightRecords[frame.flightIndex].shortPosY = frame.record->posY >> 12;
                                        g_SubmarineFlightRecords[frame.flightIndex].shortPosZ = frame.record->posZ >> 12;
                                        g_SubmarineFlightRecords[frame.flightIndex].targetX = g_SubmarineState.player.posX;
                                        g_SubmarineFlightRecords[frame.flightIndex].targetY = g_SubmarineState.player.posY;
                                        g_SubmarineFlightRecords[frame.flightIndex].targetZ = g_SubmarineState.player.posZ;
                                        g_SubmarineFlightRecords[frame.flightIndex].angleA = frame.record->angleA;
                                        g_SubmarineFlightRecords[frame.flightIndex].angleB = frame.record->angleB;
                                        g_SubmarineFlightRecords[frame.flightIndex].heightOffset = frame.record->heightOffset;
                                        g_SubmarineFlightRecords[frame.flightIndex].speed = g_SubmarineWorkingLevelStep / 2;
                                        g_SubmarineFlightRecords[frame.flightIndex].stepsLeft = 48;
                                        g_SubmarineFlightRecords[frame.flightIndex].state = SUBMARINE_FLIGHT_HOMING;
                                        g_SubmarineFlightRecords[frame.flightIndex].target = (int)&g_SubmarineState.player;
                                        g_SubmarineFlightRecords[frame.flightIndex].timer = g_SubmarineTorpedoInitialSpeed;
                                        g_SubmarineFlightRecords[frame.flightIndex].flightPointPtrA = (int)&g_SubmarineFlightRecords[frame.flightIndex].shortPosX;
                                        g_SubmarineFlightRecords[frame.flightIndex].flightPointPtrB = (int)&g_SubmarineFlightRecords[frame.flightIndex].flightBValue;
                                        g_SubmarineFlightRecords[frame.flightIndex].flightPointPtrC = (int)&g_SubmarineFlightRecords[frame.flightIndex].flightCValue;
                                        g_SubmarineFlightRecords[frame.flightIndex].connectorPtrA = (int)&g_SubmarineFlightRecords[frame.flightIndex].connectorAValue;
                                        g_SubmarineFlightRecords[frame.flightIndex].connectorPtrB = (int)&g_SubmarineFlightRecords[frame.flightIndex].connectorBValue;
                                        frame.flightPosX = *(int *)&g_SubmarineFlightRecords[frame.flightIndex].shortPosX;
                                        frame.flightPosZ = *(int *)&g_SubmarineFlightRecords[frame.flightIndex].shortPosZ;
                                        g_SubmarineFlightRecords[frame.flightIndex].flightBValue = frame.flightPosX;
                                        g_SubmarineFlightRecords[frame.flightIndex].flightBParam = frame.flightPosZ;
                                        g_SubmarineFlightRecords[frame.flightIndex].flightCValue = frame.flightPosX;
                                        g_SubmarineFlightRecords[frame.flightIndex].flightCParam = frame.flightPosZ;
                                        g_SubmarineFlightRecords[frame.flightIndex].connectorAValue = frame.flightPosX;
                                        g_SubmarineFlightRecords[frame.flightIndex].connectorAParam = frame.flightPosZ;
                                        g_SubmarineFlightRecords[frame.flightIndex].connectorBValue = frame.flightPosX;
                                        g_SubmarineFlightRecords[frame.flightIndex].connectorBParam = frame.flightPosZ;
                                        frame.record->effectSlots[frame.slotIndex] = 0;
                                    }
                                    break;
                                }
                                frame.flightIndex++;
                            } while (frame.flightIndex < 32);
                            break;
                        }
                        frame.slotIndex++;
                    } while (frame.slotIndex < 4);
                }
                if (frame.record->magnitude <= g_SubmarineState.currentBandBase) {
                    frame.record->flags |= 0x10;
                    if (g_SubmarineAlarmActive != 0) {
                        frame.rangeMargin = g_SubmarineAccumulatedOffset - frame.record->magnitude;
                        if (frame.rangeMargin >= 0 && frame.rangeMargin <= g_SubmarineState.currentBandStep) {
                            switch ((unsigned int)frame.record->state) {
                            case SUBMARINE_CONTACT_NONE:
                                frame.record->state = SUBMARINE_CONTACT_NEW;
                                frame.record->frameCount = 60;
                                break;
                            case SUBMARINE_CONTACT_LOST:
                                frame.record->state = SUBMARINE_CONTACT_TRACKED;
                                frame.record->frameCount = 45;
                                break;
                            case SUBMARINE_CONTACT_TRACKED:
                                frame.record->state = SUBMARINE_CONTACT_TRACKED;
                                frame.record->frameCount = 45;
                                break;
                            case SUBMARINE_CONTACT_LOCKED:
                                frame.record->frameCount = 45;
                            }
                        } else {
                            switch ((unsigned int)frame.record->state) {
                            case SUBMARINE_CONTACT_NEW:
                                frame.record->state = SUBMARINE_CONTACT_LOST;
                                frame.record->frameCount = 45;
                            case SUBMARINE_CONTACT_NONE:;
                            }
                        }
                    }
                } else {
                    frame.record->flags &= 0xFFFFFFEF;
                    frame.record->state = SUBMARINE_CONTACT_NONE;
                    frame.record->frameCount = 0;
                }
                (frame.record->frameCount)--;
                if (frame.record->frameCount < 0) {
                    switch ((unsigned int)frame.record->state) {
                    case SUBMARINE_CONTACT_LOCKED:
                        frame.record->state = SUBMARINE_CONTACT_TRACKED;
                        frame.record->frameCount = 45;
                        break;
                    case SUBMARINE_CONTACT_TRACKED:
                        frame.record->state = SUBMARINE_CONTACT_LOST;
                        frame.record->frameCount = 45;
                        break;
                    case SUBMARINE_CONTACT_NEW:
                    case SUBMARINE_CONTACT_LOST:
                        frame.record->state = SUBMARINE_CONTACT_NONE;
                    default:
                        frame.record->frameCount = 0;
                    }
                }
                frame.timerIndex = 0;
                do {
                    frame.slotTimer = frame.record->effectSlots[frame.timerIndex];
                    if ((frame.slotTimer & SUBMARINE_LAUNCHER_RELOADING) != 0) {
                        frame.slotTimer &= 0xFFFF;
                        frame.slotTimer--;
                        if ((unsigned int)frame.slotTimer <= (unsigned int)0) {
                            frame.slotTimer = SUBMARINE_LAUNCHER_READY;
                        } else {
                            frame.slotTimer = frame.slotTimer & 0xFFFF | SUBMARINE_LAUNCHER_RELOADING;
                        }
                    } else if ((frame.slotTimer & SUBMARINE_LAUNCHER_READY) == 0) {
                        frame.slotTimer = SUBMARINE_LAUNCHER_RELOADING | 0x60;
                    }
                    frame.record->effectSlots[frame.timerIndex] = frame.slotTimer;
                    frame.timerIndex++;
                } while (frame.timerIndex < 4);
                frame.recordIndex++;
            }
        }
    } while ((frame.record++, (unsigned int)frame.record < (unsigned int)&g_SubmarineLevel0Map));
}
// Looks for the LOCKED contact: drops it to none when the record is out of range (flag 0x10 clear),
// to LOST with frameCount 0x2D when flag 4 is clear, or returns when both are set and the lock
// holds. Then locks (frameCount 0x2D) the TRACKED in-range record with flag 4 and the smallest
// signed magnitude.
// FUNCTION: FF7 0x0078e2f8
void __cdecl Submarine_UpdateActiveFlagRecord(void)
{
    SubmarineContactRecord *rec;
    int minLimit;
    SubmarineContactRecord *bestPtr;

    rec = (SubmarineContactRecord *)&g_SubmarineModelVertexData;
    do {
        if ((rec->state & SUBMARINE_CONTACT_LOCKED) != 0) {
            if ((rec->flags & 0x10) == 0) {
                rec->state = 0;
                rec->frameCount = 0;
                break;
            }
            if ((rec->flags & 4) == 0) {
                rec->state = SUBMARINE_CONTACT_LOST;
                rec->frameCount = 45;
                break;
            }
            return;
        }
        rec++;
    } while ((unsigned int)rec < (unsigned int)&g_SubmarineLevel0Map);

    minLimit = 0x7fffffff;
    bestPtr = 0;
    rec = (SubmarineContactRecord *)&g_SubmarineModelVertexData;
    do {
        if ((rec->flags & 4) != 0 &&
            (rec->flags & 0x10) != 0 &&
            (rec->state & SUBMARINE_CONTACT_TRACKED) != 0 &&
            minLimit > rec->magnitude) {
            minLimit = rec->magnitude;
            bestPtr = rec;
        }
        rec++;
    } while ((unsigned int)rec < (unsigned int)&g_SubmarineLevel0Map);
    if (bestPtr != 0) {
        bestPtr->state = SUBMARINE_CONTACT_LOCKED;
        bestPtr->frameCount = 45;
    }
}

// Visits the twelve object records and draws each record's model when flag 0x20 is set, or when it
// is active (flags 1 or 2), in range (0x10) and has a proximity state (0xF00). Copies the shifted
// position into g_SubmarineTriangleColorBuffer and the angles and height offset into the batch
// globals before each draw and restores the installed matrices afterward. The terrain mesh context
// it computes is unused.
// FUNCTION: FF7 0x0078e3fb
void __cdecl Submarine_DrawObjectRecords(void)
{
    int context;
    SubmarineContactRecord *p;

    context = (int)((char *)&g_SubmarineTerrainMeshBuffer + 0x2d00) + g_SubmarineSubState * 0x10680;
    p = (SubmarineContactRecord *)&g_SubmarineModelVertexData;
    do {
        if ((p->flags & 0x20) != 0)
            /* goto kept: the original jumps to a stub after the function end that jumps on; an || condition jumps directly */
            goto body;
        if ((p->flags & 3) == 0) { /* empty first arm: lib/codegen.h */
        } else {
            if ((p->flags & 0x10) == 0) { /* empty first arm: lib/codegen.h */
            } else {
                if ((p->state & SUBMARINE_CONTACT_ANY) == 0) { /* empty first arm: lib/codegen.h */
                } else {
                body:
                    g_SubmarineTriangleColorBuffer.posX = p->posX >> 12;
                    g_SubmarineTriangleColorBuffer.posY = p->posY >> 12;
                    g_SubmarineTriangleColorBuffer.posZ = p->posZ >> 12;
                    g_SubmarineRenderBatchState = p->angleA;
                    (*(short *)((char *)&g_SubmarineRenderBatchState + 2)) = p->angleB;
                    g_SubmarineTriangleBatchCount = p->heightOffset;
                    Submarine_EmitObjectTriangleBatch((SubmarineAngleSet *)p->modelDescriptor);
                }
            }
        }

        p++;
    } while ((unsigned int)p < (unsigned int)&g_SubmarineLevel0Map);
    SetRotMatrix(&g_SubmarineViewMatrix);
    SetTransMatrix(&g_SubmarineViewMatrix);
    (void)context;
}

// Selects one of six level route tables for level values 0 through 5 (level 0 reads
// g_SubmarineLevel5RouteTable) and fills the 128 rows of outRecords. Converts each position from grid
// units to 20.12 fixed point (shifted left by 6, then 12) and links nextKey to the row of
// g_SubmarineWorkingLevelRouteTable that the source index names. Indices outside 0 through 128 map
// to zero; index 128 is accepted. Other output fields are untouched and other level values do
// nothing.
// FUNCTION: FF7 0x0078e503
void __cdecl Submarine_FillRouteRecordTable(SubmarineRouteRecord *outRecords, int level)
{
    int idx;
    SubmarineRouteNode *level5Cursor;
    SubmarineRouteNode *level3Cursor;
    SubmarineRouteNode *workCur;
    SubmarineRouteNode *cursorD;
    SubmarineRouteNode *srcE;
    SubmarineRouteNode *level0Cursor;

    switch (level) {
    case SUBMARINE_LEVEL_STORY:
        level5Cursor = (SubmarineRouteNode *)&g_SubmarineLevel5RouteTable;
        do {
            outRecords->posX = level5Cursor->x << 6 << 12;
            outRecords->posY = level5Cursor->y << 6 << 12;
            outRecords->posZ = level5Cursor->z << 6 << 12;
            idx = level5Cursor->index;
            if (idx < 0 || idx > 128) {
                idx = 0;
            }
            outRecords->nextKey = (SubmarineTimedEffectKey *)g_SubmarineWorkingLevelRouteTable[idx];
            outRecords++;
            level5Cursor++;
        } while ((unsigned int)level5Cursor < (unsigned int)&g_SubmarineLevel5RouteTable[128]);
        break;
    case SUBMARINE_LEVEL_1:
        workCur = (SubmarineRouteNode *)&g_SubmarineLevel4RouteTable;
        do {
            outRecords->posX = workCur->x << 6 << 12;
            outRecords->posY = workCur->y << 6 << 12;
            outRecords->posZ = workCur->z << 6 << 12;
            idx = workCur->index;
            if (idx < 0 || idx > 128) {
                idx = 0;
            }
            outRecords->nextKey = (SubmarineTimedEffectKey *)g_SubmarineWorkingLevelRouteTable[idx];
            outRecords++;
            workCur++;
        } while ((unsigned int)workCur < (unsigned int)&g_SubmarineLevel4RouteTable[128]);
        break;
    case SUBMARINE_LEVEL_2:
        level3Cursor = (SubmarineRouteNode *)&g_SubmarineLevel3RouteTable;
        do {
            outRecords->posX = level3Cursor->x << 6 << 12;
            outRecords->posY = level3Cursor->y << 6 << 12;
            outRecords->posZ = level3Cursor->z << 6 << 12;
            idx = level3Cursor->index;
            if (idx < 0 || idx > 128) {
                idx = 0;
            }
            outRecords->nextKey = (SubmarineTimedEffectKey *)g_SubmarineWorkingLevelRouteTable[idx];
            outRecords++;
            level3Cursor++;
        } while ((unsigned int)level3Cursor < (unsigned int)&g_SubmarineLevel3RouteTable[128]);
        break;
    case SUBMARINE_LEVEL_3:
        cursorD = (SubmarineRouteNode *)&g_SubmarineLevel2RouteTable;
        do {
            outRecords->posX = cursorD->x << 6 << 12;
            outRecords->posY = cursorD->y << 6 << 12;
            outRecords->posZ = cursorD->z << 6 << 12;
            idx = cursorD->index;
            if (idx < 0 || idx > 128) {
                idx = 0;
            }
            outRecords->nextKey = (SubmarineTimedEffectKey *)g_SubmarineWorkingLevelRouteTable[idx];
            outRecords++;
            cursorD++;
        } while ((unsigned int)cursorD < (unsigned int)&g_SubmarineLevel2RouteTable[128]);
        break;
    case SUBMARINE_LEVEL_4:
        srcE = (SubmarineRouteNode *)&g_SubmarineLevel1RouteTable;
        do {
            outRecords->posX = srcE->x << 6 << 12;
            outRecords->posY = srcE->y << 6 << 12;
            outRecords->posZ = srcE->z << 6 << 12;
            idx = srcE->index;
            if (idx < 0 || idx > 128) {
                idx = 0;
            }
            outRecords->nextKey = (SubmarineTimedEffectKey *)g_SubmarineWorkingLevelRouteTable[idx];
            outRecords++;
            srcE++;
        } while ((unsigned int)srcE < (unsigned int)&g_SubmarineLevel1RouteTable[128]);
        break;
    case SUBMARINE_LEVEL_5:
        level0Cursor = (SubmarineRouteNode *)&g_SubmarineLevel0RouteTable;
        do {
            outRecords->posX = level0Cursor->x << 6 << 12;
            outRecords->posY = level0Cursor->y << 6 << 12;
            outRecords->posZ = level0Cursor->z << 6 << 12;
            idx = level0Cursor->index;
            if (idx < 0 || idx > 128) {
                idx = 0;
            }
            outRecords->nextKey = (SubmarineTimedEffectKey *)g_SubmarineWorkingLevelRouteTable[idx];
            outRecords++;
            level0Cursor++;
        } while ((unsigned int)level0Cursor < (unsigned int)&g_SubmarineLevel0RouteTable[128]);
    }
}
// Builds the level's object records from the actor table of one level block; called by
// Submarine_SelectSubmarineDataBlocks. Clears the active and effect
// counts and the total slot weight, then converts the twelve 0x30-byte actor definitions into
// the twelve 0x70-byte records at g_SubmarineModelVertexData (the loop stops at the next object,
// g_SubmarineLevel0Map). Each record gets the position in grid units turned into 20.12 fixed
// point (shifted left by 18), the slot weight, two angles, the height offset, speed, timer and
// flags. When flag bit 0 is set the actor is active: its timedKey is linked to row routeIndex of
// the working route table and its modelDescriptor to entry modelIndex of
// g_SubmarineModelDescriptors, the active count goes up and its weight is added to the total. Unlike the route links
// Submarine_FillRouteRecordTable writes, neither index is clamped here.
// FUNCTION: FF7 0x0078e882
void __cdecl Submarine_CopyObjectRecordTable(SubmarineObjectRecord *objectRecords)
{
    SubmarineContactRecord *dst;
    int index;

    g_SubmarineEffectCount0 = 0;
    g_SubmarineEffectCount1 = 0;
    g_SubmarineActiveSlotCount = 0;
    g_SubmarineSlotTotalWeight = 0;
    index = 0;
    dst = (SubmarineContactRecord *)&g_SubmarineModelVertexData;
    do {
        dst->posX = objectRecords->posX << 6 << 12;
        dst->posY = objectRecords->posY << 6 << 12;
        dst->posZ = objectRecords->posZ << 6 << 12;
        dst->slotWeight = objectRecords->slotWeight;
        dst->angleA = objectRecords->angleA;
        dst->angleB = objectRecords->angleB;
        dst->heightOffset = objectRecords->heightOffset;
        dst->speed = objectRecords->speed;
        dst->timer = objectRecords->timer;
        dst->flags = objectRecords->flags;
        if ((objectRecords->flags & 1) != 0) {
            dst->timedKey = (SubmarineTimedEffectKey *)g_SubmarineWorkingLevelRouteTable[objectRecords->routeIndex];
            dst->modelDescriptor = &g_SubmarineModelDescriptors[objectRecords->modelIndex];
            g_SubmarineEffectCount0++;
            g_SubmarineSlotTotalWeight += objectRecords->slotWeight;
        }
        objectRecords++;
        index++;
        dst++;
    } while ((unsigned int)dst < (unsigned int)&g_SubmarineLevel0Map);
}

#pragma intrinsic(sqrt)
/* A projected vertex: screen X, Y and Z divided by W, and the original W. */
typedef struct {
    float x, y, z, w;
} SubmarineClipVertex;

/* The leading members of one 0x20-byte vertex of g_SubmarineLineBatchList: the projected position
 * and its colour. */
typedef struct {
    float x, y, z, w;
    int color;
} SubmarineLineVertex;

// Visits twelve 0x70-byte records with a nonzero state and draws projected square outlines around
// their shifted, short-truncated positions. Selects color by the complete contact state; a NEW contact
// falls through to white. Computes distance from the reference position, transforms through
// installed/screen matrices and emits only for positive W. Divides XYZ by W while retaining
// original W, chooses outline half-size 9 minus truncated distance/100 with index clamped to 1 or
// replaced by 8 above 5, and emits four line segments as eight colored vertices. Failed
// acquisition skips the outline. No flags filter or explicit batch pointer advance
// appears here.
// FUNCTION: FF7 0x0078e9ce
void __cdecl Submarine_DrawFlaggedRecordOutlines(void)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        char raw[0x120];
        struct { SubmarineLineVertex *vertex7; };
        struct { unsigned char pad_to_4[0x4]; SubmarineLineVertex *vertex6; };
        struct { unsigned char pad_to_8[0x8]; SubmarineLineVertex *vertex5; };
        struct { unsigned char pad_to_C[0xC]; SubmarineLineVertex *vertex4; };
        struct { unsigned char pad_to_10[0x10]; SubmarineLineVertex *vertex3; };
        struct { unsigned char pad_to_14[0x14]; SubmarineLineVertex *vertex2; };
        struct { unsigned char pad_to_18[0x18]; SubmarineLineVertex *vertex1; };
        struct { unsigned char pad_to_1C[0x1C]; SubmarineLineVertex *vertex0; };
        struct { unsigned char pad_to_20[0x20]; float invW; };
        struct { unsigned char pad_to_24[0x24]; int sizeIndex; };
        struct { unsigned char pad_to_28[0x28]; int halfSize; };
        struct { unsigned char pad_to_2C[0x2C]; float dy; };
        struct { unsigned char pad_to_30[0x30]; GfxHomogeneousPoint point; };
        struct { unsigned char pad_to_3C[0x3C]; float dx; };
        struct { unsigned char pad_to_40[0x40]; float screenMatrix[16]; };
        struct { unsigned char pad_to_80[0x80]; SubmarineClipVertex topLeft; };
        struct { unsigned char pad_to_90[0x90]; SubmarineClipVertex topRight; };
        struct { unsigned char pad_to_A0[0xA0]; SubmarineClipVertex bottomRight; };
        struct { unsigned char pad_to_B0[0xB0]; SubmarineClipVertex bottomLeft; };
        struct { unsigned char pad_to_C0[0xC0]; float distance; };
        struct { unsigned char pad_to_C4[0xC4]; float rotMatrix[16]; };
        struct { unsigned char pad_to_104[0x104]; SubmarineContactRecord * record; };
        struct { unsigned char pad_to_108[0x108]; SubmarineClipVertex projected; };
        struct { unsigned char pad_to_118[0x118]; int color; };
        struct { unsigned char pad_to_11C[0x11C]; float dz; };
    } frame;
#pragma pack(pop)

    frame.color = -1;
    frame.record = (SubmarineContactRecord *)&g_SubmarineModelVertexData;
    do {
        if (!frame.record->state) { /* empty first arm: lib/codegen.h */
        } else {
            {
                switch ((unsigned int)frame.record->state) {
                case SUBMARINE_CONTACT_LOCKED:
                    frame.color = 0xffff0000;
                    break;
                case SUBMARINE_CONTACT_TRACKED:
                    frame.color = 0xffc0c000;
                    break;
                case SUBMARINE_CONTACT_LOST:
                    frame.color = 0xff404000;
                    break;
                case SUBMARINE_CONTACT_NEW:
                    frame.color = 0xff00ff00;
                default:
                    frame.color = -1;
                    break;
                }
                frame.point.x = (float)(short)(frame.record->posX >> 12);
                frame.point.y = (float)(short)(frame.record->posY >> 12);
                frame.point.z = (float)(short)(frame.record->posZ >> 12);
                frame.dx = *(volatile float *)&frame.point.x - (float)(g_SubmarineState.player.posX >> 12);
                frame.dy = *(volatile float *)&frame.point.y - (float)(g_SubmarineState.player.posY >> 12);
                frame.dz = *(volatile float *)&frame.point.z - (float)(g_SubmarineState.player.posZ >> 12);
                frame.dx *= frame.dx;
                frame.dy *= frame.dy;
                frame.dz *= frame.dz;
                frame.distance = (float)sqrt(frame.dx + frame.dy + frame.dz);
                GtePsxMatrixToFloat4x4Transposed(GetInstalledRotMatrixPtr(), frame.rotMatrix);
                ComposeWithScreenMatrix(frame.rotMatrix, frame.screenMatrix);
                TransformPointByMatrix4x4(frame.screenMatrix, &frame.point.x, &frame.projected.x);
                if (frame.projected.w > 0.0) {
                    frame.invW = 1.0f / *(volatile float *)&frame.projected.w;
                    frame.projected.x = frame.projected.x * *(volatile float *)&frame.invW;
                    frame.projected.y = frame.projected.y * *(volatile float *)&frame.invW;
                    frame.projected.z = frame.projected.z * *(volatile float *)&frame.invW;
                    frame.sizeIndex = (int)(frame.distance / 100.0f);
                    if (frame.sizeIndex < 1)
                        frame.sizeIndex = 1;
                    if (frame.sizeIndex > 5)
                        frame.sizeIndex = 8;
                    frame.halfSize = 1 - frame.sizeIndex + 8;
                    frame.bottomLeft = frame.projected;
                    frame.bottomRight = frame.bottomLeft;
                    frame.topRight = frame.bottomRight;
                    frame.topLeft = frame.topRight;
                    frame.topLeft.x -= (float)frame.halfSize;
                    frame.topLeft.y -= (float)frame.halfSize;
                    frame.topRight.x += (float)frame.halfSize;
                    frame.topRight.y -= (float)frame.halfSize;
                    frame.bottomRight.x += (float)frame.halfSize;
                    frame.bottomRight.y += (float)frame.halfSize;
                    frame.bottomLeft.x -= (float)frame.halfSize;
                    frame.bottomLeft.y += (float)frame.halfSize;
                    if (AcquireBatchNodeNoCommandArea(4, g_SubmarineLineBatchList)) {
                        frame.vertex0 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor);
                        frame.vertex0->x = frame.topLeft.x;
                        frame.vertex0->y = frame.topLeft.y;
                        frame.vertex0->z = frame.topLeft.z;
                        frame.vertex0->w = frame.topLeft.w;
                        frame.vertex0->color = frame.color;
                        frame.vertex1 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0x20);
                        frame.vertex1->x = frame.topRight.x;
                        frame.vertex1->y = frame.topRight.y;
                        frame.vertex1->z = frame.topRight.z;
                        frame.vertex1->w = frame.topRight.w;
                        frame.vertex1->color = frame.color;
                        frame.vertex2 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0x40);
                        frame.vertex2->x = frame.topRight.x;
                        frame.vertex2->y = frame.topRight.y;
                        frame.vertex2->z = frame.topRight.z;
                        frame.vertex2->w = frame.topRight.w;
                        frame.vertex2->color = frame.color;
                        frame.vertex3 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0x60);
                        frame.vertex3->x = frame.bottomRight.x;
                        frame.vertex3->y = frame.bottomRight.y;
                        frame.vertex3->z = frame.bottomRight.z;
                        frame.vertex3->w = frame.bottomRight.w;
                        frame.vertex3->color = frame.color;
                        frame.vertex4 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0x80);
                        frame.vertex4->x = frame.bottomRight.x;
                        frame.vertex4->y = frame.bottomRight.y;
                        frame.vertex4->z = frame.bottomRight.z;
                        frame.vertex4->w = frame.bottomRight.w;
                        frame.vertex4->color = frame.color;
                        frame.vertex5 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0xa0);
                        frame.vertex5->x = frame.bottomLeft.x;
                        frame.vertex5->y = frame.bottomLeft.y;
                        frame.vertex5->z = frame.bottomLeft.z;
                        frame.vertex5->w = frame.bottomLeft.w;
                        frame.vertex5->color = frame.color;
                        frame.vertex6 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0xc0);
                        frame.vertex6->x = frame.bottomLeft.x;
                        frame.vertex6->y = frame.bottomLeft.y;
                        frame.vertex6->z = frame.bottomLeft.z;
                        frame.vertex6->w = frame.bottomLeft.w;
                        frame.vertex6->color = frame.color;
                        frame.vertex7 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0xe0);
                        frame.vertex7->x = frame.topLeft.x;
                        frame.vertex7->y = frame.topLeft.y;
                        frame.vertex7->z = frame.topLeft.z;
                        frame.vertex7->w = frame.topLeft.w;
                        frame.vertex7->color = frame.color;
                    }
                }
            }
        }

        frame.record++;
    } while ((unsigned int)frame.record < (unsigned int)&g_SubmarineLevel0Map);
}

// Visits twelve 0x70-byte records and draws vertical projected strips for records with flags bits
// 0 or 1 set, bit 0x10 set and a nonzero state mask 0xF00. Builds the installed screen transform
// and descends from unsigned height 1024 toward the shifted record height in steps of 64. Emits a
// two-triangle strip only when all three transformed W values are positive; offsets the third
// projected X by twice its W before division, duplicates the middle vertex, and preserves original
// W in the output. Chooses colors by the complete contact state; a NEW contact falls through to white.
// Negative shifted heights fail the unsigned loop test, and unsupported flag combinations also use
// white.
// FUNCTION: FF7 0x0078f000
void __cdecl Submarine_BuildProjectedStripBatches(void)
{
    typedef struct {
        float x, y, z;
    } SlicePoint;
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        char raw[0x104];
        struct { int baseZ; };
        struct { unsigned char pad_to_4[0x4]; int baseX; };
        struct { unsigned char pad_to_8[0x8]; SubmarineLineVertex *vertex3; };
        struct { unsigned char pad_to_C[0xC]; SubmarineLineVertex *vertex2; };
        struct { unsigned char pad_to_10[0x10]; SubmarineLineVertex *vertex1; };
        struct { unsigned char pad_to_14[0x14]; SubmarineLineVertex *vertex0; };
        struct { unsigned char pad_to_18[0x18]; float invW; };
        struct { unsigned char pad_to_1C[0x1C]; int vertexIndex; };
        struct { unsigned char pad_to_20[0x20]; SlicePoint points[3]; };
        struct { unsigned char pad_to_44[0x44]; float screenMatrix[16]; };
        struct { unsigned char pad_to_84[0x84]; int recordY; };
        struct { unsigned char pad_to_88[0x88]; float rotMatrix[16]; };
        struct { unsigned char pad_to_C8[0xC8]; int sliceTop; };
        struct { unsigned char pad_to_CC[0xCC]; SubmarineContactRecord * record; };
        struct { unsigned char pad_to_D0[0xD0]; SubmarineClipVertex projected[3]; };
        struct { unsigned char pad_to_100[0x100]; int color; };
    } frame;
#pragma pack(pop)

    frame.color = -1;
    frame.record = (SubmarineContactRecord *)&g_SubmarineModelVertexData;
    do {
        if (!(frame.record->flags & 3)) { /* empty first arm: lib/codegen.h */
        } else {
            if (!(frame.record->flags & 0x10)) { /* empty first arm: lib/codegen.h */
            } else {
                if (!(frame.record->state & SUBMARINE_CONTACT_ANY)) { /* empty first arm: lib/codegen.h */
                } else {
                    GtePsxMatrixToFloat4x4Transposed(GetInstalledRotMatrixPtr(), frame.rotMatrix);
                    ComposeWithScreenMatrix(frame.rotMatrix, frame.screenMatrix);
                    frame.sliceTop = 1024;
                    frame.recordY = frame.record->posY >> 12;
                    frame.baseX = frame.record->posX >> 12;
                    frame.points[2].x = (float)frame.baseX;
                    frame.points[1].x = frame.points[2].x;
                    frame.points[0].x = frame.points[1].x;
                    frame.baseZ = frame.record->posZ >> 12;
                    frame.points[2].z = (float)frame.baseZ;
                    frame.points[1].z = frame.points[2].z;
                    frame.points[0].z = frame.points[1].z;
                    switch ((unsigned int)frame.record->state) {
                    case SUBMARINE_CONTACT_LOCKED:
                        frame.color = 0xffff0000;
                        break;
                    case SUBMARINE_CONTACT_TRACKED:
                        frame.color = 0xffc0c000;
                        break;
                    case SUBMARINE_CONTACT_LOST:
                        frame.color = 0xff404000;
                        break;
                    case SUBMARINE_CONTACT_NEW:
                        frame.color = 0xff00ff00;
                    default:
                        frame.color = -1;
                        break;
                    }
                    while ((unsigned int)frame.sliceTop > (unsigned int)frame.recordY) {
                        frame.points[0].y = (float)(unsigned int)frame.sliceTop;
                        frame.sliceTop -= 64;
                        if ((unsigned int)frame.sliceTop <= (unsigned int)frame.recordY)
                            frame.sliceTop = frame.recordY;
                        frame.points[2].y = (float)(unsigned int)frame.sliceTop;
                        frame.points[1].y = frame.points[2].y;
                        TransformPointByMatrix4x4(frame.screenMatrix, &frame.points[0].x, &frame.projected[0].x);
                        if (frame.projected[0].w > 0.0f) {
                            TransformPointByMatrix4x4(frame.screenMatrix, &frame.points[1].x, &frame.projected[1].x);
                            if (frame.projected[1].w > 0.0f) {
                                TransformPointByMatrix4x4(frame.screenMatrix, &frame.points[2].x, &frame.projected[2].x);
                                if (frame.projected[2].w > 0.0f) {
                                    frame.projected[2].x = 2.0f * *(volatile float *)&frame.projected[2].w + frame.projected[2].x;
                                    for (frame.vertexIndex = 0; frame.vertexIndex < 3; frame.vertexIndex++) {
                                        frame.invW = 1.0f / frame.projected[frame.vertexIndex].w;
                                        frame.projected[frame.vertexIndex].x = frame.projected[frame.vertexIndex].x * *(volatile float *)&frame.invW;
                                        frame.projected[frame.vertexIndex].y = frame.projected[frame.vertexIndex].y * *(volatile float *)&frame.invW;
                                        frame.projected[frame.vertexIndex].z = frame.projected[frame.vertexIndex].z * *(volatile float *)&frame.invW;
                                    }
                                    if (AcquireBatchNodeNoCommandArea(2, g_SubmarineLineBatchList)) {
                                        frame.vertex0 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor);
                                        frame.vertex0->x = frame.projected[0].x;
                                        frame.vertex0->y = frame.projected[0].y;
                                        frame.vertex0->z = frame.projected[0].z;
                                        frame.vertex0->w = frame.projected[0].w;
                                        frame.vertex0->color = frame.color;
                                        frame.vertex1 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0x20);
                                        frame.vertex1->x = frame.projected[1].x;
                                        frame.vertex1->y = frame.projected[1].y;
                                        frame.vertex1->z = frame.projected[1].z;
                                        frame.vertex1->w = frame.projected[1].w;
                                        frame.vertex1->color = frame.color;
                                        frame.vertex2 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0x40);
                                        frame.vertex2->x = frame.projected[1].x;
                                        frame.vertex2->y = frame.projected[1].y;
                                        frame.vertex2->z = frame.projected[1].z;
                                        frame.vertex2->w = frame.projected[1].w;
                                        frame.vertex2->color = frame.color;
                                        frame.vertex3 = (SubmarineLineVertex *)(g_SubmarineLineBatchList->vertexCursor + 0x60);
                                        frame.vertex3->x = frame.projected[2].x;
                                        frame.vertex3->y = frame.projected[2].y;
                                        frame.vertex3->z = frame.projected[2].z;
                                        frame.vertex3->w = frame.projected[2].w;
                                        frame.vertex3->color = frame.color;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        frame.record++;
    } while ((unsigned int)frame.record < (unsigned int)&g_SubmarineLevel0Map);
}
/* Emits strip batch display list to the rendering pipeline. */
// FUNCTION: FF7 0x0078f472
void __cdecl Submarine_EmitStripBatchList(struct GfxEngineContext *frameContext)
{
    Gfx_SetScenePassCall(0, (struct GfxEngineContext *)(frameContext));
    Gfx_EmitPrimitiveBatchList(g_SubmarineLineBatchList, frameContext);
}
} /* extern "C" */
