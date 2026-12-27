// Contents: Course animation state for the snowboard: SnowboardMatrixState loads bone matrices,
//   SnowboardCourseAssets owns the per-frame pose tables of a course and copies them, and timed blends
//   between poses use easing curves to build each bone's rotation from its angles.
#include "ff7/snobo_course.h"
#include "ff7/types/snobo.h"
#include "ff7/api/snobo.h"
#include "ff7/snobo_primitives.h"
#include <math.h>

// The bone matrices are three arrays of 20-byte records (retail stride): nine signed 16-bit elements
// read by SnowboardMatrixState::loadMatrices plus a trailing zero alignment word.

struct SnowboardBoneMatrix {
    short m[9];
    short pad;
};

struct SnowboardBoneDefinition {
    short *a, *b, *c;
    short parentA, parentB, length, flag;
};

extern "C" {

// GLOBAL: FF7 0x00956f00
SnowboardBoneMatrix g_SnoboBoneMatricesCourse0[57] EXE_DATA;

// GLOBAL: FF7 0x00957378
SnowboardBoneMatrix g_SnoboBoneMatricesCourse1[63] EXE_DATA;

// GLOBAL: FF7 0x00957868
SnowboardBoneMatrix g_SnoboBoneMatricesCourse2[57] EXE_DATA;

// GLOBAL: FF7 0x00957ce0
SnowboardBoneDefinition g_SnoboBoneDefsCourse0[19] EXE_DATA = {
    {g_SnoboBoneMatricesCourse0[0].m, g_SnoboBoneMatricesCourse0[1].m, g_SnoboBoneMatricesCourse0[2].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[3].m, g_SnoboBoneMatricesCourse0[4].m, g_SnoboBoneMatricesCourse0[5].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[6].m, g_SnoboBoneMatricesCourse0[7].m, g_SnoboBoneMatricesCourse0[8].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[9].m, g_SnoboBoneMatricesCourse0[10].m, g_SnoboBoneMatricesCourse0[11].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[12].m, g_SnoboBoneMatricesCourse0[13].m, g_SnoboBoneMatricesCourse0[14].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[15].m, g_SnoboBoneMatricesCourse0[16].m, g_SnoboBoneMatricesCourse0[17].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[18].m, g_SnoboBoneMatricesCourse0[19].m, g_SnoboBoneMatricesCourse0[20].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[21].m, g_SnoboBoneMatricesCourse0[22].m, g_SnoboBoneMatricesCourse0[23].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[24].m, g_SnoboBoneMatricesCourse0[25].m, g_SnoboBoneMatricesCourse0[26].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[27].m, g_SnoboBoneMatricesCourse0[28].m, g_SnoboBoneMatricesCourse0[29].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[30].m, g_SnoboBoneMatricesCourse0[31].m, g_SnoboBoneMatricesCourse0[32].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[33].m, g_SnoboBoneMatricesCourse0[34].m, g_SnoboBoneMatricesCourse0[35].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[36].m, g_SnoboBoneMatricesCourse0[37].m, g_SnoboBoneMatricesCourse0[38].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[39].m, g_SnoboBoneMatricesCourse0[40].m, g_SnoboBoneMatricesCourse0[41].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[42].m, g_SnoboBoneMatricesCourse0[43].m, g_SnoboBoneMatricesCourse0[44].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[45].m, g_SnoboBoneMatricesCourse0[46].m, g_SnoboBoneMatricesCourse0[47].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[48].m, g_SnoboBoneMatricesCourse0[49].m, g_SnoboBoneMatricesCourse0[50].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[51].m, g_SnoboBoneMatricesCourse0[52].m, g_SnoboBoneMatricesCourse0[53].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse0[54].m, g_SnoboBoneMatricesCourse0[55].m, g_SnoboBoneMatricesCourse0[56].m, 0, 0, 0, 0},
};

// GLOBAL: FF7 0x00957e60
SnowboardBoneDefinition g_SnoboBoneDefsCourse1[21] EXE_DATA = {
    {g_SnoboBoneMatricesCourse1[0].m, g_SnoboBoneMatricesCourse1[1].m, g_SnoboBoneMatricesCourse1[2].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[3].m, g_SnoboBoneMatricesCourse1[4].m, g_SnoboBoneMatricesCourse1[5].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[6].m, g_SnoboBoneMatricesCourse1[7].m, g_SnoboBoneMatricesCourse1[8].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[9].m, g_SnoboBoneMatricesCourse1[10].m, g_SnoboBoneMatricesCourse1[11].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[12].m, g_SnoboBoneMatricesCourse1[13].m, g_SnoboBoneMatricesCourse1[14].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[15].m, g_SnoboBoneMatricesCourse1[16].m, g_SnoboBoneMatricesCourse1[17].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[18].m, g_SnoboBoneMatricesCourse1[19].m, g_SnoboBoneMatricesCourse1[20].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[21].m, g_SnoboBoneMatricesCourse1[22].m, g_SnoboBoneMatricesCourse1[23].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[24].m, g_SnoboBoneMatricesCourse1[25].m, g_SnoboBoneMatricesCourse1[26].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[27].m, g_SnoboBoneMatricesCourse1[28].m, g_SnoboBoneMatricesCourse1[29].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[30].m, g_SnoboBoneMatricesCourse1[31].m, g_SnoboBoneMatricesCourse1[32].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[33].m, g_SnoboBoneMatricesCourse1[34].m, g_SnoboBoneMatricesCourse1[35].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[36].m, g_SnoboBoneMatricesCourse1[37].m, g_SnoboBoneMatricesCourse1[38].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[39].m, g_SnoboBoneMatricesCourse1[40].m, g_SnoboBoneMatricesCourse1[41].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[42].m, g_SnoboBoneMatricesCourse1[43].m, g_SnoboBoneMatricesCourse1[44].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[45].m, g_SnoboBoneMatricesCourse1[46].m, g_SnoboBoneMatricesCourse1[47].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[48].m, g_SnoboBoneMatricesCourse1[49].m, g_SnoboBoneMatricesCourse1[50].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[51].m, g_SnoboBoneMatricesCourse1[52].m, g_SnoboBoneMatricesCourse1[53].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[54].m, g_SnoboBoneMatricesCourse1[55].m, g_SnoboBoneMatricesCourse1[56].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[57].m, g_SnoboBoneMatricesCourse1[58].m, g_SnoboBoneMatricesCourse1[59].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse1[60].m, g_SnoboBoneMatricesCourse1[61].m, g_SnoboBoneMatricesCourse1[62].m, 0, 0, 0, 0},
};

// GLOBAL: FF7 0x00958008
SnowboardBoneDefinition g_SnoboBoneDefsCourse2[19] EXE_DATA = {
    {g_SnoboBoneMatricesCourse2[0].m, g_SnoboBoneMatricesCourse2[1].m, g_SnoboBoneMatricesCourse2[2].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[3].m, g_SnoboBoneMatricesCourse2[4].m, g_SnoboBoneMatricesCourse2[5].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[6].m, g_SnoboBoneMatricesCourse2[7].m, g_SnoboBoneMatricesCourse2[8].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[9].m, g_SnoboBoneMatricesCourse2[10].m, g_SnoboBoneMatricesCourse2[11].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[12].m, g_SnoboBoneMatricesCourse2[13].m, g_SnoboBoneMatricesCourse2[14].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[15].m, g_SnoboBoneMatricesCourse2[16].m, g_SnoboBoneMatricesCourse2[17].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[18].m, g_SnoboBoneMatricesCourse2[19].m, g_SnoboBoneMatricesCourse2[20].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[21].m, g_SnoboBoneMatricesCourse2[22].m, g_SnoboBoneMatricesCourse2[23].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[24].m, g_SnoboBoneMatricesCourse2[25].m, g_SnoboBoneMatricesCourse2[26].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[27].m, g_SnoboBoneMatricesCourse2[28].m, g_SnoboBoneMatricesCourse2[29].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[30].m, g_SnoboBoneMatricesCourse2[31].m, g_SnoboBoneMatricesCourse2[32].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[33].m, g_SnoboBoneMatricesCourse2[34].m, g_SnoboBoneMatricesCourse2[35].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[36].m, g_SnoboBoneMatricesCourse2[37].m, g_SnoboBoneMatricesCourse2[38].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[39].m, g_SnoboBoneMatricesCourse2[40].m, g_SnoboBoneMatricesCourse2[41].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[42].m, g_SnoboBoneMatricesCourse2[43].m, g_SnoboBoneMatricesCourse2[44].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[45].m, g_SnoboBoneMatricesCourse2[46].m, g_SnoboBoneMatricesCourse2[47].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[48].m, g_SnoboBoneMatricesCourse2[49].m, g_SnoboBoneMatricesCourse2[50].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[51].m, g_SnoboBoneMatricesCourse2[52].m, g_SnoboBoneMatricesCourse2[53].m, 0, 0, 0, 0},
    {g_SnoboBoneMatricesCourse2[54].m, g_SnoboBoneMatricesCourse2[55].m, g_SnoboBoneMatricesCourse2[56].m, 0, 0, 0, 0},
};

// clang-format off
extern SnowboardVec3 * g_SnoboKeyframeVecPtrs[4];
// GLOBAL: FF7 0x00958188
short g_SnoboBoneCounts[3] EXE_DATA;
// GLOBAL: FF7 0x00958190
int g_SnoboBoneDefPtrs[3] = {(int)g_SnoboBoneDefsCourse0, (int)g_SnoboBoneDefsCourse1, (int)g_SnoboBoneDefsCourse2};
// GLOBAL: FF7 0x009581a0
short g_SnoboAttachmentsCourse0[16][4] EXE_DATA;
// GLOBAL: FF7 0x00958220
short g_SnoboAttachmentsCourse1[17][4] EXE_DATA;
// GLOBAL: FF7 0x009582a8
short g_SnoboAttachmentsCourse2[16][4] EXE_DATA;
// GLOBAL: FF7 0x00958328
short g_SnoboAnimCounts[3] EXE_DATA;
// GLOBAL: FF7 0x00958330
int g_SnoboAnimDataPtrs[3] = {(int)g_SnoboAttachmentsCourse0, (int)g_SnoboAttachmentsCourse1, (int)g_SnoboAttachmentsCourse2};
// GLOBAL: FF7 0x00958340
short g_SnoboKeyframeAnglesCourse0[6788] EXE_DATA;
// GLOBAL: FF7 0x0095b848
short g_SnoboKeyframeAnglesCourse1[6208] EXE_DATA;
// GLOBAL: FF7 0x0095e8c8
short g_SnoboKeyframeAnglesCourse2[5744] EXE_DATA;
// GLOBAL: FF7 0x009615a8
float g_SnoboKeyframePositionsCourse0[352] EXE_DATA;
// GLOBAL: FF7 0x00961b28
float g_SnoboKeyframePositionsCourse1[292] EXE_DATA;
// GLOBAL: FF7 0x00961fb8
float g_SnoboKeyframePositionsCourse2[298] EXE_DATA;
// GLOBAL: FF7 0x00962460
short * g_SnoboKeyframeShortPtrs[4] = {(short *)&g_SnoboKeyframeAnglesCourse0, (short *)&g_SnoboKeyframeAnglesCourse1, (short *)&g_SnoboKeyframeAnglesCourse2, 0};
// GLOBAL: FF7 0x00962470
int g_SnoboKeyframeCounts[4] EXE_DATA;
// GLOBAL: FF7 0x00962480
SnowboardVec3 * g_SnoboKeyframeVecPtrs[4] = {(SnowboardVec3 *)&g_SnoboKeyframePositionsCourse0, (SnowboardVec3 *)&g_SnoboKeyframePositionsCourse1, (SnowboardVec3 *)&g_SnoboKeyframePositionsCourse2, 0};
typedef float (__cdecl *SnowboardEaseFn)(float);
// GLOBAL: FF7 0x00962490
SnowboardEaseFn g_SnoboEaseFunctions[4] = {(SnowboardEaseFn)&Mini_SnowboardEaseLinear, (SnowboardEaseFn)&Mini_SnowboardEaseInOutSine, (SnowboardEaseFn)&Mini_SnowboardEaseInSine, (SnowboardEaseFn)&Mini_SnowboardEaseOutSine};
// clang-format on

// GLOBAL: FF7 0x00dd86f8
SnowboardVec3 g_SnoboZeroVec3;

} // extern "C"

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

