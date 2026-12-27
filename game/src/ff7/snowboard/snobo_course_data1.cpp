/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
extern "C" {
// src/ff7/snowboard/snobo_course_data1.cpp
// Data-only object: snobo_data.obj, .data 0x00926500..0x0093A280.
// No code. Holds the snowboard course tables, the course table and the section-name pointer table.

// The 72-byte course header that snobo_minigame_states_loop.cpp reads.
// clang-format off
// GLOBAL: FF7 0x00926500
unsigned char g_SnoboCourse1Header[72] EXE_DATA;
// clang-format on
// Bytes no named object covers yet, kept as raw data.
// clang-format off
// GLOBAL: FF7 0x00926548
unsigned char g_rawData_00926548[67112] EXE_DATA;
// GLOBAL: FF7 0x00936b70
unsigned char g_SnoboCourse1BlockIndexTable[8] EXE_DATA;
// GLOBAL: FF7 0x00936b78
unsigned char g_SnoboCourse1TileTypePool[600] EXE_DATA;
// GLOBAL: FF7 0x00936dd0
char g_SnoboCourse1ActionTable[8] EXE_DATA;
// GLOBAL: FF7 0x00936dd8
unsigned char g_SnoboCourse1BlockPairPool[2400] EXE_DATA;
// GLOBAL: FF7 0x00937738
unsigned char g_SnoboCourse1EffectPosTable[7216] EXE_DATA;
// GLOBAL: FF7 0x00939368
unsigned char g_SnoboCourse1AngleTable[1208] EXE_DATA;
// GLOBAL: FF7 0x00939820
unsigned char g_SnoboCourse1ChainBitTable[608] EXE_DATA;
// GLOBAL: FF7 0x00939a80
char g_SnoboCourse1ChainIndexTable[8] EXE_DATA;
// GLOBAL: FF7 0x00939a88
unsigned char g_SnoboCourse1HeightStepPool[600] EXE_DATA;
// GLOBAL: FF7 0x00939ce0
unsigned char g_SnoboCourse1SegmentTable[8] EXE_DATA;
// The course table names the six course arrays' bases as the snowboard code does (snobo_minigame_states_loop.cpp
// Mini_SnowboardInstallCourseDataPointers); three of them begin with 8 zero bytes and are one definition each.
// GLOBAL: FF7 0x00939ce8
int g_SnoboCourse1SectionDataTail[54] EXE_DATA = {
    (int)((char *)&g_SnoboCourse1BlockIndexTable + 0x0), (int)&g_SnoboCourse1ChainBitTable, (int)(g_SnoboCourse1ChainIndexTable + 0x0), (int)(g_SnoboCourse1ActionTable + 0x0), (int)&g_SnoboCourse1AngleTable, (int)&g_SnoboCourse1EffectPosTable,
    0, 0, (int)((char *)&g_SnoboCourse1TileTypePool + 0x125), (int)((char *)&g_SnoboCourse1ChainBitTable + 0x12d), (int)((char *)&g_SnoboCourse1HeightStepPool + 0x125), (int)((char *)&g_SnoboCourse1BlockPairPool + 0x4ac),
    (int)((char *)&g_SnoboCourse1AngleTable + 0x25a), (int)((char *)&g_SnoboCourse1EffectPosTable + 0xe1c), 0, 0, (int)((char *)&g_SnoboCourse1TileTypePool + 0x1bb), (int)((char *)&g_SnoboCourse1ChainBitTable + 0x1c3),
    (int)((char *)&g_SnoboCourse1HeightStepPool + 0x1bb), (int)((char *)&g_SnoboCourse1BlockPairPool + 0x704), (int)((char *)&g_SnoboCourse1AngleTable + 0x386), (int)((char *)&g_SnoboCourse1EffectPosTable + 0x1524), 0, 0x0,
    (int)((char *)&g_SnoboCourse1TileTypePool + 0x157), (int)((char *)&g_SnoboCourse1ChainBitTable + 0x15f), (int)((char *)&g_SnoboCourse1HeightStepPool + 0x157), (int)((char *)&g_SnoboCourse1BlockPairPool + 0x574), (int)((char *)&g_SnoboCourse1AngleTable + 0x2be), (int)((char *)&g_SnoboCourse1EffectPosTable + 0x1074),
    0, 0x0, (int)((char *)&g_SnoboCourse1TileTypePool + 0x189), (int)((char *)&g_SnoboCourse1ChainBitTable + 0x191), (int)((char *)&g_SnoboCourse1HeightStepPool + 0x189), (int)((char *)&g_SnoboCourse1BlockPairPool + 0x63c),
    (int)((char *)&g_SnoboCourse1AngleTable + 0x322), (int)((char *)&g_SnoboCourse1EffectPosTable + 0x12cc), 0, 0x0, (int)((char *)&g_SnoboCourse1TileTypePool + 0x1ed), (int)((char *)&g_SnoboCourse1ChainBitTable + 0x1f5),
    (int)((char *)&g_SnoboCourse1HeightStepPool + 0x1ed), (int)((char *)&g_SnoboCourse1BlockPairPool + 0x7cc), (int)((char *)&g_SnoboCourse1AngleTable + 0x3ea), (int)((char *)&g_SnoboCourse1EffectPosTable + 0x177c), 0, 0x0,
    (int)((char *)&g_SnoboCourse1TileTypePool + 0x21f), (int)((char *)&g_SnoboCourse1ChainBitTable + 0x227), (int)((char *)&g_SnoboCourse1HeightStepPool + 0x21f), (int)((char *)&g_SnoboCourse1BlockPairPool + 0x894), (int)((char *)&g_SnoboCourse1AngleTable + 0x44e), (int)((char *)&g_SnoboCourse1EffectPosTable + 0x19d4)
};
// Pointer table read by snobo_minigame_states_loop.cpp (census: 0x939DC0); its 76 names are this TU's literal pool
// 0x939EF0..0x93A280 in table order.
// GLOBAL: FF7 0x00939dc0
char *g_SnoboCourse1SectionNames[76] = {
    // STRING: FF7 0x00939ef0
    "B150000N",
    // STRING: FF7 0x00939efc
    "J300000A",
    // STRING: FF7 0x00939f08
    "L051518A",
    // STRING: FF7 0x00939f14
    "L052509A",
    // STRING: FF7 0x00939f20
    "L053006A",
    // STRING: FF7 0x00939f2c
    "L102509A",
    // STRING: FF7 0x00939f38
    "L103006A",
    // STRING: FF7 0x00939f44
    "L103006T",
    // STRING: FF7 0x00939f50
    "L151518A",
    // STRING: FF7 0x00939f5c
    "L152509A",
    // STRING: FF7 0x00939f68
    "L153006A",
    // STRING: FF7 0x00939f74
    "L153006D",
    // STRING: FF7 0x00939f80
    "L153006E",
    // STRING: FF7 0x00939f8c
    "L153006F",
    // STRING: FF7 0x00939f98
    "L203006A",
    // STRING: FF7 0x00939fa4
    "L203006B",
    // STRING: FF7 0x00939fb0
    "L203006C",
    // STRING: FF7 0x00939fbc
    "L304503A",
    // STRING: FF7 0x00939fc8
    "L304503B",
    // STRING: FF7 0x00939fd4
    "L304503C",
    // STRING: FF7 0x00939fe0
    "L451036A",
    // STRING: FF7 0x00939fec
    "L451036B",
    // STRING: FF7 0x00939ff8
    "L451036C",
    // STRING: FF7 0x0093a004
    "R051518A",
    // STRING: FF7 0x0093a010
    "R052509A",
    // STRING: FF7 0x0093a01c
    "R053006A",
    // STRING: FF7 0x0093a028
    "R102509A",
    // STRING: FF7 0x0093a034
    "R103006T",
    // STRING: FF7 0x0093a040
    "R151036A",
    // STRING: FF7 0x0093a04c
    "R151036B",
    // STRING: FF7 0x0093a058
    "R151036C",
    // STRING: FF7 0x0093a064
    "R151518A",
    // STRING: FF7 0x0093a070
    "R152509A",
    // STRING: FF7 0x0093a07c
    "R153006A",
    // STRING: FF7 0x0093a088
    "R153006D",
    // STRING: FF7 0x0093a094
    "R153006E",
    // STRING: FF7 0x0093a0a0
    "R153006F",
    // STRING: FF7 0x0093a0ac
    "R201518A",
    // STRING: FF7 0x0093a0b8
    "R203006A",
    // STRING: FF7 0x0093a0c4
    "R203006B",
    // STRING: FF7 0x0093a0d0
    "R203006C",
    // STRING: FF7 0x0093a0dc
    "R301518A",
    // STRING: FF7 0x0093a0e8
    "R304503A",
    // STRING: FF7 0x0093a0f4
    "R304503B",
    // STRING: FF7 0x0093a100
    "R304503C",
    // STRING: FF7 0x0093a10c
    "S000000A",
    // STRING: FF7 0x0093a118
    "S050000A",
    // STRING: FF7 0x0093a124
    "S100000A",
    // STRING: FF7 0x0093a130
    "S100000B",
    // STRING: FF7 0x0093a13c
    "S100000P",
    // STRING: FF7 0x0093a148
    "S100000S",
    // STRING: FF7 0x0093a154
    "S100000T",
    // STRING: FF7 0x0093a160
    "S100000Z",
    // STRING: FF7 0x0093a16c
    "S150000A",
    // STRING: FF7 0x0093a178
    "S200000A",
    // STRING: FF7 0x0093a184
    "S200000K",
    // STRING: FF7 0x0093a190
    "S200000Q",
    // STRING: FF7 0x0093a19c
    "S250000A",
    // STRING: FF7 0x0093a1a8
    "S300000A",
    // STRING: FF7 0x0093a1b4
    "S300000H",
    // STRING: FF7 0x0093a1c0
    "S300000I",
    // STRING: FF7 0x0093a1cc
    "W050000B",
    // STRING: FF7 0x0093a1d8
    "W100000U",
    // STRING: FF7 0x0093a1e4
    "W100000V",
    // STRING: FF7 0x0093a1f0
    "W100000X",
    // STRING: FF7 0x0093a1fc
    "W100000Y",
    // STRING: FF7 0x0093a208
    "W100000Z",
    // STRING: FF7 0x0093a214
    "W150000A",
    // STRING: FF7 0x0093a220
    "W150000B",
    // STRING: FF7 0x0093a22c
    "W150000C",
    // STRING: FF7 0x0093a238
    "W150000I",
    // STRING: FF7 0x0093a244
    "W150000J",
    // STRING: FF7 0x0093a250
    "W150000K",
    // STRING: FF7 0x0093a25c
    "W150000L",
    // STRING: FF7 0x0093a268
    "W150000M",
    // STRING: FF7 0x0093a274
    "W150000T",
};
// clang-format on
// End of the raw data.
} /* extern "C" */
