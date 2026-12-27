// src/ff7/snobo/snobo_script_opcodes.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: The snowboard script interpreter, whose opcode handlers manage the program counter,
//   loops, jumps, waits and armed resume slots. It also holds the rider action code: steering,
//   braking, spinning, turn easing, velocity integration and the rider's animation and sound
//   updates.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/snobo_course.h"
#include "ff7/types/snobo.h"
#include "lib/enums/file.h"
#include <stdlib.h>
#include "lib/crt.h"
#include <math.h>
#include <string.h>
#include "ff7/snobo_primitives.h"
#include "ff7/api/snobo.h"
#include "lib/api/graphics.h"
#include "lib/api/sound.h"
#include "ff7/enums/snobo.h"
#include "lib/enums/sound.h"
#include "lib/pfile.h"
#include "lib/codegen.h"

#pragma intrinsic(abs)
#pragma intrinsic(memset)
extern "C" {
extern SnowboardOpcode g_SnoboOpcodeTable[14]; /* Defined later in this TU (retail data order). */
// clang-format off
// GLOBAL: FF7 0x0094a340
unsigned char g_SnoboCourseOpcodes0[16380] EXE_DATA;
// GLOBAL: FF7 0x0094e340
unsigned char g_SnoboCourseOpcodes1[16377] EXE_DATA;
// GLOBAL: FF7 0x00952340
unsigned char g_SnoboCourseOpcodes2[16384] EXE_DATA;
// clang-format on
// GLOBAL: FF7 0x00956340
SnowboardTurnState g_SnoboTurnStates[3] EXE_DATA = {{(int)&g_SnoboCourseOpcodes0, 0, 0, 0, 0, 0}, {(int)&g_SnoboCourseOpcodes1, 0, 0, 0, 0, 0}, {(int)&g_SnoboCourseOpcodes2, 0, 0, 0, 0, 0}};
// GLOBAL: FF7 0x00956388
unsigned char g_SnoboTurnRotateY90Matrix[64] EXE_DATA;
// GLOBAL: FF7 0x009563c8
SnowboardOpcode g_SnoboOpcodeTable[14] = {(SnowboardOpcode)Mini_SnowboardOpcodeSlot0EndFrame, (SnowboardOpcode)Mini_SnowboardOpcodeSelectFrame, (SnowboardOpcode)Mini_SnowboardOpcodeLoopBegin, (SnowboardOpcode)Mini_SnowboardOpcodeLoopEnd, (SnowboardOpcode)Mini_SnowboardOpcodeJump, (SnowboardOpcode)Mini_SnowboardOpcodeArmResumeSlot, (SnowboardOpcode)Mini_SnowboardOpcodeSlot6EndFrame, (SnowboardOpcode)Mini_SnowboardOpcodeSwitchAction, (SnowboardOpcode)Mini_SnowboardOpcodeSetFadeLevelAndLimitHigh, (SnowboardOpcode)Mini_SnowboardOpcodeWaitInputMask, (SnowboardOpcode)Mini_SnowboardOpcodeJumpIfSpeedFlag, (SnowboardOpcode)Mini_SnowboardOpcodeDisarmSlot, (SnowboardOpcode)Mini_SnowboardOpcodeStoreSignedOperand, (SnowboardOpcode)Mini_SnowboardOpcodeNop};
// The eight pad masks Mini_SnowboardOpcodeWaitInputMask indexes by the operand byte (unsigned shorts); the extent
// GLOBAL: FF7 0x00956400
unsigned short g_SnoboPadMasks[8] EXE_DATA;
// GLOBAL: FF7 0x00956410
SnowboardAction g_SnoboActionTable[32] = {(SnowboardAction)Mini_SnowboardActionLatchFlag0, (SnowboardAction)Mini_SnowboardUpdateRiderControls, (SnowboardAction)Mini_SnowboardActionSteerWithPush, (SnowboardAction)Mini_SnowboardActionSlots3To5RunOpcodeFrameTurnYaw, (SnowboardAction)Mini_SnowboardActionSlots3To5RunOpcodeFrameTurnYaw, (SnowboardAction)Mini_SnowboardActionSlots3To5RunOpcodeFrameTurnYaw, (SnowboardAction)Mini_SnowboardActionSlot6RunOpcodeFrameTurnYaw, (SnowboardAction)Mini_SnowboardUpdateRiderControls, (SnowboardAction)Mini_SnowboardActionImpactTurn, (SnowboardAction)Mini_SnowboardActionImpactTurn, (SnowboardAction)Mini_SnowboardActionBeginHalvedVelocity, (SnowboardAction)Mini_SnowboardActionUpdateDampedTurn, (SnowboardAction)Mini_SnowboardActionBeginHalvedVelocity, (SnowboardAction)Mini_SnowboardActionResetVelocityAlignYaw, (SnowboardAction)Mini_SnowboardActionBeginHalvedVelocity, (SnowboardAction)Mini_SnowboardActionResetVelocityAlignYaw, (SnowboardAction)Mini_SnowboardActionSetStateTwoOnFlag, (SnowboardAction)Mini_SnowboardActionTurnLeft, (SnowboardAction)Mini_SnowboardActionTurnRight, (SnowboardAction)Mini_SnowboardActionResetVelocity, (SnowboardAction)Mini_SnowboardActionResetVelocity, (SnowboardAction)Mini_SnowboardActionResetVelocity, (SnowboardAction)Mini_SnowboardActionBrake, (SnowboardAction)Mini_SnowboardActionBeginSpinNegative, (SnowboardAction)Mini_SnowboardActionBeginSpinPositive, (SnowboardAction)Mini_SnowboardActionResetVelocity, (SnowboardAction)Mini_SnowboardActionEnterAndStep, (SnowboardAction)Mini_SnowboardActionLatchFlag0, (SnowboardAction)Mini_SnowboardActionTurnToTargetAngle, (SnowboardAction)Mini_SnowboardActionLatchFlag0, (SnowboardAction)Mini_SnowboardActionLatchFlag0, (SnowboardAction)Mini_SnowboardActionLatchFlag0};
// GLOBAL: FF7 0x00956490
short g_SnoboActionHeightLimits[32] EXE_DATA;
// clang-format off
// GLOBAL: FF7 0x009564d0
extern "C" { unsigned char g_rawData_009564d0[8] EXE_DATA; }
// One nine-byte row per rider action: Mini_SnowboardSelectActionFromTable reads column speed band (0..2)
// plus 3 * magnitude band (0..2); 0xFF keeps the action, 0xFE brakes, anything else is the next action.
// GLOBAL: FF7 0x009564d8
extern "C" {
unsigned char g_SnoboActionTransitions[288] EXE_DATA;
}
// GLOBAL: FF7 0x009565f8
extern "C" { short g_SnoboActionSfxIds[32] EXE_DATA; }
// clang-format on
// GLOBAL: FF7 0x00dd8660
unsigned char g_SnoboSpeedFlag = 0;
// GLOBAL: FF7 0x00dd8664
struct SnowboardTurnState *g_pSnoboTurnState = 0;
// GLOBAL: FF7 0x00dd8668
char g_SnoboSpinSpeedChoice = 0;
// GLOBAL: FF7 0x00dd866c
unsigned char g_SnoboArmedResumeSlots[4] = {0};
// GLOBAL: FF7 0x00dd8670
short g_SnoboLastSfxId = 0;
// Program counters the four resume slots restore (read by Mini_SnowboardTakeArmedResumeSlot).
// GLOBAL: FF7 0x00dd8674
unsigned char g_SnoboResumePcs[4] = {0};
// GLOBAL: FF7 0x00dd8678
short g_SnoboLastSoundVolume = 0;
// Four per-slot flag bytes (byIndex, used by Mini_SnowboardResetInterpreterState and
// Mini_SnowboardTakeArmedResumeSlot), also read by name for the landed and spin-settled flags.
// GLOBAL: FF7 0x00dd867c
struct SnoboSlotFlags g_SnoboSlotFlags = {0};
// GLOBAL: FF7 0x00dd8680
short g_SnoboProgramCounter = 0;
// Loop-stack entries, indexed by g_SnoboLoopDepth: remaining repeat count, and the program counter to rewind to.
// GLOBAL: FF7 0x00dd8684
unsigned char g_SnoboLoopCounts[4] = {0};
// GLOBAL: FF7 0x00dd8688
unsigned char g_SnoboCountdown = 0;
// GLOBAL: FF7 0x00dd868c
short g_SnoboLoopDepth = 0;
unsigned char g_bssPad_00dd8690[4] = {0};
// GLOBAL: FF7 0x00dd8694
unsigned char g_SnoboLoopReturnPcs[4] = {0};
// GLOBAL: FF7 0x00dd8698
short g_SnoboSelectedFrameState = 0;
unsigned char g_bssPad_00dd869c[4] = {0};
unsigned char g_bssPad_00dd86a0[4] = {0};
// GLOBAL: FF7 0x00dd86a4
unsigned char g_SnoboRiderModelFlag = 0;
// clang-format on
extern SnowboardAction g_SnoboActionTable[];


struct SnowboardMatrixRecord;

#pragma intrinsic(abs)
#pragma intrinsic(cos)
#pragma intrinsic(sin)
#pragma intrinsic(sqrt, atan2)


/*
 * Returns 1 and touches nothing, like Mini_SnowboardCourseRecordSlot8RequestRetry and
 * Mini_SnowboardOpcodeSlot6EndFrame.
 */
// FUNCTION: FF7 0x0072a170
int __cdecl Mini_SnowboardOpcodeSlot0EndFrame(void)
{
    return 1;
}

/*
 * Command handler: copies parameter byte one into g_SnoboSelectedFrameState,
 * passes that value and parameter bytes two/three to
 * SnowboardCourseAssets::selectFrame, increments the short command
 * cursor and returns one.
 */
// FUNCTION: FF7 0x0072a17a
int __cdecl Mini_SnowboardOpcodeSelectFrame(SnowboardSelectFrameOp *instr)
{
    g_SnoboSelectedFrameState = instr->state;
    ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->selectFrame(g_SnoboSelectedFrameState, instr->duration, instr->easing);
    g_SnoboProgramCounter++;
    return 1;
}

/*
 * Returns 1 without mutation when the loop-stack depth is at least 3.
 * Otherwise increments the depth first, writes the next bytecode position and
 * operand byte into byte arrays at that new depth, increments the current
 * position, and returns zero.
 */
// FUNCTION: FF7 0x0072a1cd
int __cdecl Mini_SnowboardOpcodeLoopBegin(SnowboardByteOp *instr)
{
    if (g_SnoboLoopDepth >= 3) {
        return 1;
    } else {
        g_SnoboLoopDepth++;
        g_SnoboLoopReturnPcs[g_SnoboLoopDepth] = g_SnoboProgramCounter + 1;
        g_SnoboLoopCounts[g_SnoboLoopDepth] = instr->signedOperand;
        g_SnoboProgramCounter++;
        return 0;
    }
}

/*
 * The matching loop-end handler: while the count in
 * g_SnoboLoopCounts[g_SnoboLoopDepth] is non-zero it decrements that
 * count and rewinds g_SnoboProgramCounter to the saved position in
 * g_SnoboLoopReturnPcs[g_SnoboLoopDepth], otherwise it advances
 * g_SnoboProgramCounter and pops the stack by decrementing
 * g_SnoboLoopDepth. Returns 0 in both cases, or 1 when the stack is
 * empty.
 */
// FUNCTION: FF7 0x0072a235
int __cdecl Mini_SnowboardOpcodeLoopEnd(void)
{
    if (g_SnoboLoopDepth <= 0) {
        return 1;
    } else {
        if (g_SnoboLoopCounts[g_SnoboLoopDepth] != 0) {
            g_SnoboLoopCounts[g_SnoboLoopDepth]--;
            g_SnoboProgramCounter = g_SnoboLoopReturnPcs[g_SnoboLoopDepth];
        } else {
            g_SnoboProgramCounter++;
            g_SnoboLoopDepth--;
        }
        return 0;
    }
}

/*
 * Opcode handler that sets the position counter g_SnoboProgramCounter to the
 * operand byte, an absolute jump, and returns 0.
 */
// FUNCTION: FF7 0x0072a2b8
int __cdecl Mini_SnowboardOpcodeJump(SnowboardByteOp *instr)
{
    g_SnoboProgramCounter = instr->operand;
    return 0;
}

/*
 * Uses the instruction's slot to set that g_SnoboArmedResumeSlots byte to 1,
 * clear that g_SnoboSlotFlags element and store the instruction's value in
 * g_SnoboResumePcs. Increments g_SnoboProgramCounter and returns 0.
 */
// FUNCTION: FF7 0x0072a2ce
int __cdecl Mini_SnowboardOpcodeArmResumeSlot(SnowboardResumeSlotOp *instr)
{
    g_SnoboArmedResumeSlots[instr->slot] = 1;
    g_SnoboSlotFlags.byIndex[instr->slot] = 0;
    g_SnoboResumePcs[instr->slot] = instr->value;
    g_SnoboProgramCounter++;
    return 0;
}

/*
 * Returns 1 and touches nothing, like Mini_SnowboardCourseRecordSlot8RequestRetry and
 * Mini_SnowboardOpcodeSlot0EndFrame.
 */
// FUNCTION: FF7 0x0072a319
int __cdecl Mini_SnowboardOpcodeSlot6EndFrame(void)
{
    return 1;
}

/*
 * Opcode handler that stores the operand byte into g_SnoboStatePtr->riderState
 * and returns 1. Unlike its neighbours it does not
 * advance g_SnoboProgramCounter.
 */
// FUNCTION: FF7 0x0072a323
int __cdecl Mini_SnowboardOpcodeSwitchAction(SnowboardByteOp *instr)
{
    g_SnoboStatePtr->riderState = instr->operand;
    return 1;
}

// Sets fadeLevel to negative 512 times the operand byte, writes 0x45800000 to limitHigh
// and 1 to motionStage, advances g_SnoboProgramCounter and returns 0.
// FUNCTION: FF7 0x0072a342
int __cdecl Mini_SnowboardOpcodeSetFadeLevelAndLimitHigh(SnowboardByteOp *instr)
{
    int operand;

    operand = instr->operand;
    g_SnoboStatePtr->fadeLevel = -(float)operand * 512.0f;
    g_SnoboStatePtr->limitHigh = FLOAT_4096_BITS;
    g_SnoboStatePtr->motionStage = 1;
    g_SnoboProgramCounter++;
    return 0;
}

/*
 * Tests the low word of g_SnoboStatePtr->inputFlags, complemented when the instruction's invert
 * byte is nonzero, against the g_SnoboPadMasks mask the instruction selects. On overlap
 * increments g_SnoboProgramCounter and returns 0, otherwise returns 1.
 */
// FUNCTION: FF7 0x0072a39e
int __cdecl Mini_SnowboardOpcodeWaitInputMask(SnowboardOpcodeWaitInput *instr)
{
    int inputBits;

    *(short *)&inputBits = *(short *)&g_SnoboStatePtr->inputFlags;
    if (instr->invert != 0) {
        *(short *)&inputBits = ~(inputBits & 0xffff);
    }
    if ((inputBits & 0xffff) & g_SnoboPadMasks[instr->maskIndex]) {
        g_SnoboProgramCounter++;
        return 0;
    }
    return 1;
}

/*
 * Advances g_SnoboProgramCounter: when the byte g_SnoboSpeedFlag is set
 * it becomes the byte at that offset in the table table, otherwise it
 * increments. Always returns 0.
 */
// FUNCTION: FF7 0x0072a40d
int __cdecl Mini_SnowboardOpcodeJumpIfSpeedFlag(unsigned char *table)
{
    if (g_SnoboSpeedFlag != 0) {
        g_SnoboProgramCounter = table[g_SnoboSpeedFlag];
    } else {
        g_SnoboProgramCounter++;
    }
    return 0;
}

/*
 * Opcode handler that clears the byte g_SnoboArmedResumeSlots[operand], indexed
 * by the operand byte, advances g_SnoboProgramCounter and returns
 * 0.
 */
// FUNCTION: FF7 0x0072a449
int __cdecl Mini_SnowboardOpcodeDisarmSlot(SnowboardByteOp *instr)
{
    g_SnoboArmedResumeSlots[instr->operand] = 0;
    g_SnoboProgramCounter++;
    return 0;
}

/*
 * Opcode handler that stores the signed operand byte into
 * g_SnoboCountdown, advances g_SnoboProgramCounter and returns 0.
 */
// FUNCTION: FF7 0x0072a471
int __cdecl Mini_SnowboardOpcodeStoreSignedOperand(SnowboardByteOp *instr)
{
    g_SnoboCountdown = instr->signedOperand;
    g_SnoboProgramCounter++;
    return 0;
}

/*
 * Opcode handler that does nothing but advance g_SnoboProgramCounter and
 * return 0 -- a no-op instruction.
 */
// FUNCTION: FF7 0x0072a496
int __cdecl Mini_SnowboardOpcodeNop(void)
{
    g_SnoboProgramCounter++;
    return 0;
}

/*
 * Zeroes the course assets' timeLeft, zeroes g_SnoboLastSfxId and sets g_SnoboLastSoundVolume
 * to 0x7F.
 */
// FUNCTION: FF7 0x0072a4ad
void __cdecl Mini_SnowboardResetRiderRecord(void)
{
    SnowboardCourseAssets *rec;

    rec = (SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets;
    *(int *)&rec->timeLeft = 0;
    g_SnoboLastSfxId = 0;
    g_SnoboLastSoundVolume = 0x7F;
}

/*
 * Sets the byte g_SnoboSlotFlags[slot] to 1. A one-line setter into a
 * four-byte flag array.
 */
// FUNCTION: FF7 0x0072a4dc
void __cdecl Mini_SnowboardMarkSlotFlag(int slot)
{
    g_SnoboSlotFlags.byIndex[slot] = 1;
}

/*
 * Selects g_pSnoboTurnState by g_SnoboStatePtr->courseIndex. When run is set,
 * initializes the action once using bit 0x8000 of riderState, resets the action
 * timer, invokes the low-byte-indexed action callback on the rider record with
 * its first-call flag and actionArg, increments the timer, then calls
 * Mini_SnowboardUpdateRiderSound.
 */
// FUNCTION: FF7 0x0072a4eb
void __cdecl Mini_SnowboardRunActionFrame(int *input, int actionArg, int run, int update)
{
    struct {
        float angle;
        float *matrix;
        float sinVal, cosVal;
        float matProduct[16], matYaw[16], matAngles[16];
        int flag;
        SnowboardAction action;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    g_pSnoboTurnState = &g_SnoboTurnStates[g_SnoboStatePtr->courseIndex];
    if (run != 0) {
        if ((*(unsigned short *)&g_SnoboStatePtr->riderState & 0x8000) != 0)
            frame.flag = 0;
        else {
            Mini_SnowboardResetInterpreterState();
            *(unsigned short *)&g_SnoboStatePtr->riderState |= 0x8000;
            frame.flag = 1;
            g_SnoboStatePtr->frameCount = 0;
        }
        frame.action = g_SnoboActionTable[*(unsigned short *)&g_SnoboStatePtr->riderState & 255];
        frame.action((int)&g_SnoboStatePtr->motionFlags, frame.flag, actionArg);
        (g_SnoboStatePtr->frameCount)++;
        Mini_SnowboardUpdateRiderSound((struct SnowboardRiderSound *)&g_SnoboStatePtr->motionFlags);
    }
    if (g_SnoboStatePtr->renderFrame == 1) {
        SetRotationMatrix4x4FromAngles_1((struct SnowboardRotationAngles *)&g_SnoboStatePtr->currentAngle0, (struct SnowboardFloatRowB *)frame.matAngles);
        frame.angle = g_SnoboStatePtr->velocity;
        frame.matrix = frame.matYaw;
        frame.sinVal = (double)(float)sin(frame.angle);
        frame.cosVal = (double)(float)cos(frame.angle);
        frame.matrix[0] = frame.cosVal;
        frame.matrix[1] = 0;
        frame.matrix[2] = frame.sinVal;
        frame.matrix[3] = 0;
        frame.matrix[4] = 0;
        frame.matrix[5] = 1;
        frame.matrix[6] = 0;
        frame.matrix[7] = 0;
        frame.matrix[8] = -frame.sinVal;
        frame.matrix[9] = 0;
        frame.matrix[10] = frame.cosVal;
        frame.matrix[11] = 0;
        frame.matrix[12] = 0;
        frame.matrix[13] = 0;
        frame.matrix[14] = 0;
        frame.matrix[15] = 1;
        MultiplyMatrix4x4Core((float(*)[4])frame.matAngles, (float(*)[4])frame.matYaw, (float(*)[4])frame.matProduct);
        MultiplyMatrix4x4Core((float(*)[4])frame.matProduct, (float(*)[4])((float *)&g_SnoboTurnRotateY90Matrix), (float(*)[4])g_SnoboStatePtr->turnMatrix);
        g_SnoboStatePtr->savedInput0 = input[0];
        g_SnoboStatePtr->savedInput1 = input[1];
        g_SnoboStatePtr->savedInput2 = input[2];
        ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->transform((SnowboardMatrix64 *)g_SnoboStatePtr->turnMatrix);
        if (update != 0)
            Mini_SnowboardEmitRiderModelRecord(actionArg);
    }
}

/*
 * Resets the interpreter state this file's opcode handlers use:
 * g_SnoboProgramCounter, g_SnoboLoopDepth, g_SnoboSpeedFlag and
 * g_SnoboCountdown all go to zero, the course assets' timeLeft and the rider record's
 * flags (g_SnoboStatePtr->motionFlags) are cleared, and the
 * four bytes of each of the g_SnoboArmedResumeSlots and g_SnoboSlotFlags
 * flag arrays are zeroed by a single loop.
 */
// FUNCTION: FF7 0x0072a7c4
void __cdecl Mini_SnowboardResetInterpreterState(void)
{
    int i;
    SnowboardCourseAssets *assets;

    g_SnoboProgramCounter = 0;
    g_SnoboLoopDepth = 0;
    g_SnoboSpeedFlag = 0;
    g_SnoboCountdown = 0;
    assets = (SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets;
    *(int *)&assets->timeLeft = 0;
    g_SnoboStatePtr->motionFlags = 0;
    for (i = 0; i < 4; i++) {
        g_SnoboArmedResumeSlots[i] = 0;
        g_SnoboSlotFlags.byIndex[i] = 0;
    }
}

/*
 * Derives a narrowed short height delta by truncating the float difference and
 * shifting right by 12. Clears g_SnoboRiderModelFlag once delta is
 * nonpositive, or sets it when a nonzero action-specific short threshold is
 * exceeded.
 */
// FUNCTION: FF7 0x0072a840
void __cdecl Mini_SnowboardEmitRiderModelRecord(int unused)
{
    struct {
        float angle;
        float *matrix;
        float sinVal, cosVal;
        SnowboardMatrixRecord *p2, *p1;
        float vector[3];
        SnowboardMatrix64 matAngles, matYaw, matModel;
        short limit, pad0;
        short delta, pad1;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.delta = (int)(g_SnoboStatePtr->terrainHeight - g_SnoboStatePtr->relPosY) >> 12;
    if (g_SnoboRiderModelFlag != 0) {
        if (frame.delta <= 0)
            g_SnoboRiderModelFlag = 0;
    } else {
        frame.limit = g_SnoboActionHeightLimits[*(signed char *)&g_SnoboStatePtr->riderState];
        if (frame.limit != 0 && frame.limit < frame.delta)
            g_SnoboRiderModelFlag = 1;
    }
    if (g_SnoboRiderModelFlag != 0) {
        SetIdentityMatrix4x4((float(*)[4])frame.matModel.v);
        Mini_SnowboardWriteRelativePosition((struct SnowboardRelativePosition *)frame.vector);
        SetRotationMatrix4x4FromAngles_1((struct SnowboardRotationAngles *)&g_SnoboStatePtr->targetAngle0, (struct SnowboardFloatRowB *)frame.matAngles.v);
        frame.angle = -g_SnoboStatePtr->velocity;
        frame.matrix = frame.matYaw.v;
        frame.sinVal = (double)(float)sin(frame.angle);
        frame.cosVal = (double)(float)cos(frame.angle);
        frame.matrix[0] = frame.cosVal;
        frame.matrix[1] = 0;
        frame.matrix[2] = frame.sinVal;
        frame.matrix[3] = 0;
        frame.matrix[4] = 0;
        frame.matrix[5] = 1;
        frame.matrix[6] = 0;
        frame.matrix[7] = 0;
        frame.matrix[8] = -frame.sinVal;
        frame.matrix[9] = 0;
        frame.matrix[10] = frame.cosVal;
        frame.matrix[11] = 0;
        frame.matrix[12] = 0;
        frame.matrix[13] = 0;
        frame.matrix[14] = 0;
        frame.matrix[15] = 1;
        MultiplyMatrix4x4Core((float(*)[4])frame.matAngles.v, (float(*)[4])frame.matYaw.v, (float(*)[4])frame.matModel.v);
        frame.matModel.v[12] = frame.vector[0];
        frame.matModel.v[13] = g_SnoboStatePtr->terrainHeight * 0.000244140625f - g_SnoboStatePtr->originY;
        frame.matModel.v[14] = frame.vector[2];
        if (g_SnoboModeFlag == 1) {
            frame.p1 = (SnowboardMatrixRecord *)(((unsigned char *)g_SnoboMatrixRecords) + g_SnoboMatrixRecordCount * 76);
            g_SnoboMatrixRecordCount++;
            *(SnowboardMatrix64 *)frame.p1 = frame.matModel;
            frame.p1->kind = 0;
            frame.p1->actionCode = 0x110;
            frame.p1->animFrame = 3;
            frame.p1->drawFlags = 2;
        } else {
            frame.p2 = (SnowboardMatrixRecord *)(((unsigned char *)g_SnoboMatrixRecords) + g_SnoboMatrixRecordCount * 76);
            g_SnoboMatrixRecordCount++;
            *(SnowboardMatrix64 *)frame.p2 = frame.matModel;
            frame.p2->kind = 0;
            frame.p2->actionCode = 0xAD;
            frame.p2->animFrame = 3;
            frame.p2->drawFlags = 2;
        }
    }
}

/*
 * One of the family of two-argument state handlers in this TU: when onEntry (the
 * on-entry flag) is nonzero it zeroes clearedActionWordA, clearedActionWordB and clearedActionWordC of the race state
 * pointed to by g_SnoboStatePtr, then
 * tail-calls Mini_SnowboardRunOpcodeFrame in every case. unused is accepted and
 * never used.
 */
// FUNCTION: FF7 0x0072ab5e
void __cdecl Mini_SnowboardActionEnterAndStep(int unused, int onEntry)
{
    if (onEntry != 0) {
        g_SnoboStatePtr->clearedActionWordC = 0;
        g_SnoboStatePtr->clearedActionWordB = 0;
        g_SnoboStatePtr->clearedActionWordA = 0;
    }
    Mini_SnowboardRunOpcodeFrame();
}

/*
 * Runs the animation setup helper unless the high animation flag is set and
 * always runs the next helper. When the assets step field is zero, repeatedly
 * dispatches commands below opcode fourteen until a handler returns nonzero or
 * the opcode is out of range.
 */
// FUNCTION: FF7 0x0072ab9d
void __cdecl Mini_SnowboardRunOpcodeFrame(void)
{
    int *opcodeAddr;
    float stepValue;
    if ((*(unsigned short *)&g_SnoboStatePtr->riderState & 0x8000) == 0) {
        Mini_SnowboardResetInterpreterState();
    }
    Mini_SnowboardTakeArmedResumeSlot();
    stepValue = ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->timeLeft;
    if (stepValue == 0.0f) {
        while (1) { /* Constant condition kept for /Od branch/register layout; see lib/codegen.h. */
            opcodeAddr = (int *)g_pSnoboTurnState->opcodeBase + ((*(unsigned short *)&g_SnoboStatePtr->riderState & 255) << 6) + g_SnoboProgramCounter;
            if (*(unsigned char *)opcodeAddr >= 14) {
                break;
            }
            if (g_SnoboOpcodeTable[*(unsigned char *)opcodeAddr]((int)opcodeAddr) != 0) {
                break;
            }
        }
    }
    ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->step(1.0f);
}

/*
 * Finds the first of four entries whose g_SnoboArmedResumeSlots and
 * g_SnoboSlotFlags bytes are both nonzero, restores g_SnoboProgramCounter
 * from g_SnoboResumePcs, clears those flags and the course assets' timeLeft,
 * then stops.
 */
// FUNCTION: FF7 0x0072ac5d
void __cdecl Mini_SnowboardTakeArmedResumeSlot(void)
{
    struct {
        SnowboardCourseAssets *p;
        int i;
    } x;

    for (x.i = 0; x.i < 4; x.i++) {
        if (g_SnoboArmedResumeSlots[x.i] != 0 && g_SnoboSlotFlags.byIndex[x.i] != 0) {
            g_SnoboProgramCounter = g_SnoboResumePcs[x.i];
            g_SnoboSlotFlags.byIndex[x.i] = 0;
            g_SnoboArmedResumeSlots[x.i] = 0;
            x.p = (SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets;
            *(int *)&x.p->timeLeft = 0;
            break;
        }
    }
}

/*
 * Clears two rider state fields, sets the shared speed flag and updates
 * animation. Chooses action state from jump input, left/right input with
 * speed-dependent turning, fast action or slow action in retained priority
 * order, adjusting yaw directly for low-speed turning, then runs the rider
 * update helper.
 */
// FUNCTION: FF7 0x0072acdb
void __cdecl Mini_SnowboardUpdateRiderControls(SnowboardRiderControls *controls)
{
    controls->turnRate = 0;
    controls->actionMode = 0;
    g_SnoboSpeedFlag = controls->speed < 256;
    Mini_SnowboardRunOpcodeFrame();
    if ((g_SnoboStatePtr->modeFlags & INPUT_CROSS) != 0 && controls->turnStep < 8) {
        controls->actionCode = Mini_SnowboardChooseRiderActionCode((struct SnowboardRiderState *)controls);
    } else if ((g_SnoboStatePtr->inputFlags & INPUT_LEFT) != 0) {
        if (controls->speed > 32) {
            controls->actionCode = 0x11;
        } else {
            controls->heading -= 0.049087387f;
        }
    } else if ((g_SnoboStatePtr->inputFlags & INPUT_RIGHT) != 0) {
        if (controls->speed > 32) {
            controls->actionCode = 0x12;
        } else {
            controls->heading += 0.049087387f;
        }
    } else if ((g_SnoboStatePtr->inputFlags & (INPUT_DOWN | INPUT_SQUARE)) != 0 && controls->speed > 256) {
        controls->actionCode = 0x16;
    } else if (controls->speed < 256 && (g_SnoboStatePtr->inputFlags & INPUT_UP) != 0) {
        controls->actionCode = 2;
    }
    /* Retail caller passes -1 arg(s) to 1-parameter `Mini_SnowboardTurnYawTowardVelocity` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardTurnYawTowardVelocity)((int)controls);
}

/*
 * Optionally resets left-turn state and assets, eases turn magnitude toward an
 * input-selected target of zero/32/128 and interpolates the left-turn asset.
 * Applies extra yaw above magnitude 32, updates the turn timer/vector and
 * chooses subsequent action from collision, jump, turn release, fast and slow
 * inputs in priority order.
 */
// FUNCTION: FF7 0x0072ae42
void __cdecl Mini_SnowboardActionTurnLeft(SnowboardRiderState *rider, int onEntry, int extra)
{
    int magnitude, step;
    if (onEntry != 0) {
        rider->turnAmount = 0;
        rider->turnOffset = 0;
        rider->actionMode = 0;
        ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->reset(g_pSnoboTurnState->resetValue);
    }
    magnitude = (g_SnoboStatePtr->inputFlags & INPUT_LEFT) ? ((g_SnoboStatePtr->inputFlags & (INPUT_L1 | INPUT_R1)) ? 128 : 32) : 0;
    step = (g_SnoboStatePtr->inputFlags & (INPUT_L1 | INPUT_R1)) ? 2 : 1;
    if (magnitude == 0)
        step <<= 1;
    if (rider->turnAmount < magnitude) {
        rider->turnAmount += (short)step;
        if (rider->turnAmount > magnitude)
            rider->turnAmount = (short)magnitude;
    } else if (rider->turnAmount > magnitude) {
        rider->turnAmount -= (short)step;
        if (rider->turnAmount < 0)
            rider->turnAmount = 0;
    }
    magnitude = rider->turnAmount;
    if (magnitude > 32) {
        rider->turnRate = (float)(-(magnitude - 32) * 8) * 0.0015339808f;
        magnitude = 32;
    } else
        rider->turnRate = 0.0f;
    ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->blendFrames(-1, g_pSnoboTurnState->leftTurnValue, (float)(magnitude * 128) / 4096.0f);
    if (rider->turnAmount > 32)
        rider->turnOffset += (rider->turnAmount >> 5);
    else if (rider->turnOffset != 0)
        (rider->turnOffset)--;
    /* Retail caller passes -1 arg(s) to 2-parameter `Mini_SnowboardRotateRiderVectorByTurn` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardRotateRiderVectorByTurn)((int)rider, -rider->turnAmount, extra);
    Mini_SnowboardTurnYawTowardVelocity(rider);
    if (Mini_SnowboardTurnMagnitudeOverLimit((struct SnowboardRiderControls *)rider))
        rider->actionCode = 23;
    else if ((g_SnoboStatePtr->modeFlags & INPUT_CROSS) != 0 && rider->airFrames < 8)
        rider->actionCode = Mini_SnowboardChooseRiderActionCode(rider);
    else if (rider->turnAmount == 0)
        rider->actionCode = (g_SnoboStatePtr->inputFlags & INPUT_RIGHT) ? 18 : 1;
    else if ((g_SnoboStatePtr->inputFlags & (INPUT_DOWN | INPUT_SQUARE)) != 0 && rider->speed > 256)
        rider->actionCode = 22;
    else if (rider->speed < 256 && (g_SnoboStatePtr->inputFlags & INPUT_UP) != 0)
        rider->actionCode = 2;
}

/*
 * Optionally resets right-turn state and assets, eases turn magnitude toward
 * an input-selected target of zero/32/128 and interpolates the right-turn
 * asset. Applies extra yaw above magnitude 32, updates the turn timer/vector
 * and chooses subsequent action from collision, jump, turn release, fast and
 * slow inputs in priority order.
 */
// FUNCTION: FF7 0x0072b117
void __cdecl Mini_SnowboardActionTurnRight(SnowboardRiderState *rider, int onEntry, int extra)
{
    int magnitude, step;
    if (onEntry != 0) {
        rider->turnAmount = 0;
        rider->turnOffset = 0;
        rider->actionMode = 0;
        ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->reset(g_pSnoboTurnState->resetValue);
    }
    magnitude = (g_SnoboStatePtr->inputFlags & INPUT_RIGHT) ? ((g_SnoboStatePtr->inputFlags & (INPUT_L1 | INPUT_R1)) ? 128 : 32) : 0;
    step = (g_SnoboStatePtr->inputFlags & (INPUT_L1 | INPUT_R1)) ? 2 : 1;
    if (magnitude == 0)
        step <<= 1;
    if (rider->turnAmount < magnitude) {
        rider->turnAmount += (short)step;
        if (rider->turnAmount > magnitude)
            rider->turnAmount = (short)magnitude;
    } else if (rider->turnAmount > magnitude) {
        rider->turnAmount -= (short)step;
        if (rider->turnAmount < 0)
            rider->turnAmount = 0;
    }
    magnitude = rider->turnAmount;
    if (magnitude > 32) {
        rider->turnRate = (float)((magnitude - 32) * 8) * 0.0015339808f;
        magnitude = 32;
    } else
        rider->turnRate = 0.0f;
    ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->blendFrames(-1, g_pSnoboTurnState->rightTurnValue, (float)(magnitude * 128) / 4096.0f);
    if (rider->turnAmount > 32)
        rider->turnOffset += (rider->turnAmount >> 5);
    else if (rider->turnOffset != 0)
        (rider->turnOffset)--;
    /* Retail caller passes -1 arg(s) to 2-parameter `Mini_SnowboardRotateRiderVectorByTurn` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardRotateRiderVectorByTurn)((int)rider, rider->turnAmount, extra);
    Mini_SnowboardTurnYawTowardVelocity(rider);
    if (Mini_SnowboardTurnMagnitudeOverLimit((struct SnowboardRiderControls *)rider))
        rider->actionCode = 24;
    else if ((g_SnoboStatePtr->modeFlags & INPUT_CROSS) != 0 && rider->airFrames < 8)
        rider->actionCode = Mini_SnowboardChooseRiderActionCode(rider);
    else if (rider->turnAmount == 0)
        rider->actionCode = (g_SnoboStatePtr->inputFlags & INPUT_LEFT) ? 17 : 1;
    else if ((g_SnoboStatePtr->inputFlags & (INPUT_DOWN | INPUT_SQUARE)) != 0 && rider->speed > 256)
        rider->actionCode = 22;
    else if (rider->speed < 256 && (g_SnoboStatePtr->inputFlags & INPUT_UP) != 0)
        rider->actionCode = 2;
}

// Returns 6 when rider->speed exceeds 0x400 and either bit 0x8 of probeFlags (its low byte) or
// bit 0x1 of the chainBitTable entry at chainIndex is set. Otherwise it returns 5 when inputFlags
// has bit 0x8000 set, 4 for bit 0x2000, and 3 when neither is set.
// FUNCTION: FF7 0x0072b3e7
int __cdecl Mini_SnowboardChooseRiderActionCode(SnowboardRiderState *rider)
{
    if (rider->speed > 1024) {
        if ((*(unsigned char *)&g_SnoboStatePtr->probeFlags & 8) != 0) {
            return 6;
        }
        if (((unsigned char *)((SnowboardSegment *)(g_SnoboStatePtr->segmentPtr))->chainBitTable)[g_SnoboStatePtr->chainIndex] & 1) {
            return 6;
        }
    }
    if ((g_SnoboStatePtr->inputFlags & INPUT_LEFT) != 0) {
        return 5;
    }
    if ((g_SnoboStatePtr->inputFlags & INPUT_RIGHT) != 0) {
        return 4;
    }
    return 3;
}

/*
 * Returns for rider state above 0x18. Otherwise scales the supplied turn
 * according to squared speed and, for state above eight, remaining state
 * range.
 */
// FUNCTION: FF7 0x0072b483
void __cdecl Mini_SnowboardRotateRiderVectorByTurn(SnowboardRiderTurn *turn, int turnAmount)
{
    GfxHomogeneousPoint rotVec;
    float angle;
    int damping;

    if (turn->turnTimer > 24) {
        return;
    }
    damping = turn->turnRate * turn->turnRate >> 15;
    turnAmount = turnAmount * (384 - damping) / 384;
    if (turn->turnTimer > 8) {
        turnAmount = turnAmount * (24 - turn->turnTimer) >> 4;
    }
    angle = (float)(turnAmount >> 2) * 0.0015339808f;
    Mini_SnowboardRotateVectorAboutYToDest(angle, (char *)turn + 0x30, &rotVec);
    damping = 0x4000 - (damping * abs(turnAmount) >> 4) >> 2;
    turn->turnVectorX = (float)damping * rotVec.x / 4096.0f;
    turn->turnVectorZ = (float)damping * rotVec.z / 4096.0f;
}

/*
 * Applies a Y rotation using a complete 16-float local matrix. The explicit
 * float-to-double casts retain VC5's original single-precision FST
 * temporaries.
 */
// FUNCTION: FF7 0x0072b562
void __cdecl Mini_SnowboardRotateVectorAboutYToDest(float angle, void *vector, void *dest)
{
    struct {
        float *ptr;
        float sine, cosine;
        float matrix[16];
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.ptr = frame.matrix;
    frame.sine = (double)(float)sin(angle);
    frame.cosine = (double)(float)cos(angle);
    frame.ptr[0] = frame.cosine;
    frame.ptr[1] = 0.0f;
    frame.ptr[2] = frame.sine;
    frame.ptr[3] = 0.0f;
    frame.ptr[4] = 0.0f;
    frame.ptr[5] = 1.0f;
    frame.ptr[6] = 0.0f;
    frame.ptr[7] = 0.0f;
    frame.ptr[8] = -frame.sine;
    frame.ptr[9] = 0.0f;
    frame.ptr[10] = frame.cosine;
    frame.ptr[11] = 0.0f;
    frame.ptr[12] = 0.0f;
    frame.ptr[13] = 0.0f;
    frame.ptr[14] = 0.0f;
    frame.ptr[15] = 1.0f;
    RotateVector3ColVec(frame.matrix, vector, dest);
}

// Predicate over the rider record. Returns 0 outright when turnStep, the airborne frame counter
// that Mini_SnowboardIntegrateVerticalMotion maintains, is nonzero. Otherwise it returns whether
// turnLimit exceeds 0x8C minus (speed * speed >> 16), so the threshold falls off quadratically with
// the speed-like field speed.
// FUNCTION: FF7 0x0072b63f
int __cdecl Mini_SnowboardTurnMagnitudeOverLimit(SnowboardRiderControls *rider)
{
    if (rider->turnStep != 0) {
        return 0;
    } else {
        return 0x8C - (rider->speed * rider->speed >> 16) < rider->turnLimit;
    }
}

/*
 * Clears the rider's turnRate, calls Mini_SnowboardRunOpcodeFrame, then
 * passes rider to Mini_SnowboardTurnYawTowardVelocity.
 */
// FUNCTION: FF7 0x0072b67e
void __cdecl Mini_SnowboardActionSlots3To5RunOpcodeFrameTurnYaw(SnowboardRiderState *rider)
{
    *(int *)&rider->turnRate = 0;
    Mini_SnowboardRunOpcodeFrame();
    Mini_SnowboardTurnYawTowardVelocity(rider);
}

/*
 * Clears the rider's turnRate, calls Mini_SnowboardRunOpcodeFrame, then
 * passes rider to Mini_SnowboardTurnYawTowardVelocity. This source repeats the
 * operation of Mini_SnowboardActionSlots3To5RunOpcodeFrameTurnYaw.
 */
// FUNCTION: FF7 0x0072b69e
void __cdecl Mini_SnowboardActionSlot6RunOpcodeFrameTurnYaw(SnowboardRiderState *rider)
{
    *(int *)&rider->turnRate = 0;
    Mini_SnowboardRunOpcodeFrame();
    Mini_SnowboardTurnYawTowardVelocity(rider);
}

/*
 * On entry reduces horizontal velocity by one-third in normal mode or one-half
 * otherwise, initializes signed turn impulse from action code and increments
 * the collision counter. Adds a random input-dependent turn, rotates velocity
 * and eases the impulse toward zero by two, then updates animation and rider
 * state.
 */
// FUNCTION: FF7 0x0072b6be
void __cdecl Mini_SnowboardActionImpactTurn(SnowboardRiderState *rider, int onEntry)
{
    struct {
        float factor;
        short angle, pad;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    if (onEntry) {
        if (g_SnoboModeFlag == 0)
            frame.factor = 0.333333343f;
        else
            frame.factor = 0.5f;
        rider->turnImpulse = rider->actionIndex == 8 ? -24 : 24;
        rider->turnRate = 0;
        rider->velocityX *= frame.factor;
        rider->velocityZ *= frame.factor;
        rider->actionMode = 0;
        (g_SnoboStatePtr->spinCount)++;
    }
    frame.angle = (g_SnoboStatePtr->inputFlags & INPUT_LEFT) ? -((rand() & 15) + 4) : ((g_SnoboStatePtr->inputFlags & INPUT_RIGHT) ? (rand() & 15) + 4 : 0);
    frame.angle += rider->turnImpulse;
    Mini_SnowboardRotateVectorAboutYInPlace(frame.angle * 0.0015339808305725455f, &rider->velocityX);
    if (rider->turnImpulse)
        rider->turnImpulse += rider->turnImpulse > 0 ? -2 : 2;
    Mini_SnowboardRunOpcodeFrame();
    Mini_SnowboardTurnYawTowardVelocity(rider);
}

/*
 * Builds a 4x4 Y-axis rotation matrix from sin/cos(angle), rotates the three-
 * component input vector through RotateVector3ColVec into a local result, then
 * copies that result back in place. Intermediate float-to-double casts
 * preserve the retained single-precision x87 stores.
 */
// FUNCTION: FF7 0x0072b828
void __cdecl Mini_SnowboardRotateVectorAboutYInPlace(float angle, void *vector)
{
    struct {
        float *ptr;
        float sine, cosine;
        float matrix[16];
        SnowboardVec3 result;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.ptr = frame.matrix;
    frame.sine = (double)(float)sin(angle);
    frame.cosine = (double)(float)cos(angle);
    frame.ptr[0] = frame.cosine;
    frame.ptr[1] = 0.0f;
    frame.ptr[2] = frame.sine;
    frame.ptr[3] = 0.0f;
    frame.ptr[4] = 0.0f;
    frame.ptr[5] = 1.0f;
    frame.ptr[6] = 0.0f;
    frame.ptr[7] = 0.0f;
    frame.ptr[8] = -frame.sine;
    frame.ptr[9] = 0.0f;
    frame.ptr[10] = frame.cosine;
    frame.ptr[11] = 0.0f;
    frame.ptr[12] = 0.0f;
    frame.ptr[13] = 0.0f;
    frame.ptr[14] = 0.0f;
    frame.ptr[15] = 1.0f;
    RotateVector3ColVec(frame.matrix, vector, &frame.result);
    *(SnowboardVec3 *)vector = frame.result;
}

/*
 * Optionally marks rider state one and, while the boost byte is nonzero, adds
 * a yaw-rotated backward vector and decrements that byte. Applies input-
 * selected yaw/vector turning scaled by speed, derives the shared speed/input
 * flag and updates animation, clearing rider state unless action code two
 * remains.
 */
// FUNCTION: FF7 0x0072b919
void __cdecl Mini_SnowboardActionSteerWithPush(SnowboardRiderState *rider, int onEntry)
{
    struct {
        GfxVec3Dual vector;
        float turn;
        float angularStep;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */

    if (onEntry != 0) {
        rider->actionMode = 1;
    }
    if (g_SnoboCountdown != 0) {
        frame.vector.x = 0.0f;
        frame.vector.yBits = 0;
        frame.vector.z = -12288.0f;
        Mini_SnowboardRotateVectorAboutYInPlace(rider->heading, &frame.vector.x);
        rider->velocityX += frame.vector.x;
        rider->velocityZ += frame.vector.z;
        g_SnoboCountdown--;
    }
    frame.angularStep = (float)(32 - (rider->speed >> 4)) * 0.0015339808f;
    frame.turn = (g_SnoboStatePtr->inputFlags & INPUT_LEFT) ? -frame.angularStep : ((g_SnoboStatePtr->inputFlags & INPUT_RIGHT) ? frame.angularStep : 0.0f);
    if (frame.turn != 0.0f) {
        rider->heading += frame.turn;
        Mini_SnowboardRotateVectorAboutYInPlace(frame.turn, &rider->velocityX);
    }
    g_SnoboSpeedFlag = !(rider->speed < 256 && (g_SnoboStatePtr->inputFlags & INPUT_UP) != 0);
    Mini_SnowboardRunOpcodeFrame();
    if ((rider->actionCode & 0xFF) != 2) {
        rider->actionMode = 0;
    }
}

// For a nonzero onEntry it copies g_SnoboSpinSpeedChoice into g_SnoboSpeedFlag, clears
// velocityX and velocityZ, and sets bit 0x1 of flags. It then calls
// Mini_SnowboardRunOpcodeFrame and, while g_SnoboCountdown is nonzero, moves heading toward the
// state's flags scaled to an angle, using Mini_SnowboardApproachAngle.
// FUNCTION: FF7 0x0072baa1
void __cdecl Mini_SnowboardActionResetVelocityAlignYaw(SnowboardRiderState *rider, int onEntry)
{
    if (onEntry != 0) {
        g_SnoboSpeedFlag = g_SnoboSpinSpeedChoice;
        rider->velocityX = 0;
        rider->velocityZ = 0;
        rider->flags |= 1;
    }
    Mini_SnowboardRunOpcodeFrame();
    if (g_SnoboCountdown != 0) {
        rider->heading = Mini_SnowboardApproachAngle((float)g_SnoboStatePtr->flags * 0.0015339808305725455f, rider->heading, 0.024543693f);
    }
}

// On entry (onEntry nonzero) it zeroes velocityZ and velocityX and sets bit 0x1 of flags. Every
// call then sets g_SnoboSpeedFlag to whether bit 0x1000 of the held-button mask inputFlags is set,
// and calls Mini_SnowboardRunOpcodeFrame.
// FUNCTION: FF7 0x0072bb26
void __cdecl Mini_SnowboardActionResetVelocity(SnowboardRiderState *rider, int onEntry)
{
    if (onEntry != 0) {
        rider->velocityZ = 0;
        rider->velocityX = 0;
        rider->flags |= 1;
    }
    g_SnoboSpeedFlag = (g_SnoboStatePtr->inputFlags & INPUT_UP) != 0;
    Mini_SnowboardRunOpcodeFrame();
}

/*
 * Optionally clears turn fields and sets rider state four, eases magnitude
 * toward 32 while action input permits or toward zero otherwise and
 * interpolates braking assets with a sine-derived factor. At state zero damps
 * horizontal velocity by 1/32 and updates rider state.
 */
// FUNCTION: FF7 0x0072bb72
void __cdecl Mini_SnowboardActionBrake(SnowboardRiderState *rider, int onEntry)
{
    struct {
        float damping;
        int target, current;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    if (onEntry) {
        rider->turnImpulse = 0;
        rider->turnAmount = 0;
        rider->actionMode = 4;
    }
    frame.current = rider->turnAmount;
    frame.target = (g_SnoboStatePtr->inputFlags & (INPUT_DOWN | INPUT_SQUARE)) && rider->turnImpulse == 0 ? 32 : 0;
    if (frame.target > frame.current)
        frame.current += 2;
    else if (frame.target < frame.current) {
        frame.current -= 2;
        if (frame.current < 0)
            frame.current = 0;
    }
    rider->turnAmount = frame.current;
    ((SnowboardCourseAssets *)g_SnoboStatePtr->courseAssets)->blendFrames(g_pSnoboTurnState->brakeFrom, g_pSnoboTurnState->brakeTo, (float)-SinFixed((frame.current << 5) + 0x800) / 4096.0f);
    if (rider->airFrames == 0) {
        frame.damping = 0.03125f;
        rider->velocityX -= rider->velocityX * frame.damping;
        rider->velocityZ -= rider->velocityZ * frame.damping;
        Mini_SnowboardTurnYawTowardVelocity(rider);
    }
    if (rider->turnAmount == 0) {
        rider->actionCode = 1;
        rider->actionMode = 0;
    }
}

// On entry (isEntry nonzero) it seeds the spin state on riderState: turnImpulse = 0xFF80 (-128, the
// signed target), spinRate = 0, frameCountdown = 0x40 (a 64-frame countdown), turnRate and
// actionMode zeroed, and spinCount in the state is incremented. It then calls
// Mini_SnowboardRotateRiderVectorByTurn with -turnAmount and mode, and Mini_SnowboardUpdateSpinRate
// with mode.
// FUNCTION: FF7 0x0072bcce
void __cdecl Mini_SnowboardActionBeginSpinNegative(SnowboardRiderState *riderState, int isEntry, int mode)
{
    if (isEntry != 0) {
        riderState->turnImpulse = 0xFF80;
        riderState->spinRate = 0;
        riderState->frameCountdown = 64;
        riderState->turnRate = 0;
        riderState->actionMode = 0;
        (g_SnoboStatePtr->spinCount)++;
    }
    /* Retail caller passes -1 arg(s) to 2-parameter `Mini_SnowboardRotateRiderVectorByTurn` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardRotateRiderVectorByTurn)((int)riderState, -riderState->turnAmount, mode);
    /* Retail caller passes -1 arg(s) to 1-parameter `Mini_SnowboardUpdateSpinRate` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardUpdateSpinRate)((int)riderState, mode);
}

// Identical to Mini_SnowboardActionBeginSpinNegative (at 0x0072bcce) except that turnImpulse is
// seeded to 0x80 rather than 0xFF80, giving the opposite spin direction. Otherwise it seeds
// spinRate, frameCountdown (0x40), turnRate and actionMode the same way, increments spinCount, then calls
// Mini_SnowboardRotateRiderVectorByTurn with -turnAmount and mode and Mini_SnowboardUpdateSpinRate
// with mode.
// FUNCTION: FF7 0x0072bd4d
void __cdecl Mini_SnowboardActionBeginSpinPositive(SnowboardRiderState *riderState, int isEntry, int mode)
{
    if (isEntry != 0) {
        riderState->turnImpulse = 0x80;
        riderState->spinRate = 0;
        riderState->frameCountdown = 64;
        riderState->turnRate = 0;
        riderState->actionMode = 0;
        (g_SnoboStatePtr->spinCount)++;
    }
    /* Retail caller passes -1 arg(s) to 2-parameter `Mini_SnowboardRotateRiderVectorByTurn` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardRotateRiderVectorByTurn)((int)riderState, -riderState->turnAmount, mode);
    /* Retail caller passes -1 arg(s) to 1-parameter `Mini_SnowboardUpdateSpinRate` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardUpdateSpinRate)((int)riderState, mode);
}

/*
 * Clears timer when speed is below 0x200. While the timer is nonzero, adds
 * targetSpin shifted right three to spinRate whenever they differ, then
 * decrements the timer.
 */
// FUNCTION: FF7 0x0072bdcc
void __cdecl Mini_SnowboardUpdateSpinRate(SnowboardSpinState *spinState)
{
    int rate;

    if (spinState->speed < 512) {
        spinState->timer = 0;
    }
    if (spinState->timer != 0) {
        if (spinState->targetSpin != spinState->spinRate) {
            spinState->spinRate += (short)(spinState->targetSpin >> 3);
        }
        (spinState->timer)--;
    } else if (spinState->spinRate != 0) {
        spinState->spinRate -= (short)(spinState->targetSpin >> 1);
    } else {
        g_SnoboSlotFlags.snowboardSpinSettledFlag = 1;
    }
    rate = spinState->spinRate;
    spinState->angle = rate * 0.0015339808f + spinState->angle;
    Mini_SnowboardRunOpcodeFrame();
}

// Entry handler for the halved-velocity action. On entry (isEntry nonzero) it halves velocityX and
// velocityZ, negating both first when the low byte of actionCode is 0xC. It zeroes turnRate and state,
// adds 2 to spinCount in g_SnoboStatePtr, and sets g_SnoboSpinSpeedChoice to tick % 3 + 1 when speed
// exceeds 0x500, otherwise to 0. Every call, entry or not, damps the velocity components when
// g_SnoboCountdown is set, runs Mini_SnowboardRunOpcodeFrame, and turns yaw toward the velocity.
// FUNCTION: FF7 0x0072be90
void __cdecl Mini_SnowboardActionBeginHalvedVelocity(SnowboardRiderPhysics *physics, int isEntry)
{
    float halfFactor;
    int choice;

    if (isEntry != 0) {
        halfFactor = 0.5f;
        if ((physics->actionCode & 0xFF) == 0xC) {
            physics->velocityX = -physics->velocityX;
            physics->velocityZ = -physics->velocityZ;
        }
        physics->velocityX *= halfFactor;
        physics->velocityZ *= halfFactor;
        physics->turnRate = 0;
        physics->state = 0;
        g_SnoboStatePtr->spinCount += 2;
        if (physics->speed > 1280) {
            choice = g_SnoboStatePtr->tick % 3 + 1;
        } else {
            choice = 0;
        }
        g_SnoboSpinSpeedChoice = choice;
    }
    if (g_SnoboCountdown != 0) {
        Mini_SnowboardDampVelocityComponents(physics);
    }
    Mini_SnowboardRunOpcodeFrame();
    /* Retail caller passes -1 arg(s) to 1-parameter `Mini_SnowboardTurnYawTowardVelocity` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardTurnYawTowardVelocity)((int)physics);
}

/*
 * When isEntry is nonzero, clears physics->turnRate and increments spinCount in
 * the race state. Every call then invokes
 * Mini_SnowboardDampVelocityComponents(physics), Mini_SnowboardRunOpcodeFrame and
 * Mini_SnowboardTurnYawTowardVelocity(physics) in order.
 */
// FUNCTION: FF7 0x0072bf8a
void __cdecl Mini_SnowboardActionUpdateDampedTurn(SnowboardRiderPhysics *physics, int isEntry)
{
    if (isEntry != 0) {
        physics->turnRate = 0;
        (g_SnoboStatePtr->spinCount)++;
    }
    Mini_SnowboardDampVelocityComponents(physics);
    Mini_SnowboardRunOpcodeFrame();
    /* Retail caller passes -1 arg(s) to 1-parameter `Mini_SnowboardTurnYawTowardVelocity` (__cdecl stack cleanup matches retail). */
    ((void(__cdecl *)(...))Mini_SnowboardTurnYawTowardVelocity)((int)physics);
}

// Returns at once when stepCount exceeds 4. Otherwise it damps the X and Z velocity components by
// 1/32 each. The state becomes 3 when speed is below 0x180. It then becomes 0, and g_SnoboSpeedFlag
// is set to 1, when the byte g_SnoboSpeedFlag is zero and speed is below 0x100, or when frameCount
// exceeds 0xF0. That later assignment overrides state 3.
// FUNCTION: FF7 0x0072bfd3
void __cdecl Mini_SnowboardDampVelocityComponents(SnowboardRiderPhysics *physics)
{
    float damping;

    damping = 0.03125f;
    if (physics->stepCount > 4) {
        return;
    }
    physics->velocityX -= physics->velocityX * damping;
    physics->velocityZ -= physics->velocityZ * damping;
    if (physics->speed < 384) {
        physics->state = 3;
    }
    if ((g_SnoboSpeedFlag == 0 && physics->speed < 256) || physics->frameCount > 240) {
        physics->state = 0;
        g_SnoboSpeedFlag = 1;
    }
}

/*
 * Calls Mini_SnowboardRunOpcodeFrame, then sets the record's actionCode to 2 when
 * g_SnoboCountdown is nonzero and bit 0x1000 of inputFlags is set.
 */
// FUNCTION: FF7 0x0072c075
void __cdecl Mini_SnowboardActionSetStateTwoOnFlag(SnowboardRiderState *record)
{
    Mini_SnowboardRunOpcodeFrame();
    if (g_SnoboCountdown != 0 && (g_SnoboStatePtr->inputFlags & INPUT_UP) != 0) {
        record->actionCode = 2;
    }
}

/*
 * Calls Mini_SnowboardRunOpcodeFrame and sets bit 0 of the record's flags. The meaning
 * of that bit is not visible from here.
 */
// FUNCTION: FF7 0x0072c0a9
void __cdecl Mini_SnowboardActionLatchFlag0(SnowboardRiderState *record)
{
    Mini_SnowboardRunOpcodeFrame();
    record->flags |= 1;
}

#pragma intrinsic(abs)

/*
 * Returns immediately in alternate mode one. Otherwise optionally resets the
 * angle ramp; while the shared flag is clear, damps horizontal velocity by
 * 1/16, raises ramp to 0x40 and subtracts it from yaw.
 */
// FUNCTION: FF7 0x0072c0c0
void __cdecl Mini_SnowboardActionTurnToTargetAngle(SnowboardRiderState *record, int resetFlag)
{
    int heading;
    float scale;

    if (g_SnoboModeFlag == 1) {
        return;
    }
    if (resetFlag != 0) {
        record->spinRate = 0;
    }
    if (g_SnoboSpeedFlag == 0) {
        scale = 0.0625f;
        record->velocityX -= record->velocityX * scale;
        record->velocityZ -= record->velocityZ * scale;
        if (record->spinRate < 0x40) {
            record->spinRate += 8;
        }
        record->heading -= (float)record->spinRate * 0.0015339808f;
        heading = (int)(record->heading * 651.8986206054688f);
        if (((abs(heading - g_SnoboStatePtr->rotationY) + 0x800) & 0xFFF) < 0x40) {
            g_SnoboSpeedFlag = 1;
            record->velocityZ = 0;
            record->velocityX = 0;
            record->flags = record->flags | 1;
        }
    }
    Mini_SnowboardRunOpcodeFrame();
}
#pragma function(abs)

/*
 * Turns the object toward its velocity when its signed speed is at least 128.
 * Unary plus retains the original intermediate FST before storing the angle.
 */
// FUNCTION: FF7 0x0072c1d4
void __cdecl Mini_SnowboardTurnYawTowardVelocity(SnowboardRiderState *arg)
{
    struct {
        float round, angle, y, x;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    if (arg->speed >= 128) {
        frame.x = arg->velocityX;
        frame.y = arg->velocityZ;
        frame.angle = +(frame.round = (float)atan2(frame.x, frame.y));
        arg->heading = Mini_SnowboardApproachAngle(frame.angle + 3.1415927f, arg->heading, 0.024543693f);
    }
}

/*
 * Unless motion flag bit 1 is set, updates horizontal velocity from scaled
 * acceleration when frictionLevel is below one, applying damping only when
 * acceleration and velocity signs agree and doubling changes in the eligible
 * ordinary mode. Otherwise applies power-of-two friction with a minimum shift
 * of 6.
 */
// FUNCTION: FF7 0x0072c23d
void __cdecl Mini_SnowboardIntegrateHorizontalMotion(SnowboardMotionState *motion, int extra)
{
    // Retail stack offsets distinguish named float/byte locals from compiler
    // conversion and comparison temporaries below the 0x3C-byte local frame.
    struct {
        float speedSquared;
        float scaledZ;
        float scaledX;
        float fixedScale;
        int frictionShift;
        float frictionFactor;
        unsigned char accelerationNonnegative;
        unsigned char accelerationSignPadding[3];
        float deltaZ;
        float accelerationZ;
        float deltaX;
        float accelerationX;
        unsigned char velocityNonnegative;
        unsigned char velocitySignPadding[3];
        float inverseScale;
        float damping;
        float inverseSpeed;
    } frame;

    if ((motion->flags & 1) == 0) {
        if (motion->frictionLevel < 1) {
            frame.inverseScale = 1.0f / (float)(1 << motion[1].flags);
            frame.accelerationX = motion->accelerationX * frame.inverseScale;
            *(int *)&frame.deltaX = *(int *)&motion->velocityX;
            frame.damping = 1.0f - (float)(motion->speed) / 2048.0f;
            frame.accelerationNonnegative = frame.accelerationX >= 0.0f;
            frame.velocityNonnegative = frame.deltaX >= 0.0f;
            if (frame.accelerationNonnegative != frame.velocityNonnegative) {
                frame.deltaX = frame.accelerationX;
            } else {
                frame.deltaX = frame.damping * frame.accelerationX;
            }
            frame.accelerationZ = motion->accelerationZ * frame.inverseScale;
            *(int *)&frame.deltaZ = *(int *)&motion->velocityZ;
            frame.accelerationNonnegative = frame.accelerationZ >= 0.0f;
            frame.velocityNonnegative = frame.deltaZ >= 0.0f;
            if (frame.accelerationNonnegative != frame.velocityNonnegative) {
                frame.deltaZ = frame.accelerationZ;
            } else {
                frame.deltaZ = frame.damping * frame.accelerationZ;
            }
            if (g_SnoboModeFlag == 0 && g_SnoboStatePtr->pickupFlag != 0) {
                frame.deltaX *= 2.0f;
                frame.deltaZ *= 2.0f;
            }
            motion->velocityX += frame.deltaX;
            motion->velocityZ += frame.deltaZ;
            if ((motion->mode & 0xFF) < 3 || (motion->mode & 0xFF) > 6) {
                if ((*(unsigned char *)&g_SnoboStatePtr->probeFlags & 8) != 0) {
                    motion->speedFloat = (float)((motion->speed << 11) / 2048);
                    motion->accelY = 0;
                }
            }
        } else {
            frame.frictionShift = 0x10 - (motion->frictionLevel >> 2);
            if (frame.frictionShift < 6) {
                frame.frictionShift = 6;
            }
            frame.frictionFactor = 1.0f / (float)(1 << frame.frictionShift);
            motion->velocityX -= motion->velocityX * frame.frictionFactor;
            motion->velocityZ -= motion->velocityZ * frame.frictionFactor;
        }
        frame.inverseSpeed = 1.0f / (float)sqrt(frame.speedSquared = motion->velocityX * motion->velocityX + motion->velocityZ * motion->velocityZ);
        motion->directionX = motion->velocityX * frame.inverseSpeed;
        motion->directionY = 0;
        motion->directionZ = motion->velocityZ * frame.inverseSpeed;
        motion->posX += motion->velocityX;
        motion->posZ += motion->velocityZ;
    }
    frame.fixedScale = 0.00390625f;
    frame.scaledX = motion->velocityX * frame.fixedScale;
    motion->speed = (short)(float)sqrt((frame.scaledZ = motion->velocityZ * frame.fixedScale) * frame.scaledZ + frame.scaledX * frame.scaledX);
}

// Integrates the vertical axis: velocityY gains accelY, then posY gains velocityY. While
// g_SnoboModeFlag is zero, the byte chainBitTable + chainIndex of segmentPtr has bit 0x20 set, and
// counter is zero, posY is snapped to limitY. Once posY exceeds limitY, posY is set to limitY, accelY
// takes the old velocityY, velocityY and counter are cleared, and g_SnoboSlotFlags.landedFlag is set to
// 1. accelY then drops by 4096.0f when it exceeds 4096.0f, and otherwise becomes 0x45800000, the
// bit pattern of 4096.0f. Below the limit, counter increments and accelY becomes 0x45800000.
// FUNCTION: FF7 0x0072c586
void __cdecl Mini_SnowboardIntegrateVerticalMotion(void *record)
{
    ((SnowboardVerticalMotion *)record)->velocityY += ((SnowboardVerticalMotion *)record)->accelY;
    ((SnowboardVerticalMotion *)record)->posY += ((SnowboardVerticalMotion *)record)->velocityY;
    if (g_SnoboModeFlag == 0 && (*(unsigned char *)((char *)((SnowboardSegment *)(g_SnoboStatePtr->segmentPtr))->chainBitTable + g_SnoboStatePtr->chainIndex) & 0x20) != 0 && ((SnowboardVerticalMotion *)record)->counter == 0) {
        ((SnowboardVerticalMotionTail *)record)->posY = ((SnowboardVerticalMotion *)record)->limitY;
    }
    if (((SnowboardVerticalMotion *)record)->posY > ((SnowboardVerticalMotionTail *)record)->limitY) {
        ((SnowboardVerticalMotionTail *)record)->posY = ((SnowboardVerticalMotion *)record)->limitY;
        ((SnowboardVerticalMotionTail *)record)->accelY = ((SnowboardVerticalMotionTail *)record)->velocityY;
        ((SnowboardVerticalMotionTail *)record)->velocityY = 0;
        ((SnowboardVerticalMotion *)record)->counter = 0;
        (g_SnoboSlotFlags.landedFlag) = 1;
        if (((SnowboardVerticalMotion *)record)->accelY > 4096.0f) {
            ((SnowboardVerticalMotion *)record)->accelY -= 4096.0f;
        } else {
            ((SnowboardVerticalMotionTail *)record)->accelY = FLOAT_4096_BITS;
        }
    } else {
        (((SnowboardVerticalMotion *)record)->counter)++;
        ((SnowboardVerticalMotionTail *)record)->accelY = FLOAT_4096_BITS;
    }
}

/*
 * Normalizes the target/current angles, selects the shorter circular delta
 * around 2pi, limits its magnitude to maxStep and returns the normalized current
 * angle plus that delta.
 */
// FUNCTION: FF7 0x0072c68a
float __cdecl Mini_SnowboardApproachAngle(float targetAngle, float currentAngle, float maxStep)
{
    float delta;
    delta = Mini_SnowboardWrapAngle2Pi(targetAngle) - Mini_SnowboardWrapAngle2Pi(currentAngle);
    if (delta < 0.0f)
        delta += 6.2831855f;
    if (delta < 3.1415927f) {
        if (delta > maxStep)
            delta = maxStep;
    } else {
        delta = -(6.2831855f - delta);
        maxStep = -maxStep;
        if (delta < maxStep)
            delta = maxStep;
    }
    return Mini_SnowboardWrapAngle2Pi(currentAngle + delta);
}

/*
 * Wraps a float by repeated addition/subtraction of 6.2831854820251465 into
 * the inclusive 0..2pi interval; an input equal to the upper endpoint is
 * retained.
 */
// FUNCTION: FF7 0x0072c731
float __cdecl Mini_SnowboardWrapAngle2Pi(float angle)
{
    while (angle > 6.2831854820251465f) {
        angle -= 6.2831854820251465f;
    }
    while (angle < 0.0f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

/*
 * Selects an action-table entry from current action, two speed thresholds and
 * two supplied magnitude thresholds. SNOWBOARD_TRANSITION_NONE does nothing;
 * SNOWBOARD_TRANSITION_DAMP plays a sound and damps horizontal velocity by
 * one-quarter.
 */
// FUNCTION: FF7 0x0072c775
void __cdecl Mini_SnowboardSelectActionFromTable(SnowboardActionState *actionState, int magnitude)
{
    int idx;
    unsigned short action;

    idx = (actionState->actionIndex & 0xFF) * 9;
    if (actionState->speed > 512) {
        idx++;
    }
    if (actionState->speed > 1280) {
        idx++;
    }
    if (magnitude > 512) {
        idx += 3;
    }
    if (magnitude > 1024) {
        idx += 3;
    }
    action = g_SnoboActionTransitions[idx];
    switch (action) {
    case SNOWBOARD_TRANSITION_NONE:
        break;
    case SNOWBOARD_TRANSITION_DAMP:
        Mini_SnowboardPlaySfxOnChannel(3, 0x135, 0);
        actionState->velocityX -= actionState->velocityX / 4.0f;
        actionState->velocityY -= actionState->velocityY / 4.0f;
        break;
    case SNOWBOARD_RIDER_ACTION_IMPACT_TURN:
        if (g_SnoboStatePtr->triangle % 12 > 6) {
            action++;
        }
    default:
        Mini_SnowboardPlaySfxOnChannel(3, 0xEF, 0);
        actionState->actionIndex = action;
    }
}

/*
 * Chooses a sound from rider action unless state exceeds eight, substituting
 * sound 0x105 for 0xED on terrain flag four. Dispatches changed sound or stop
 * state only when it differs from the remembered sound.
 */
// FUNCTION: FF7 0x0072c8a4
void __cdecl Mini_SnowboardUpdateRiderSound(SnowboardRiderSound *rider)
{
    short sfxId;
    short volume;

    if (rider->soundState > 8) {
        sfxId = 0;
    } else {
        sfxId = g_SnoboActionSfxIds[rider->soundIndex];
        if (sfxId == 0xED && (*(unsigned char *)&g_SnoboStatePtr->probeFlags & 4) != 0) {
            sfxId = 0x105;
        }
    }
    if (sfxId != g_SnoboLastSfxId) {
        g_SnoboLastSfxId = sfxId;
        /* Literal zero SFX ID guard (0 = none). */
        switch (sfxId) {
        case 0:
            g_SnoboLastSoundVolume = 0;
            g_SnoboStatePtr->soundCommand->command = SOUND_SFX_CH1_VOLUME_TRANS;
            g_SnoboStatePtr->soundCommand->volume = 1;
            g_SnoboStatePtr->soundCommand->pitch = 0;
            break;
        default:
            g_SnoboStatePtr->soundCommand->command = SOUND_SFX_PLAY_CH1;
            g_SnoboStatePtr->soundCommand->volume = 0x40;
            g_SnoboStatePtr->soundCommand->pitch = sfxId;
        }
        SoundDispatchCommand((short)g_SnoboStatePtr->soundCommand->command, g_SnoboStatePtr->soundCommand->volume, g_SnoboStatePtr->soundCommand->pitch, 0, 0, 0, 0, 0, 0);
    }
    if (sfxId != 0) {
        volume = rider->soundVolumeRaw >> 3;
        if (volume >= 128) {
            volume = 0x7F;
        }
        if (volume != g_SnoboLastSoundVolume) {
            g_SnoboStatePtr->soundCommand->command = SOUND_SFX_CH1_VOLUME;
            g_SnoboLastSoundVolume = volume;
            g_SnoboStatePtr->soundCommand->volume = g_SnoboLastSoundVolume;
            SoundDispatchCommand((short)g_SnoboStatePtr->soundCommand->command, g_SnoboStatePtr->soundCommand->volume, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}
} /* extern "C" */