#pragma intrinsic(sin, cos)

// The single-precision pi that transform loads from memory before its sin and cos calls. An
// inline float return keeps the anonymous constant a float; a literal argument becomes a double.
inline float SnowboardPi()
{
    return 3.1415927f;
}

#pragma code_seg(".text")

/*
 * Existing 14-byte constructor, now expressed with the native member ABI.
 */
// FUNCTION: FF7 0x0072fe00
SnowboardMatrixState::SnowboardMatrixState()
{
    return;
    *(float *)this = *(float *)this * 0.00153398083f;
}

/*
 * Loads three matrices from the sourceA, sourceB and sourceC pointers of boneDefs. Converts
 * each nine signed- short coefficients to float divided by 4096, places them
 * in a 4 by 4 matrix with zero translation and homogeneous bottom-right value
 * 1, then stores the matrices in a, b and c.
 */
// FUNCTION: FF7 0x0072fe0e
void SnowboardMatrixState::loadMatrices(int boneDefs)
{
    struct {
        struct LoadMatricesSourceC *sourceC;
        SnowboardMatrix64 convertedC;
        struct LoadMatricesSourceC *sourceB;
        SnowboardMatrix64 convertedB;
        struct LoadMatricesSourceC *sourceA;
        SnowboardMatrix64 convertedA;
        SnowboardMatrix64 tempC, outC, tempB, outB, tempA, outA;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frame.sourceA = (struct LoadMatricesSourceC *)(((SnowboardBoneDef *)boneDefs)->sourceA);
    frame.convertedA.v[0] = (float)frame.sourceA->m00 / 4096.0f;
    frame.convertedA.v[1] = (float)frame.sourceA->m01 / 4096.0f;
    frame.convertedA.v[2] = (float)frame.sourceA->m02 / 4096.0f;
    frame.convertedA.v[3] = 0.0f;
    frame.convertedA.v[4] = (float)frame.sourceA->m10 / 4096.0f;
    frame.convertedA.v[5] = (float)frame.sourceA->m11 / 4096.0f;
    frame.convertedA.v[6] = (float)frame.sourceA->m12 / 4096.0f;
    frame.convertedA.v[7] = 0.0f;
    frame.convertedA.v[8] = (float)frame.sourceA->m20 / 4096.0f;
    frame.convertedA.v[9] = (float)frame.sourceA->m21 / 4096.0f;
    frame.convertedA.v[10] = (float)frame.sourceA->m22 / 4096.0f;
    frame.convertedA.v[11] = 0.0f;
    frame.convertedA.v[12] = 0.0f;
    frame.convertedA.v[13] = 0.0f;
    frame.convertedA.v[14] = 0.0f;
    frame.convertedA.v[15] = 1.0f;
    frame.tempA = frame.convertedA;
    frame.outA = frame.tempA;
    a = frame.outA;
    parentA = ((SnowboardBoneDef *)boneDefs)->parentA;
    frame.sourceB = (struct LoadMatricesSourceC *)(((SnowboardBoneDef *)boneDefs)->sourceB);
    frame.convertedB.v[0] = (float)frame.sourceB->m00 / 4096.0f;
    frame.convertedB.v[1] = (float)frame.sourceB->m01 / 4096.0f;
    frame.convertedB.v[2] = (float)frame.sourceB->m02 / 4096.0f;
    frame.convertedB.v[3] = 0.0f;
    frame.convertedB.v[4] = (float)frame.sourceB->m10 / 4096.0f;
    frame.convertedB.v[5] = (float)frame.sourceB->m11 / 4096.0f;
    frame.convertedB.v[6] = (float)frame.sourceB->m12 / 4096.0f;
    frame.convertedB.v[7] = 0.0f;
    frame.convertedB.v[8] = (float)frame.sourceB->m20 / 4096.0f;
    frame.convertedB.v[9] = (float)frame.sourceB->m21 / 4096.0f;
    frame.convertedB.v[10] = (float)frame.sourceB->m22 / 4096.0f;
    frame.convertedB.v[11] = 0.0f;
    frame.convertedB.v[12] = 0.0f;
    frame.convertedB.v[13] = 0.0f;
    frame.convertedB.v[14] = 0.0f;
    frame.convertedB.v[15] = 1.0f;
    frame.tempB = frame.convertedB;
    frame.outB = frame.tempB;
    b = frame.outB;
    parentB = ((SnowboardBoneDef *)boneDefs)->parentB;
    frame.sourceC = (struct LoadMatricesSourceC *)(((SnowboardBoneDef *)boneDefs)->sourceC);
    frame.convertedC.v[0] = (float)frame.sourceC->m00 / 4096.0f;
    frame.convertedC.v[1] = (float)frame.sourceC->m01 / 4096.0f;
    frame.convertedC.v[2] = (float)frame.sourceC->m02 / 4096.0f;
    frame.convertedC.v[3] = 0.0f;
    frame.convertedC.v[4] = (float)frame.sourceC->m10 / 4096.0f;
    frame.convertedC.v[5] = (float)frame.sourceC->m11 / 4096.0f;
    frame.convertedC.v[6] = (float)frame.sourceC->m12 / 4096.0f;
    frame.convertedC.v[7] = 0.0f;
    frame.convertedC.v[8] = (float)frame.sourceC->m20 / 4096.0f;
    frame.convertedC.v[9] = (float)frame.sourceC->m21 / 4096.0f;
    frame.convertedC.v[10] = (float)frame.sourceC->m22 / 4096.0f;
    frame.convertedC.v[11] = 0.0f;
    frame.convertedC.v[12] = 0.0f;
    frame.convertedC.v[13] = 0.0f;
    frame.convertedC.v[14] = 0.0f;
    frame.convertedC.v[15] = 1.0f;
    frame.tempC = frame.convertedC;
    frame.outC = frame.tempC;
    c = frame.outC;
    length = (float)((SnowboardBoneDef *)boneDefs)->length;
    flag = ((SnowboardBoneDef *)boneDefs)->enabled != 0;
}

/*
 * Allocates the 209-entry frame table, then for each frame allocates count*12
 * bytes and converts count signed-WORD triples from the indexed model's
 * animation data (stride g_SnoboKeyframeCounts DWORDs per frame) to
 * radians. Model 2's data holds fewer than 209 frames, so its later frames
 * read the following course tables; the original keeps that over-read.
 */
// FUNCTION: FF7 0x007303ad
void SnowboardCourseAssets::initializeFrames()
{
    struct {
        int bone;
        short *source;
        int frame;
    } f; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    frames = (SnowboardVec3 **)operator new(836);
    for (f.frame = 0; f.frame < 209; f.frame++) {
        frames[f.frame] = (SnowboardVec3 *)operator new(boneCount * 12);
        f.source = (short *)((int)g_SnoboKeyframeShortPtrs[courseIndex] + f.frame * g_SnoboKeyframeCounts[courseIndex] * 4);
        for (f.bone = 0; f.bone < boneCount; f.bone++) {
            frames[f.frame][f.bone].x = (float)f.source[0] * 0.00153398083f;
            frames[f.frame][f.bone].y = (float)f.source[1] * 0.00153398083f;
            frames[f.frame][f.bone].z = (float)f.source[2] * 0.00153398083f;
            f.source += 3;
        }
    }
}

/*
 * Stores the course index, zeroes three vector fields, and obtains the indexed
 * element count. Allocates two 64-byte-per-element blocks, four 12-byte-per-
 * element blocks and a C++ SnowboardMatrixState array.
 */
// FUNCTION: FF7 0x007304db
void SnowboardCourseAssets::initialize(int courseIndex)
{
    int boneIndex;
    this->courseIndex = courseIndex;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    positionFrom = position;
    positionTo = position;
    boneCount = g_SnoboBoneCounts[courseIndex];
    spareMatrices = (SnowboardMatrix64 *)operator new(boneCount * 64);
    worldMatrices = (SnowboardMatrix64 *)operator new(boneCount * 64);
    boneEnds = (SnowboardVec3 *)operator new(boneCount * 12);
    angles = (SnowboardVec3 *)operator new(boneCount * 12);
    anglesFrom = (SnowboardVec3 *)operator new(boneCount * 12);
    anglesTo = (SnowboardVec3 *)operator new(boneCount * 12);
    bones = new SnowboardMatrixState[boneCount];
    for (boneIndex = 0; boneIndex < boneCount; boneIndex++) {
        angles[boneIndex] = g_SnoboZeroVec3;
        anglesFrom[boneIndex] = g_SnoboZeroVec3;
        anglesTo[boneIndex] = g_SnoboZeroVec3;
        bones[boneIndex].loadMatrices(g_SnoboBoneDefPtrs[courseIndex] + boneIndex * 20);
    }
    attachmentCount = g_SnoboAnimCounts[courseIndex];
    attachmentPositions = (SnowboardVec3 *)operator new(attachmentCount * 12);
    attachments = (SnowboardAttachment *)g_SnoboAnimDataPtrs[courseIndex];
    initializeFrames();
}

/*
 * Releases all 209 heap blocks of the frames table, then
 * releases that table and eight other owned allocations in retained order.
 * Clears the nine owning pointer fields after releases.
 */
// FUNCTION: FF7 0x00730793
void SnowboardCourseAssets::clear()
{
    struct {
        int at44;
        int at40;
        int at36;
        int at32;
        int at28;
        int at24;
        int at20;
        int at16;
        int at12;
        int at8;
        int at4;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    for (frame.at4 = 0; frame.at4 < 209; frame.at4++) {
        frame.at8 = (int)frames[frame.at4];
        operator delete((void *)frame.at8);
    }
    frame.at12 = (int)frames;
    operator delete((void *)frame.at12);
    frame.at16 = (int)attachmentPositions;
    operator delete((void *)frame.at16);
    frame.at20 = (int)bones;
    operator delete((void *)frame.at20);
    frame.at24 = (int)anglesTo;
    operator delete((void *)frame.at24);
    frame.at28 = (int)anglesFrom;
    operator delete((void *)frame.at28);
    frame.at32 = (int)angles;
    operator delete((void *)frame.at32);
    frame.at36 = (int)boneEnds;
    operator delete((void *)frame.at36);
    frame.at40 = (int)worldMatrices;
    operator delete((void *)frame.at40);
    frame.at44 = (int)spareMatrices;
    operator delete((void *)frame.at44);
    frames = 0;
    attachmentPositions = 0;
    bones = 0;
    anglesTo = 0;
    anglesFrom = 0;
    angles = 0;
    boneEnds = 0;
    worldMatrices = 0;
    spareMatrices = 0;
}

/*
 * The course assets' destructor: clears them (clear).
 */
// FUNCTION: FF7 0x007308ef
SnowboardCourseAssets::~SnowboardCourseAssets()
{
    this->clear();
}

extern "C" {

/*
 * Copies boneCount twelve-byte vectors from arg1 to arg2 in increasing order. A
 * nonpositive signed count copies nothing; no memmove overlap handling.
 */
// FUNCTION: FF7 0x00730902
void SnowboardCourseAssets::copyVectors(int src, int dst)
{
    int i;

    for (i = 0; i < boneCount; i++) {
        ((SnowboardVec3 *)dst)[i].x = ((SnowboardVec3 *)src)[i].x;
        ((SnowboardVec3 *)dst)[i].y = ((SnowboardVec3 *)src)[i].y;
        ((SnowboardVec3 *)dst)[i].z = ((SnowboardVec3 *)src)[i].z;
    }
}

// Resets the course-asset vectors for frame. It passes the frames entry for frame and
// anglesFrom to copyVectors, then copies position into positionFrom.
// FUNCTION: FF7 0x0073097e
void SnowboardCourseAssets::reset(int frame)
{
    copyVectors((int)frames[frame], (int)anglesFrom);
    positionFrom = position;
}

/*
 * Returns its float argument unchanged.
 */
// FUNCTION: FF7 0x007309c3
float __cdecl Mini_SnowboardEaseLinear(float t)
{
    return t;
}

/*
 * Returns (sin((t-0.5)*pi)+1)/2 with the intermediate converted to float.
 */
// FUNCTION: FF7 0x007309cb
float __cdecl Mini_SnowboardEaseInOutSine(float t)
{
    float sine;

    return ((sine = (float)sin((t - 0.5f) * 3.1415927f)) + 1.0f) * 0.5f;
}

/*
 * Returns 1-sin((t+1)*pi/2), retaining the intermediate float conversion.
 */
// FUNCTION: FF7 0x007309f6
float __cdecl Mini_SnowboardEaseInSine(float t)
{
    float sine;

    return 1.0f - (sine = (float)sin((t + 1.0f) * 0.5f * 3.1415927f));
}

/*
 * Returns the negated float sine of (t+2) times the double literal
 * 1.570796326795, retaining the intermediate float conversion.
 */
// FUNCTION: FF7 0x00730a21
float __cdecl Mini_SnowboardEaseOutSine(float t)
{
    float angle;
    float sinValue;

    angle = (t + 2.0f) * 1.570796326795;
    sinValue = (float)sin(angle);
    return -sinValue;
}

} // extern "C"

/*
 * Starts a timed blend: the current pose becomes the start, frame frameIndex the
 * end, the position moves from its current value to the indexed frame position,
 * the duration is duration and the easing callback is
 * g_SnoboEaseFunctions[easing].
 */
// FUNCTION: FF7 0x00730a47
void SnowboardCourseAssets::selectFrame(int frameIndex, int duration, int easing)
{
    copyVectors((int)angles, (int)anglesFrom);
    copyVectors((int)frames[frameIndex], (int)anglesTo);
    positionFrom = position;
    positionTo = g_SnoboKeyframeVecPtrs[courseIndex][frameIndex];
    this->duration = (float)duration;
    timeLeft = (float)duration;
    ease = g_SnoboEaseFunctions[easing];
}

/*
 * Returns when animation remaining time is zero. Replaces steps above eight or
 * not positive with two, reduces remaining time with a zero floor and
 * evaluates the easing callback on elapsed fraction, clamping its result to
 * zero through one.
 */
// FUNCTION: FF7 0x00730aef
void SnowboardCourseAssets::step(float delta)
{
    struct {
        int index;
        float factor;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    if (timeLeft == 0.0f)
        return;
    if (delta > 8.0f || !(delta > 0.0f))
        delta = 2.0f;
    timeLeft -= delta;
    if (timeLeft < 0.0f)
        timeLeft = 0.0f;
    frame.factor = ease((duration - timeLeft) / duration);
    if (frame.factor < 0.0f)
        frame.factor = 0.0f;
    if (frame.factor > 1.0f)
        frame.factor = 1.0f;
    for (frame.index = 0; frame.index < boneCount; frame.index++) {
        angles[frame.index].x = anglesFrom[frame.index].x + (anglesTo[frame.index].x - anglesFrom[frame.index].x) * frame.factor;
        angles[frame.index].y = anglesFrom[frame.index].y + (anglesTo[frame.index].y - anglesFrom[frame.index].y) * frame.factor;
        angles[frame.index].z = anglesFrom[frame.index].z + (anglesTo[frame.index].z - anglesFrom[frame.index].z) * frame.factor;
    }
    position.x = (positionTo.x - positionFrom.x) * frame.factor + positionFrom.x;
    position.y = (positionTo.y - positionFrom.y) * frame.factor + positionFrom.y;
    position.z = (positionTo.z - positionFrom.z) * frame.factor + positionFrom.z;
}

/*
 * Interpolates the pose between frame fromFrame (or the start pose when fromFrame is
 * negative) and frame toFrame by t, and the position between the matching frame
 * positions.
 */
// FUNCTION: FF7 0x00730cfb
void SnowboardCourseAssets::blendFrames(int fromFrame, int toFrame, float t)
{
    struct {
        SnowboardVec3 *positionB;
        SnowboardVec3 *b;
        int i;
        SnowboardVec3 *positionA;
        float factor;
        SnowboardVec3 *a;
    } work;
    work.a = fromFrame < 0 ? anglesFrom : frames[fromFrame];
    work.b = frames[toFrame];
    work.factor = t;
    for (work.i = 0; work.i < boneCount; work.i++) {
        angles[work.i].x = work.a[work.i].x + (work.b[work.i].x - work.a[work.i].x) * work.factor;
        angles[work.i].y = work.a[work.i].y + (work.b[work.i].y - work.a[work.i].y) * work.factor;
        angles[work.i].z = work.a[work.i].z + (work.b[work.i].z - work.a[work.i].z) * work.factor;
    }
    work.positionA = fromFrame < 0 ? &positionFrom : &g_SnoboKeyframeVecPtrs[courseIndex][fromFrame];
    work.positionB = &g_SnoboKeyframeVecPtrs[courseIndex][toFrame];
    position.x = (work.positionB->x - work.positionA->x) * work.factor + work.positionA->x;
    position.y = (work.positionB->y - work.positionA->y) * work.factor + work.positionA->y;
    position.z = (work.positionB->z - work.positionA->z) * work.factor + work.positionA->z;
}

/*
 * Builds each bone's rotation from its Z, X and Y angles and places it between
 * the bone's two rest matrices; chains bones to an earlier parent, derives
 * bone end points from the bone length, and accumulates positions along the
 * second parent link. Then places the attachments relative to the input matrix
 * (scale 1,-1,-1, raised by 1031/16) and submits each attachment model rotated
 * by pi about X, finishing with one emit.
 */
// FUNCTION: FF7 0x00730eae
void SnowboardCourseAssets::transform(SnowboardMatrix64 *input)
{
    struct {
        float *ptrPI;
        float sinPI, cosPI;
        float angleY;
        float *ptrY;
        float sinY, cosY;
        float angleX;
        float *ptrX;
        float sinX, cosX;
        float angleZ;
        float *ptrZ;
        float sinZ, cosZ;
        int modelIndex, attachmentBone, attachmentIndex;
        SnowboardVec3 scale;
        int parentA, endIdx, parentB, passIdx, boneIdx;
        SnowboardMatrix64 tempC;
        SnowboardVec3 position;
        SnowboardMatrix64 tempB;
        SnowboardVec3 offset;
        SnowboardMatrix64 tempA, input;
    } frame; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    for (frame.boneIdx = 0; frame.boneIdx < boneCount; frame.boneIdx++) {
        frame.angleZ = angles[frame.boneIdx].z;
        frame.ptrZ = frame.tempA.v;
        frame.sinZ = (double)(float)sin(frame.angleZ);
        frame.cosZ = (double)(float)cos(frame.angleZ);
        frame.ptrZ[0] = frame.cosZ;
        frame.ptrZ[1] = -frame.sinZ;
        frame.ptrZ[2] = 0.0f;
        frame.ptrZ[3] = 0.0f;
        frame.ptrZ[4] = frame.sinZ;
        frame.ptrZ[5] = frame.cosZ;
        frame.ptrZ[6] = 0.0f;
        frame.ptrZ[7] = 0.0f;
        frame.ptrZ[8] = 0.0f;
        frame.ptrZ[9] = 0.0f;
        frame.ptrZ[10] = 1.0f;
        frame.ptrZ[11] = 0.0f;
        frame.ptrZ[12] = 0.0f;
        frame.ptrZ[13] = 0.0f;
        frame.ptrZ[14] = 0.0f;
        frame.ptrZ[15] = 1.0f;
        frame.angleX = angles[frame.boneIdx].x;
        frame.ptrX = frame.tempB.v;
        frame.sinX = (double)(float)sin(frame.angleX);
        frame.cosX = (double)(float)cos(frame.angleX);
        frame.ptrX[0] = 1.0f;
        frame.ptrX[1] = 0.0f;
        frame.ptrX[2] = 0.0f;
        frame.ptrX[3] = 0.0f;
        frame.ptrX[4] = 0.0f;
        frame.ptrX[5] = frame.cosX;
        frame.ptrX[6] = -frame.sinX;
        frame.ptrX[7] = 0.0f;
        frame.ptrX[8] = 0.0f;
        frame.ptrX[9] = frame.sinX;
        frame.ptrX[10] = frame.cosX;
        frame.ptrX[11] = 0.0f;
        frame.ptrX[12] = 0.0f;
        frame.ptrX[13] = 0.0f;
        frame.ptrX[14] = 0.0f;
        frame.ptrX[15] = 1.0f;
        MultiplyMatrix4x4Core(&frame.tempA, &frame.tempB, &frame.tempC);
        frame.angleY = angles[frame.boneIdx].y;
        frame.ptrY = frame.tempB.v;
        frame.sinY = (double)(float)sin(frame.angleY);
        frame.cosY = (double)(float)cos(frame.angleY);
        frame.ptrY[0] = frame.cosY;
        frame.ptrY[1] = 0.0f;
        frame.ptrY[2] = frame.sinY;
        frame.ptrY[3] = 0.0f;
        frame.ptrY[4] = 0.0f;
        frame.ptrY[5] = 1.0f;
        frame.ptrY[6] = 0.0f;
        frame.ptrY[7] = 0.0f;
        frame.ptrY[8] = -frame.sinY;
        frame.ptrY[9] = 0.0f;
        frame.ptrY[10] = frame.cosY;
        frame.ptrY[11] = 0.0f;
        frame.ptrY[12] = 0.0f;
        frame.ptrY[13] = 0.0f;
        frame.ptrY[14] = 0.0f;
        frame.ptrY[15] = 1.0f;
        MultiplyMatrix4x4Core(&frame.tempC, &frame.tempB, &frame.tempA);
        MultiplyMatrix4x4Core(&bones[frame.boneIdx].b, &frame.tempA, &frame.tempB);
        MultiplyMatrix4x4Core(&frame.tempB, &bones[frame.boneIdx].c, &worldMatrices[frame.boneIdx]);
    }
    frame.offset.x = 0.0f;
    frame.offset.y = 0.0f;
    for (frame.passIdx = 0; frame.passIdx < boneCount; frame.passIdx++) {
        frame.parentB = bones[frame.passIdx].parentB;
        if (frame.parentB >= 0 && frame.parentB < frame.passIdx) {
            MultiplyMatrix4x4Core(&worldMatrices[frame.parentB], &worldMatrices[frame.passIdx], &frame.tempA);
            worldMatrices[frame.passIdx] = frame.tempA;
        }
        if (!bones[frame.passIdx].flag) {
            MultiplyMatrix4x4Core(&worldMatrices[frame.passIdx], &bones[frame.passIdx].a, &frame.tempA);
            frame.offset.z = bones[frame.passIdx].length * 0.125f;
            RotateVector3ColVec(&frame.tempA, &frame.offset, &boneEnds[frame.passIdx]);
        }
    }
    for (frame.endIdx = 0; frame.endIdx < boneCount; frame.endIdx++) {
        frame.parentA = bones[frame.endIdx].parentA;
        if (frame.parentA >= 0 && frame.parentA < frame.endIdx) {
            boneEnds[frame.endIdx].x = boneEnds[frame.endIdx].x + boneEnds[frame.parentA].x;
            boneEnds[frame.endIdx].y = boneEnds[frame.endIdx].y + boneEnds[frame.parentA].y;
            boneEnds[frame.endIdx].z = boneEnds[frame.endIdx].z + boneEnds[frame.parentA].z;
        }
    }
    frame.scale.x = 1.0f;
    frame.scale.y = -1.0f;
    frame.scale.z = -1.0f;
    frame.input = *input;
    RotateVector3ColVec(&frame.input, &position, &frame.offset);
    frame.offset.y -= 1031.0f;
    BuildScaleMatrixXYZ((GfxExecPosition *)&frame.scale, (GfxScaleMatrix *)&frame.tempB);
    MultiplyMatrix4x4Core(&frame.input, &frame.tempB, &frame.tempA);
    frame.position.x = frame.offset.x * 0.0625f + frame.input.v[12];
    frame.position.y = frame.offset.y * 0.0625f + frame.input.v[13];
    frame.position.z = frame.offset.z * 0.0625f + frame.input.v[14];
    for (frame.attachmentIndex = 0; frame.attachmentIndex < attachmentCount; frame.attachmentIndex++) {
        frame.attachmentBone = attachments[frame.attachmentIndex].parent;
        if (attachments[frame.attachmentIndex].parent >= 0) {
            RotateVector3ColVec(&frame.tempA, &boneEnds[frame.attachmentBone], &attachmentPositions[frame.attachmentIndex]);
            attachmentPositions[frame.attachmentIndex].x = attachmentPositions[frame.attachmentIndex].x + frame.position.x;
            attachmentPositions[frame.attachmentIndex].y = attachmentPositions[frame.attachmentIndex].y + frame.position.y;
            attachmentPositions[frame.attachmentIndex].z = attachmentPositions[frame.attachmentIndex].z + frame.position.z;
        } else {
            attachmentPositions[frame.attachmentIndex].x = frame.position.x;
            attachmentPositions[frame.attachmentIndex].y = frame.position.y;
            attachmentPositions[frame.attachmentIndex].z = frame.position.z;
        }
    }
    for (frame.modelIndex = 0; frame.modelIndex < attachmentCount; frame.modelIndex++) {
        frame.ptrPI = frame.tempC.v;
        frame.sinPI = (double)(float)sin(SnowboardPi());
        frame.cosPI = (double)(float)cos(SnowboardPi());
        frame.ptrPI[0] = 1.0f;
        frame.ptrPI[1] = 0.0f;
        frame.ptrPI[2] = 0.0f;
        frame.ptrPI[3] = 0.0f;
        frame.ptrPI[4] = 0.0f;
        frame.ptrPI[5] = frame.cosPI;
        frame.ptrPI[6] = -frame.sinPI;
        frame.ptrPI[7] = 0.0f;
        frame.ptrPI[8] = 0.0f;
        frame.ptrPI[9] = frame.sinPI;
        frame.ptrPI[10] = frame.cosPI;
        frame.ptrPI[11] = 0.0f;
        frame.ptrPI[12] = 0.0f;
        frame.ptrPI[13] = 0.0f;
        frame.ptrPI[14] = 0.0f;
        frame.ptrPI[15] = 1.0f;
        MultiplyMatrix4x4Core(&worldMatrices[attachments[frame.modelIndex].bone], &frame.tempC, &frame.tempB);
        MultiplyMatrix4x4Core(&frame.tempC, &frame.tempB, &frame.tempA);
        MultiplyMatrix4x4Core(&frame.input, &frame.tempA, &frame.tempB);
        TransposeMatrix3x3(&frame.tempB, &frame.tempA);
        frame.position = attachmentPositions[frame.modelIndex];
        ClearMatrixTranslationAndW(&frame.tempB);
        frame.tempA.v[12] = frame.position.x;
        frame.tempA.v[13] = frame.position.y;
        frame.tempA.v[14] = frame.position.z;
        tmdRenderer->model((int)&frame.tempA, attachments[frame.modelIndex].a, attachments[frame.modelIndex].b, 0);
    }
    tmdRenderer->emit();
}

#pragma code_seg()
