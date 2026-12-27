/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
extern "C" {
// src/ff7/snowboard/snobo_course_data2.cpp
// Data-only object: snobo_data2.obj, .data 0x0093A280..0x0094A340.
// No code; the definitions are in retail order.

// clang-format off
// GLOBAL: FF7 0x0093a280
int g_SnoboCourse2Header = 0x00300003;
// clang-format on
// Bytes no named object covers yet, kept as raw data.
// clang-format off
// GLOBAL: FF7 0x0093a288
unsigned char g_rawData_0093a288[51264] EXE_DATA;
// The head of the first course's track bytes, named by Mini_SnowboardInstallCourseDataPointers
// and by the course pointer table below.
// GLOBAL: FF7 0x00946ac8
unsigned char g_SnoboCourse2BlockIndexTable[640] EXE_DATA;
// GLOBAL: FF7 0x00946d48
char g_SnoboCourse2ActionTable[8] EXE_DATA;
// GLOBAL: FF7 0x00946d50
unsigned char g_SnoboCourse2BlockPairPool[2536] EXE_DATA;
// GLOBAL: FF7 0x00947738
unsigned char g_SnoboCourse2EffectPosTable[7632] EXE_DATA;
// GLOBAL: FF7 0x00949508
unsigned char g_SnoboCourse2AngleTable[1272] EXE_DATA;
// GLOBAL: FF7 0x00949a00
unsigned char g_SnoboCourse2ChainBitTable[640] EXE_DATA;
// GLOBAL: FF7 0x00949c80
char g_SnoboCourse2ChainIndexTable[8] EXE_DATA;
// GLOBAL: FF7 0x00949c88
unsigned char g_SnoboCourse2HeightStepPool[632] EXE_DATA;
// GLOBAL: FF7 0x00949f00
unsigned char g_SnoboCourse2SegmentTable[8] EXE_DATA;
// The course table names the six course arrays' bases as the snowboard code does
// (snobo_minigame_states_loop.cpp Mini_SnowboardInstallCourseDataPointers); four of them are one
// definition each (three begin with 8 zero bytes, the first one's base was the raw number
// g_SnoboCourse2BlockIndexTable (0x946AC8)).
// GLOBAL: FF7 0x00949f08
int g_SnoboCourse2SectionDataTail[38] EXE_DATA = {
    (int)&g_SnoboCourse2BlockIndexTable, (int)&g_SnoboCourse2ChainBitTable, (int)(g_SnoboCourse2ChainIndexTable + 0x0), (int)(g_SnoboCourse2ActionTable + 0x0), (int)&g_SnoboCourse2AngleTable, (int)&g_SnoboCourse2EffectPosTable,
    0, 0x0, (int)((char *)&g_SnoboCourse2BlockIndexTable + 0x8), (int)((char *)&g_SnoboCourse2ChainBitTable + 0x8), (int)((char *)&g_SnoboCourse2HeightStepPool + 0x0), (int)((char *)&g_SnoboCourse2BlockPairPool + 0x18),
    (int)((char *)&g_SnoboCourse2AngleTable + 0x10), (int)((char *)&g_SnoboCourse2EffectPosTable + 0x60), 0, 0, (int)((char *)&g_SnoboCourse2BlockIndexTable + 0xce), (int)((char *)&g_SnoboCourse2ChainBitTable + 0xce),
    (int)((char *)&g_SnoboCourse2HeightStepPool + 0xc6), (int)((char *)&g_SnoboCourse2BlockPairPool + 0x330), (int)((char *)&g_SnoboCourse2AngleTable + 0x19c), (int)((char *)&g_SnoboCourse2EffectPosTable + 0x9a8), 0, 0x0,
    (int)((char *)&g_SnoboCourse2BlockIndexTable + 0xd7), (int)((char *)&g_SnoboCourse2ChainBitTable + 0xd7), (int)((char *)&g_SnoboCourse2HeightStepPool + 0xcf), (int)((char *)&g_SnoboCourse2BlockPairPool + 0x354), (int)((char *)&g_SnoboCourse2AngleTable + 0x1ae), (int)((char *)&g_SnoboCourse2EffectPosTable + 0xa14),
    0, 0x0, (int)((char *)&g_SnoboCourse2BlockIndexTable + 0x1a5), (int)((char *)&g_SnoboCourse2ChainBitTable + 0x1a5), (int)((char *)&g_SnoboCourse2HeightStepPool + 0x19d), (int)((char *)&g_SnoboCourse2BlockPairPool + 0x68c),
    (int)((char *)&g_SnoboCourse2AngleTable + 0x34a), (int)((char *)&g_SnoboCourse2EffectPosTable + 0x13bc)
};
// Course section name table read by snobo_minigame_states_loop.cpp; its 58 string literals
// populate 0x0094A088..0x0094A340 in table order.
// GLOBAL: FF7 0x00949fa0
char *g_SnoboCourse2SectionNames[58] = {
    // STRING: FF7 0x0094a088
    "B150000N",
    // STRING: FF7 0x0094a094
    "J100000A",
    // STRING: FF7 0x0094a0a0
    "J300000A",
    // STRING: FF7 0x0094a0ac
    "L052509A",
    // STRING: FF7 0x0094a0b8
    "L101518A",
    // STRING: FF7 0x0094a0c4
    "L103006A",
    // STRING: FF7 0x0094a0d0
    "L103006T",
    // STRING: FF7 0x0094a0dc
    "L151518A",
    // STRING: FF7 0x0094a0e8
    "L152509A",
    // STRING: FF7 0x0094a0f4
    "L153006A",
    // STRING: FF7 0x0094a100
    "L153006D",
    // STRING: FF7 0x0094a10c
    "L153006E",
    // STRING: FF7 0x0094a118
    "L153006F",
    // STRING: FF7 0x0094a124
    "L203006A",
    // STRING: FF7 0x0094a130
    "L203006B",
    // STRING: FF7 0x0094a13c
    "L203006C",
    // STRING: FF7 0x0094a148
    "L304503A",
    // STRING: FF7 0x0094a154
    "L304503B",
    // STRING: FF7 0x0094a160
    "L304503C",
    // STRING: FF7 0x0094a16c
    "L451036A",
    // STRING: FF7 0x0094a178
    "L451036B",
    // STRING: FF7 0x0094a184
    "L451036C",
    // STRING: FF7 0x0094a190
    "R051518A",
    // STRING: FF7 0x0094a19c
    "R052509A",
    // STRING: FF7 0x0094a1a8
    "R101518A",
    // STRING: FF7 0x0094a1b4
    "R103006T",
    // STRING: FF7 0x0094a1c0
    "R151036A",
    // STRING: FF7 0x0094a1cc
    "R151036B",
    // STRING: FF7 0x0094a1d8
    "R151036C",
    // STRING: FF7 0x0094a1e4
    "R151518A",
    // STRING: FF7 0x0094a1f0
    "R152509A",
    // STRING: FF7 0x0094a1fc
    "R153006A",
    // STRING: FF7 0x0094a208
    "R153006D",
    // STRING: FF7 0x0094a214
    "R153006E",
    // STRING: FF7 0x0094a220
    "R153006F",
    // STRING: FF7 0x0094a22c
    "R301518A",
    // STRING: FF7 0x0094a238
    "R304503A",
    // STRING: FF7 0x0094a244
    "R304503B",
    // STRING: FF7 0x0094a250
    "R451036A",
    // STRING: FF7 0x0094a25c
    "R451036B",
    // STRING: FF7 0x0094a268
    "R451036C",
    // STRING: FF7 0x0094a274
    "S000000A",
    // STRING: FF7 0x0094a280
    "S050000A",
    // STRING: FF7 0x0094a28c
    "S100000A",
    // STRING: FF7 0x0094a298
    "S100000P",
    // STRING: FF7 0x0094a2a4
    "S150000A",
    // STRING: FF7 0x0094a2b0
    "S200000A",
    // STRING: FF7 0x0094a2bc
    "S250000A",
    // STRING: FF7 0x0094a2c8
    "S300000A",
    // STRING: FF7 0x0094a2d4
    "S300000H",
    // STRING: FF7 0x0094a2e0
    "S300000I",
    // STRING: FF7 0x0094a2ec
    "W050000B",
    // STRING: FF7 0x0094a2f8
    "W100000U",
    // STRING: FF7 0x0094a304
    "W100000V",
    // STRING: FF7 0x0094a310
    "W150000A",
    // STRING: FF7 0x0094a31c
    "W150000B",
    // STRING: FF7 0x0094a328
    "W150000C",
    // STRING: FF7 0x0094a334
    "W150000M",
};
// clang-format on
// End of the raw data.
} /* extern "C" */
