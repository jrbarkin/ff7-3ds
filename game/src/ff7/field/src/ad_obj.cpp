// src/ff7/field/src/ad_obj.cpp
// Original: C:\FF7\field\src\ad_obj.cpp
// Contents: Field model definitions: allocation of model records, the model list parser and
//   rename-script writer, the model stream readers, model path resolution, and model instantiation.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "field_support.h"
#include "ff7/api/field.h"
#include "ff7/types/field.h"
#include "lib/types/polygon.h"
#include "lib/api/graphics.h"
#include "lib/api/polygon.h"
#include <string.h>
#include <stdlib.h>
#include "lib/pfile.h"
#include "lib/api/mem.h"
#include "lib/crt.h"
extern "C" {

struct PolygonAnimation;

#pragma intrinsic(strcpy)

// A typed 0x94-byte element preserves the nested model/name evaluation order;
// flattening both indices into a byte sum changes VC5 register allocation.
typedef struct FieldAnimName {
    unsigned char name[0x94];
} FieldAnimName;
/* One field model definition (0x288C bytes; Field_AllocModelDefs allocates g_FieldModelsData as
 * an array of them, Field_LoadModelDefs* fill them from the map's model list): the model's name,
 * its skeleton (.hrc) path and scale, three directional lights and an ambient colour, and its
 * animations. */
typedef struct FieldModelDef {
    char name[0x100]; /* +0x000 */
    char clearedBuf[0x100]; /* +0x100: cleared, not read here */
    char hrcPath[0x100]; /* +0x200 */
    char scaleText[0x21]; /* +0x300: four bytes read, then atoi */
    unsigned char clearedBytesA[3];
    unsigned char clearedBytesB[3];
    unsigned char ambient[3]; /* +0x327: r, g, b */
    unsigned char lightColor[3][3]; /* +0x32A: r, g, b of lights 0..2 */
    unsigned char pad_333;
    short lightDir[3][3]; /* +0x334: x, y, z of lights 0..2, 4096 = 1.0 */
    short attribute; /* +0x346 */
    short clearedWord;
    short animCount; // +0x34A
    FieldAnimName anims[64]; // +0x34C
    /* +0x284C: one per animation; the loaders read a u16 at each byte offset, so each read's high
     * byte is overwritten by the next one's low byte */
    unsigned char animAttribute[0x40];
} FieldModelDef;

// clang-format off
// The head of ad_obj's .data: Field_InstantiateModels reads (short[2]) pairs of it
// indexed by the model number (g_FieldCurrentMapId); the bytes up to g_pFieldModelDefaultCharDir
// (0x9078B4) stay one object.
// GLOBAL: FF7 0x00906c68
unsigned char g_FieldMapModelConfigTable[3148] EXE_DATA;
// GLOBAL: FF7 0x009078b4
char *g_pFieldModelDefaultCharDir = "\\field\\char";
// The nine model-eye records {1, 0, name, 0, name} (the eighth with its first name 0) and the zero record
// that ends them; the 16 names are the initializer's literals, after g_pFieldModelDefaultCharDir's.
// GLOBAL: FF7 0x009078b8
unsigned int g_FieldEyeTextureList[45] EXE_DATA = {0, 0x00000000, (unsigned int)"c_eye2.tim", 0x00000000, (unsigned int)"c_eye2r.tim", 0, 0x00000000, (unsigned int)"t_eye2.tim", 0x00000000, (unsigned int)"t_eye2r.tim", 0, 0x00000000, (unsigned int)"ea_eye2.tim", 0x00000000, (unsigned int)"ea_eye2r.tim", 0, 0x00000000, (unsigned int)"b_eye2.tim", 0x00000000, (unsigned int)"b_eye2r.tim", 0, 0x00000000, 0x00000000, (unsigned int)"chi_red2.tim", (unsigned int)"chi_red5.tim", 0, 0x00000000, (unsigned int)"ci_eye2.tim", 0x00000000, (unsigned int)"ci_eye2r.tim", 0, 0x00000000, (unsigned int)"v_eye2.tim", 0x00000000, (unsigned int)"v_eye2r.tim", 0, 0x00000000, (unsigned int)"y_eye2.tim", 0x00000000, (unsigned int)"y_eye2r.tim", 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
// GLOBAL: FF7 0x00cffb90
GfxLightOwner *g_FieldModelLightData[20] = {0}; // PORT(bounds): 20 light owners, not 14
#define g_FieldModelLightConfig (g_FieldModelLightData[14])
// GLOBAL: FF7 0x00cffbe0
char g_FieldModelDataDir[0x80] = {0};
// GLOBAL: FF7 0x00cffc60
FieldModelDef *g_FieldModelsData = 0;
// GLOBAL: FF7 0x00cffc64
unsigned short g_FieldModelListCount = 0;
// GLOBAL: FF7 0x00cffc68
unsigned short g_FieldModelExtraCount = 0;
// GLOBAL: FF7 0x00cffc6c
unsigned char *g_pFieldModelCursor = 0;
// clang-format on

// 0x0063D96F is an inlined `rep` string move.
#pragma intrinsic(memcpy)

#pragma intrinsic(strlen, strcat)

// ad_obj's literal stream in retail order (0x90796C..0x907C1A): g_pFieldModelDefaultCharDir's and the records' initializer
// literals, then the code literals of the functions up to Field_FreeModels and the 20 HRC names of
// Field_GetPartyIdFromHrcName, then Field_InstantiateModels' four. Field_InstantiateModels precedes
// Field_GetPartyIdFromHrcName in .text, so the literals ahead of its own are parse-time units: each is
// returned by a static __inline function defined here, and under /Ob1 the call expands to the plain
// operand.
static __inline char *AdObjCpp_FileLine358(void)
{
    // STRING: FF7 0x00907a48
    return "C:\\FF7\\field\\src\\ad_obj.cpp";
}
static __inline char *AdObjCpp_FileLine35C(void)
{
    // STRING: FF7 0x00907a64
    return "C:\\FF7\\field\\src\\ad_obj.cpp";
}
static __inline char *AdObjCpp_FileLine37D(void)
{
    // STRING: FF7 0x00907a80
    return "C:\\FF7\\field\\src\\ad_obj.cpp";
}
static __inline char *AdObj_ShortTxtMode(void)
{
    // STRING: FF7 0x00907a9c
    return "r";
}
static __inline char *AdObj_ShortTxtName(void)
{
    // STRING: FF7 0x00907aa0
    return "short.txt";
}
static __inline char *AdObj_LongTxtMode(void)
{
    // STRING: FF7 0x00907aac
    return "r";
}
static __inline char *AdObj_LongTxtName(void)
{
    // STRING: FF7 0x00907ab0
    return "long.txt";
}
static __inline char *AdObj_RenameTxtMode(void)
{
    // STRING: FF7 0x00907abc
    return "w";
}
static __inline char *AdObj_RenameTxtName(void)
{
    // STRING: FF7 0x00907ac0
    return "rename.txt";
}
static __inline char *AdObj_RenCommand(void)
{
    // STRING: FF7 0x00907acc
    return "ren ";
}
static __inline char *AdObj_RenSeparator(void)
{
    // STRING: FF7 0x00907ad4
    return " ";
}
static __inline char *AdObj_RenNewline(void)
{
    // STRING: FF7 0x00907ad8
    return "\n";
}
static __inline char *AdObj_ModelListMode(void)
{
    // STRING: FF7 0x00907adc
    return "rb";
}
static __inline char *AdObjCpp_FileLine545(void)
{
    // STRING: FF7 0x00907ae0
    return "C:\\FF7\\field\\src\\ad_obj.cpp";
}
static __inline char *AdObjCpp_FileLine553(void)
{
    // STRING: FF7 0x00907afc
    return "C:\\FF7\\field\\src\\ad_obj.cpp";
}
static __inline char *AdObjCpp_FileLine55A(void)
{
    // STRING: FF7 0x00907b18
    return "C:\\FF7\\field\\src\\ad_obj.cpp";
}
static __inline char *AdObj_Hrc_AAAA(void)
{
    // STRING: FF7 0x00907b34
    return "AAAA";
}
static __inline char *AdObj_Hrc_ACGD(void)
{
    // STRING: FF7 0x00907b3c
    return "ACGD";
}
static __inline char *AdObj_Hrc_AAGB(void)
{
    // STRING: FF7 0x00907b44
    return "AAGB";
}
static __inline char *AdObj_Hrc_ADDA(void)
{
    // STRING: FF7 0x00907b4c
    return "ADDA";
}
static __inline char *AdObj_Hrc_ABDA(void)
{
    // STRING: FF7 0x00907b54
    return "ABDA";
}
static __inline char *AdObj_Hrc_ABJB(void)
{
    // STRING: FF7 0x00907b5c
    return "ABJB";
}
static __inline char *AdObj_Hrc_AEBC(void)
{
    // STRING: FF7 0x00907b64
    return "AEBC";
}
static __inline char *AdObj_Hrc_AEHD(void)
{
    // STRING: FF7 0x00907b6c
    return "AEHD";
}
static __inline char *AdObj_Hrc_AUFF(void)
{
    // STRING: FF7 0x00907b74
    return "AUFF";
}
static __inline char *AdObj_Hrc_CAHC(void)
{
    // STRING: FF7 0x00907b7c
    return "CAHC";
}
static __inline char *AdObj_Hrc_n_cloud(void)
{
    // STRING: FF7 0x00907b84
    return "n_cloud";
}
static __inline char *AdObj_Hrc_ballet(void)
{
    // STRING: FF7 0x00907b8c
    return "ballet";
}
static __inline char *AdObj_Hrc_n_tifa(void)
{
    // STRING: FF7 0x00907b94
    return "n_tifa";
}
static __inline char *AdObj_Hrc_red(void)
{
    // STRING: FF7 0x00907b9c
    return "red";
}
static __inline char *AdObj_Hrc_cid(void)
{
    // STRING: FF7 0x00907ba0
    return "cid";
}
static __inline char *AdObj_Hrc_yufi(void)
{
    // STRING: FF7 0x00907ba4
    return "yufi";
}
static __inline char *AdObj_Hrc_ketcy(void)
{
    // STRING: FF7 0x00907bac
    return "ketcy";
}
static __inline char *AdObj_Hrc_vincent(void)
{
    // STRING: FF7 0x00907bb4
    return "vincent";
}
static __inline char *AdObj_Hrc_n_erith(void)
{
    // STRING: FF7 0x00907bbc
    return "n_erith";
}
static __inline char *AdObj_Hrc_earithf(void)
{
    // STRING: FF7 0x00907bc4
    return "earithf";
}

// ad_obj streams through its own cursor, not ad_data's: the two readers are
// byte-for-byte identical apart from which global they advance.

// Frees any previous g_FieldModelsData and allocates count model records of 0x288C bytes there.
// Returns 0 when the allocation fails and 1 otherwise. The count is masked to 16 bits. Each record
// has its four name bytes, name[0], clearedBuf[0], hrcPath[0] and scaleText[0], zeroed, along with clearedBytesA[0], clearedBytesB[0], ambient[0],
// lightColor[0][0], lightDir[0][0], attribute, clearedWord, animCount, anims[0].name[0] and animAttribute[0].
// FUNCTION: FF7 0x0063cd40
int __cdecl Field_AllocModelDefs(int count)
{
    unsigned short index;

    if (g_FieldModelsData != 0) {
        GameHeapFree(g_FieldModelsData, AdObjCpp_FileLine358(), 0x358);
        g_FieldModelsData = 0;
    }
    g_FieldModelsData = (FieldModelDef *)GameHeapAllocRaw((count & 0xFFFF) * 0x288C, AdObjCpp_FileLine35C(), 0x35C);
    if (g_FieldModelsData == 0) {
        return 0;
    } else {
        for (index = 0; index < (count & 0xFFFF); index++) {
            g_FieldModelsData[index].name[0] = 0;
            g_FieldModelsData[index].clearedBuf[0] = 0;
            g_FieldModelsData[index].hrcPath[0] = 0;
            g_FieldModelsData[index].scaleText[0] = 0;
            g_FieldModelsData[index].clearedBytesA[0] = 0;
            g_FieldModelsData[index].clearedBytesB[0] = 0;
            g_FieldModelsData[index].ambient[0] = 0;
            g_FieldModelsData[index].lightColor[0][0] = 0;
            g_FieldModelsData[index].lightDir[0][0] = 0;
            g_FieldModelsData[index].attribute = 0;
            g_FieldModelsData[index].clearedWord = 0;
            g_FieldModelsData[index].animCount = 0;
            g_FieldModelsData[index].anims[0].name[0] = 0;
            g_FieldModelsData[index].animAttribute[0] = 0;
        }
        return 1;
    }
}

/*
 * Frees the ad_obj buffer g_FieldModelsData if allocated.
 */
// FUNCTION: FF7 0x0063cf72
void __cdecl Field_FreeAdObjBuffer(void)
{
    if (g_FieldModelsData != 0) {
        GameHeapFree(g_FieldModelsData, AdObjCpp_FileLine37D(), 0x37d);
        g_FieldModelsData = 0;
    }
}

/*
 * Copy the caller's string into the module's own buffer.
 * The `repne scasb` / `rep movsd` / `rep movsb` run is Visual C++ 5.0's
 * inlined strcpy, which #pragma intrinsic turns on at /Od without /Oi.
 * An inlined CRT call here is not evidence that this TU was built
 * optimised.
 * g_FieldModelDataDir holds a directory: read out of a running game it is
 * the install path ("C:\Program Files (x86)\Steam\..."), passed in by
 * Field_InitModuleResources.
 */
// FUNCTION: FF7 0x0063cfa2
void __cdecl Field_SetModelDataDir(char *name)
{
    strcpy(g_FieldModelDataDir, name);
}

/*
 * Generates a batch rename script from short and long model name list files.
 */
// FUNCTION: FF7 0x0063cfd0
void __cdecl Field_WriteRenameScriptFromNameLists(void)
{
    FILE *pShortNames;
    char textBuf[256];
    FILE *pFpLong;
    int lineNo;
    FILE *renameFile;
    char cmdBuf[256];
    int charIndex;
    char baseName[256];
    int len;
    int slashPos;
    pShortNames = Field_FileOpen(AdObj_ShortTxtName(), AdObj_ShortTxtMode());
    pFpLong = Field_FileOpen(AdObj_LongTxtName(), AdObj_LongTxtMode());
    renameFile = Field_FileOpen(AdObj_RenameTxtName(), AdObj_RenameTxtMode());
    for (lineNo = 0; lineNo < 18763; lineNo++) {
        // The comma expression preserves VC5's runtime intrinsic scan;
        // a bare literal is folded into fixed moves absent from the original.
        strcpy(cmdBuf, AdObj_RenCommand());
        textBuf[0] = 0;
        fgets(textBuf, 0x7f, pShortNames);
        if (strlen(textBuf) != 0 && textBuf[strlen(textBuf) - 1] == '\n') {
            textBuf[strlen(textBuf) - 1] = 0;
        }
        strcat(cmdBuf, textBuf);
        strcat(cmdBuf, AdObj_RenSeparator());
        textBuf[0] = 0;
        fgets(textBuf, 0x7f, pFpLong);
        textBuf[strlen(textBuf) - 1] = 0;
        if (strlen(textBuf) != 0 && textBuf[strlen(textBuf) - 1] == '\n') {
            textBuf[strlen(textBuf) - 1] = 0;
        }
        len = slashPos = strlen(textBuf);
        slashPos--;
        while (textBuf[slashPos] != '\\') {
            slashPos--;
        }
        for (charIndex = slashPos + 1; charIndex < len; charIndex++) {
            baseName[charIndex - slashPos - 1] = textBuf[charIndex];
        }
        baseName[charIndex - slashPos - 1] = 0;
        strcat(cmdBuf, baseName);
        strcat(cmdBuf, AdObj_RenNewline());
        Field_FileWrite(renameFile, cmdBuf, strlen(cmdBuf));
    }
    Field_FileClose(renameFile);
    Field_FileClose(pShortNames);
    Field_FileClose(pFpLong);
}

/*
 * Parses a field model list file and populates model definition records.
 */
// FUNCTION: FF7 0x0063d322
int __cdecl Field_ParseModelListFile(char *source)
{
    unsigned short textLength;
    unsigned short subIdx;
    unsigned short modelIndex;
    FILE *stream;
    unsigned short header;
    int u;
    if (source == 0) {
        return 0;
    }
    stream = Field_FileOpen(source, AdObj_ModelListMode());
    if (stream == 0) {
        return 0;
    }
    Field_DebugReadU16(stream, &header);
    if (header != 0) {
        return 0;
    }
    g_FieldModelListCount = 0;
    g_FieldModelExtraCount = 0;
    Field_DebugReadU16(stream, (unsigned short *)&g_FieldModelListCount);
    if (g_FieldModelListCount > 20) {
        g_FieldModelListCount = 20;
    }
    Field_DebugReadU16(stream, (unsigned short *)&g_FieldModelExtraCount);
    /* Retail caller prototype (unsigned short) -> int preserved for /Od argument promotion on `Field_AllocModelDefs`. */
    ((int(__cdecl *)(unsigned short))Field_AllocModelDefs)(g_FieldModelListCount);
    for (modelIndex = 0; modelIndex < g_FieldModelListCount; modelIndex++) {
        Field_DebugReadU16(stream, &textLength);
        Field_FileRead(stream, g_FieldModelsData[modelIndex].name, textLength);
        g_FieldModelsData[modelIndex].name[textLength] = 0;
        Field_DebugReadU16(stream, (unsigned short *)&g_FieldModelsData[modelIndex].attribute);
        Field_DebugReadU16(stream, &textLength);
        Field_FileRead(stream, g_FieldModelsData[modelIndex].hrcPath, textLength);
        g_FieldModelsData[modelIndex].hrcPath[textLength] = 0;
        Field_ResolveModelFilePath(g_FieldModelsData[modelIndex].hrcPath);
        Field_FileRead(stream, g_FieldModelsData[modelIndex].scaleText, 4);
        Field_DebugReadU16(stream, (unsigned short *)&g_FieldModelsData[modelIndex].animCount);
        for (subIdx = 0; subIdx < 3; subIdx++) {
            Field_DebugReadU8(stream, &g_FieldModelsData[modelIndex].lightColor[subIdx][0]);
            Field_DebugReadU8(stream, &g_FieldModelsData[modelIndex].lightColor[subIdx][1]);
            Field_DebugReadU8(stream, &g_FieldModelsData[modelIndex].lightColor[subIdx][2]);
            Field_DebugReadU16(stream, (unsigned short *)&g_FieldModelsData[modelIndex].lightDir[subIdx][0]);
            Field_DebugReadU16(stream, (unsigned short *)&g_FieldModelsData[modelIndex].lightDir[subIdx][1]);
            Field_DebugReadU16(stream, (unsigned short *)&g_FieldModelsData[modelIndex].lightDir[subIdx][2]);
        }
        Field_DebugReadU8(stream, &g_FieldModelsData[modelIndex].ambient[0]);
        Field_DebugReadU8(stream, &g_FieldModelsData[modelIndex].ambient[1]);
        Field_DebugReadU8(stream, &g_FieldModelsData[modelIndex].ambient[2]);
        for (subIdx = 0; subIdx < g_FieldModelsData[modelIndex].animCount; subIdx++) {
            Field_DebugReadU16(stream, &textLength);
            Field_FileRead(stream, g_FieldModelsData[modelIndex].anims[subIdx].name, textLength);
            g_FieldModelsData[modelIndex].anims[subIdx].name[textLength] = 0;
            Field_ResolveModelFilePath((char *)g_FieldModelsData[modelIndex].anims[subIdx].name);
            Field_DebugReadU16(stream, (unsigned short *)&g_FieldModelsData[modelIndex].animAttribute[subIdx]);
        }
    }
    Field_FileClose(stream);
    return 1;
}

/*
 * Model reader: reads a 16-bit value from the model stream cursor into *out; always succeeds.
 */
// FUNCTION: FF7 0x0063d8a6
int __cdecl Field_ModelReadU16(int file, unsigned short *out)
{
    Field_ModelStreamReadU16(out);
    return 1;
}

/*
 * Reads a 16-bit value at the model stream cursor and advances it two bytes.
 */
// FUNCTION: FF7 0x0063d8bc
void __cdecl Field_ModelStreamReadU16(unsigned short *out)
{
    *out = *(unsigned short *)g_pFieldModelCursor;
    g_pFieldModelCursor = g_pFieldModelCursor + 2;
}

/*
 * Model reader: reads a byte from the model stream cursor into *out; always succeeds.
 */
// FUNCTION: FF7 0x0063d8dd
int __cdecl Field_ModelReadU8(int file, unsigned char *out)
{
    Field_ModelStreamReadU8(out);
    return 1;
}

/*
 * Reads a byte at the model stream cursor and advances it.
 */
// FUNCTION: FF7 0x0063d8f3
void __cdecl Field_ModelStreamReadU8(unsigned char *out)
{
    *out = *(unsigned char *)g_pFieldModelCursor;
    g_pFieldModelCursor = g_pFieldModelCursor + 1;
}

/*
 * Model reader: reads a 32-bit value from the model stream cursor into *out; always succeeds.
 */
// FUNCTION: FF7 0x0063d912
int __cdecl Field_ModelReadU32(int file, unsigned int *out)
{
    Field_ModelStreamReadU32(out);
    return 1;
}

/*
 * Reads a 32-bit value at the model stream cursor and advances it four bytes.
 */
// FUNCTION: FF7 0x0063d928
void __cdecl Field_ModelStreamReadU32(unsigned int *out)
{
    *out = *(unsigned int *)g_pFieldModelCursor;
    g_pFieldModelCursor = g_pFieldModelCursor + 4;
}

/*
 * Model reader: copies `size` bytes from the model stream cursor into dst; always succeeds.
 */
// FUNCTION: FF7 0x0063d947
int __cdecl Field_ModelReadBytes(int file, void *dst, int size)
{
    Field_ModelStreamReadBytes(dst, size);
    return 1;
}

/*
 * The ad_data pair with the other cursor, down to the
 * inlined memcpy; see the pragma at the top of this file.
 */
// FUNCTION: FF7 0x0063d961
void __cdecl Field_ModelStreamReadBytes(void *dst, int size)
{
    memcpy(dst, g_pFieldModelCursor, size);
    g_pFieldModelCursor = g_pFieldModelCursor + size;
}

/*
 * Parses the model section of a field data block.
 */
// FUNCTION: FF7 0x0063d993
int __cdecl Field_ParseModelSection(void *source)
{
    unsigned short textLength;
    unsigned short subIdx;
    unsigned short modelIndex;
    int streamPosition;
    unsigned short header;
    int u;
    if (source == 0) {
        return 0;
    }
    g_FieldModelListCount = 0;
    g_FieldModelExtraCount = 0;
    g_pFieldModelCursor = (unsigned char *)Field_GetSectionPtr(2);
    Field_ModelReadU16(streamPosition, &header);
    Field_ModelReadU16(streamPosition, (unsigned short *)&g_FieldModelListCount);
    Field_ModelReadU16(streamPosition, (unsigned short *)&g_FieldModelExtraCount);
    /* Retail caller prototype (unsigned short) -> int preserved for /Od argument promotion on `Field_AllocModelDefs`. */
    ((int(__cdecl *)(unsigned short))Field_AllocModelDefs)(g_FieldModelListCount);
    for (modelIndex = 0; modelIndex < g_FieldModelListCount; modelIndex++) {
        Field_ModelReadU16(streamPosition, &textLength);
        Field_ModelReadBytes(streamPosition, g_FieldModelsData[modelIndex].name, textLength);
        g_FieldModelsData[modelIndex].name[textLength] = 0;
        Field_ModelReadU16(streamPosition, (unsigned short *)&g_FieldModelsData[modelIndex].attribute);
        Field_ModelReadBytes(streamPosition, g_FieldModelsData[modelIndex].hrcPath, 8);
        g_FieldModelsData[modelIndex].hrcPath[8] = 0;
        Field_ModelReadBytes(streamPosition, g_FieldModelsData[modelIndex].scaleText, 4);
        Field_ModelReadU16(streamPosition, (unsigned short *)&g_FieldModelsData[modelIndex].animCount);
        for (subIdx = 0; subIdx < 3; subIdx++) {
            Field_ModelReadU8(streamPosition, &g_FieldModelsData[modelIndex].lightColor[subIdx][0]);
            Field_ModelReadU8(streamPosition, &g_FieldModelsData[modelIndex].lightColor[subIdx][1]);
            Field_ModelReadU8(streamPosition, &g_FieldModelsData[modelIndex].lightColor[subIdx][2]);
            Field_ModelReadU16(streamPosition, (unsigned short *)&g_FieldModelsData[modelIndex].lightDir[subIdx][0]);
            Field_ModelReadU16(streamPosition, (unsigned short *)&g_FieldModelsData[modelIndex].lightDir[subIdx][1]);
            Field_ModelReadU16(streamPosition, (unsigned short *)&g_FieldModelsData[modelIndex].lightDir[subIdx][2]);
        }
        Field_ModelReadU8(streamPosition, &g_FieldModelsData[modelIndex].ambient[0]);
        Field_ModelReadU8(streamPosition, &g_FieldModelsData[modelIndex].ambient[1]);
        Field_ModelReadU8(streamPosition, &g_FieldModelsData[modelIndex].ambient[2]);
        for (subIdx = 0; subIdx < g_FieldModelsData[modelIndex].animCount; subIdx++) {
            Field_ModelReadU16(streamPosition, &textLength);
            Field_ModelReadBytes(streamPosition, g_FieldModelsData[modelIndex].anims[subIdx].name, textLength);
            g_FieldModelsData[modelIndex].anims[subIdx].name[textLength] = 0;
            Field_ModelReadU16(streamPosition, (unsigned short *)&g_FieldModelsData[modelIndex].animAttribute[subIdx]);
        }
    }
    return 1;
}

/*
 * Resolves the full file path for a field model asset.
 */
// FUNCTION: FF7 0x0063de51
void __cdecl Field_ResolveModelFilePath(char *name)
{
    char pathBuf[256];
    unsigned short prefixLength;
    unsigned short nameLen;
    unsigned short pos;
    nameLen = strlen(name);
    if (nameLen > 0) {
        strcpy(pathBuf, g_FieldModelDataDir);
        strcat(pathBuf, (char *)g_pFieldModelDefaultCharDir);
        prefixLength = strlen(pathBuf);
        if (name[1] == '1' && name[2] == 'd') {
            if (name[0x11] == 't' && name[0x12] == 'o' && name[0x13] == 'r' && name[0x20] == '\\' && name[0x21] == '\\') {
                for (pos = 33; pos < nameLen - 1; pos++) {
                    name[pos] = name[pos + 1];
                }
                name[nameLen - 1] = 0;
            }
            if (name[0x10] == '\\') {
                for (pos = 16; pos < nameLen; pos++) {
                    pathBuf[prefixLength + pos - 0x10] = name[pos];
                }
                pathBuf[prefixLength + pos - 0x10] = 0;
            } else {
                for (pos = 13; pos < nameLen; pos++) {
                    pathBuf[prefixLength + pos - 0xd] = name[pos];
                }
                pathBuf[prefixLength + pos - 0xd] = 0;
            }
        } else {
            for (pos = 11; pos < nameLen; pos++) {
                pathBuf[prefixLength + pos - 0xb] = name[pos];
            }
            pathBuf[prefixLength + pos - 0xb] = 0;
        }
        strcpy(name, pathBuf);
    }
}

/*
 * Frees the field models: the 0x14 light owners in g_FieldModelLightData, then for each of the
 * g_FieldHumanAnimState.modelListCountCopy records of g_pFieldModelSlots its textured hundred slots, its model
 * (skeleton first), each of its animations and the animation table, and last the record array
 * itself. Every pointer it frees is cleared.
 */
// FUNCTION: FF7 0x0063e1d8
void __cdecl Field_FreeModels(void)
{
    unsigned short modelIndex;
    unsigned short animIndex;

    for (modelIndex = 0; modelIndex < 0x14; modelIndex++) {
        if (g_FieldModelLightData[modelIndex] != 0) {
            Gfx_LightFreeOwner(1, g_FieldModelLightData[modelIndex]);
            g_FieldModelLightData[modelIndex] = 0;
        }
    }
    for (modelIndex = 0; modelIndex < g_FieldHumanAnimState.modelListCountCopy; modelIndex++) {
        if (g_pFieldModelSlots != 0) {
            Field_FreeTexturedHundredSlots((FieldTexturedSlots *)&g_pFieldModelSlots[modelIndex]);
            if (g_pFieldModelSlots[modelIndex].model != 0) {
                if (g_pFieldModelSlots[modelIndex].model->skeleton != 0) {
                    Skel_Free((PolygonSkelHierarchy *)(g_pFieldModelSlots[modelIndex].model->skeleton));
                }
                GameHeapFree(g_pFieldModelSlots[modelIndex].model, AdObjCpp_FileLine545(), 0x545);
                g_pFieldModelSlots[modelIndex].model = 0;
            }
            for (animIndex = 0; animIndex < g_pFieldModelSlots[modelIndex].animationCount; animIndex++) {
                if (g_pFieldModelSlots[modelIndex].animations != 0 && ((void **)g_pFieldModelSlots[modelIndex].animations)[animIndex] != 0) {
                    Anim_Free((PolygonAnimBuffers *)((void **)g_pFieldModelSlots[modelIndex].animations)[animIndex]);
                    ((void **)g_pFieldModelSlots[modelIndex].animations)[animIndex] = 0;
                }
            }
            if (g_pFieldModelSlots[modelIndex].animations != 0) {
                GameHeapFree((void *)g_pFieldModelSlots[modelIndex].animations, AdObjCpp_FileLine553(), 0x553);
                g_pFieldModelSlots[modelIndex].animations = 0;
            }
        }
    }
    if (g_pFieldModelSlots != 0) {
        GameHeapFree(g_pFieldModelSlots, AdObjCpp_FileLine55A(), 0x55A);
        g_pFieldModelSlots = 0;
    }
}

typedef union FieldLightColor {
    int packed;
    struct {
        unsigned char b, g, r, a;
    } c;
} FieldLightColor;

/*
 * The local aggregate records the observed stack layout. Integer bit copies
 * between light vectors preserve the three scalar moves before each rotation.
 * Eleven signed-short-to-float conversions add compiler-owned stack temporaries.
 */
// FUNCTION: FF7 0x0063e4eb
int __cdecl Field_InstantiateModels(PfileLoadOptions *opts, struct GfxEngineContext *ctx)
{
    struct {
        char error[256];
        char drive[4];
        char filename[256];
        char directory[256];
        char extension[256];
        unsigned short animIndex, pad0;
        unsigned short modelIndex, pad1;
        FieldModelSlot *record;
        float temp[3];
        float light2[3];
        FieldLightColor light0color, ambient;
        float matrix[16];
        char path[256];
        float light0[3];
        FieldLightColor light2color;
        float light1[3];
        FieldLightColor light1color;
    } f;
    if (g_FieldModelsData == 0)
        return 0;
    Field_FreeModels();
    for (f.modelIndex = 0; f.modelIndex < 20; f.modelIndex++)
        g_FieldModelLightData[f.modelIndex] = 0;
    // Map 0x157: models 3, 4, 5 and 7 take the ambient colour (128, 100, 0) instead of their own.
    if (g_FieldCurrentMapId == 0x157) {
        g_FieldModelsData[3].ambient[0] = 128;
        g_FieldModelsData[3].ambient[1] = 100;
        g_FieldModelsData[3].ambient[2] = 0;
        g_FieldModelsData[4].ambient[0] = 128;
        g_FieldModelsData[4].ambient[1] = 100;
        g_FieldModelsData[4].ambient[2] = 0;
        g_FieldModelsData[5].ambient[0] = 128;
        g_FieldModelsData[5].ambient[1] = 100;
        g_FieldModelsData[5].ambient[2] = 0;
        g_FieldModelsData[7].ambient[0] = 128;
        g_FieldModelsData[7].ambient[1] = 100;
        g_FieldModelsData[7].ambient[2] = 0;
    }
    g_FieldHumanAnimState.modelListCountCopy = g_FieldModelListCount;
    g_FieldHumanAnimFlag = 0;
    g_pFieldModelSlots = (FieldModelSlot *)GameHeapAllocRaw(g_FieldHumanAnimState.modelListCountCopy * 0x190,
                                                      // STRING: FF7 0x00907bcc
                                                      "C:\\FF7\\field\\src\\ad_obj.cpp", 1456);
    if (g_pFieldModelSlots == 0)
        return 0;
    Field_BuildQuarterTurnAboutXMatrix((FieldRotationMatrix *)f.matrix);
    for (f.modelIndex = 0; f.modelIndex < g_FieldHumanAnimState.modelListCountCopy; f.modelIndex++) {
        ((int *)&g_FieldModelSortBuffer)[f.modelIndex] = 0;
        f.record = &g_pFieldModelSlots[f.modelIndex];
        f.record->unmapFlag = 0;
        f.record->worldX = 0;
        f.record->worldY = 0;
        f.record->worldZ = 0;
        f.record->initZero_10 = 0;
        f.record->initZero_14 = 0;
        f.record->effectPreset = 0;
        f.record->entityVisible = 0;
        f.record->scale = atoi(g_FieldModelsData[f.modelIndex].scaleText);
        if (f.record->scale > 0x1000)
            f.record->scale = ((short(*)[2])g_FieldMapModelConfigTable)[g_FieldCurrentMapId][0];
        opts->scale = (float)f.record->scale / 4096.0f * 30.4309f;
        f.light0[0] = -(float)g_FieldModelsData[f.modelIndex].lightDir[0][0] / 4096.0f;
        f.light0[1] = -(float)g_FieldModelsData[f.modelIndex].lightDir[0][1] / 4096.0f;
        f.light0[2] = -(float)g_FieldModelsData[f.modelIndex].lightDir[0][2] / 4096.0f;
        f.light1[0] = -(float)g_FieldModelsData[f.modelIndex].lightDir[1][0] / 4096.0f;
        f.light1[1] = -(float)g_FieldModelsData[f.modelIndex].lightDir[1][1] / 4096.0f;
        f.light1[2] = -(float)g_FieldModelsData[f.modelIndex].lightDir[1][2] / 4096.0f;
        f.light2[0] = -(float)g_FieldModelsData[f.modelIndex].lightDir[2][0] / 4096.0f;
        f.light2[1] = -(float)g_FieldModelsData[f.modelIndex].lightDir[2][1] / 4096.0f;
        f.light2[2] = -(float)g_FieldModelsData[f.modelIndex].lightDir[2][2] / 4096.0f;
        *(int *)&f.temp[0] = *(int *)&f.light0[0];
        *(int *)&f.temp[1] = *(int *)&f.light0[1];
        *(int *)&f.temp[2] = *(int *)&f.light0[2];
        RotateVector3ColVec(f.matrix, f.temp, f.light0);
        *(int *)&f.temp[0] = *(int *)&f.light1[0];
        *(int *)&f.temp[1] = *(int *)&f.light1[1];
        *(int *)&f.temp[2] = *(int *)&f.light1[2];
        RotateVector3ColVec(f.matrix, f.temp, f.light1);
        *(int *)&f.temp[0] = *(int *)&f.light2[0];
        *(int *)&f.temp[1] = *(int *)&f.light2[1];
        *(int *)&f.temp[2] = *(int *)&f.light2[2];
        RotateVector3ColVec(f.matrix, f.temp, f.light2);
        f.light0color.c.r = g_FieldModelsData[f.modelIndex].lightColor[0][0];
        f.light0color.c.g = g_FieldModelsData[f.modelIndex].lightColor[0][1];
        f.light0color.c.b = g_FieldModelsData[f.modelIndex].lightColor[0][2];
        f.light0color.c.a = 255;
        f.light1color.c.r = g_FieldModelsData[f.modelIndex].lightColor[1][0];
        f.light1color.c.g = g_FieldModelsData[f.modelIndex].lightColor[1][1];
        f.light1color.c.b = g_FieldModelsData[f.modelIndex].lightColor[1][2];
        f.light1color.c.a = 255;
        f.light2color.c.r = g_FieldModelsData[f.modelIndex].lightColor[2][0];
        f.light2color.c.g = g_FieldModelsData[f.modelIndex].lightColor[2][1];
        f.light2color.c.b = g_FieldModelsData[f.modelIndex].lightColor[2][2];
        f.light2color.c.a = 255;
        f.ambient.c.r = g_FieldModelsData[f.modelIndex].ambient[0];
        f.ambient.c.g = g_FieldModelsData[f.modelIndex].ambient[1];
        f.ambient.c.b = g_FieldModelsData[f.modelIndex].ambient[2];
        f.ambient.c.a = 255;
        opts->lightGroup = Gfx_LightCreateThreeLightOwner((void *)f.light0, (void *)f.light1, (void *)f.light2, f.light0color.packed, f.light1color.packed, f.light2color.packed, f.ambient.packed);
        g_FieldModelLightData[f.modelIndex] = (GfxLightOwner *)opts->lightGroup;
        if (g_FieldClearModelLightFlag8 != 0)
            g_FieldModelLightData[f.modelIndex]->flags &= ~8;
        f.record->animationCount = *(unsigned short *)&g_FieldModelsData[f.modelIndex].animCount;
        f.record->animTable[0x50] = (int)g_FieldModelsData[f.modelIndex].attribute;
        f.record->active = 0;
        f.record->entityVisible = 0;
        f.record->reserved_170 = 1;
        f.record->animId = 0;
        f.record->animations = (int)GameHeapAllocRaw(f.record->animationCount * 4,
                                                        // STRING: FF7 0x00907be8
                                                        "C:\\FF7\\field\\src\\ad_obj.cpp", 1551);
        for (f.animIndex = 0; f.animIndex < f.record->animationCount; f.animIndex++) {
            ((void **)f.record->animations)[f.animIndex] = (void *)Field_LoadAnimation((int)opts, (int)g_FieldModelsData[f.modelIndex].anims[f.animIndex].name);
            if (((void **)f.record->animations)[f.animIndex] == 0) {
                sprintf(f.error,
                        // STRING: FF7 0x00907c04
                        "Fail to load %s", (char *)g_FieldModelsData[f.modelIndex].anims[f.animIndex].name);
                /* PORT: the retail MessageBox ("Error") is a log line on the 3DS. */
                // STRING: FF7 0x00907c14
                plat_log("Error: %s", f.error);
                return 0;
            }
            f.record->animTable[f.animIndex] = (unsigned int)g_FieldModelsData[f.modelIndex].animAttribute[f.animIndex];
            Anim_ScaleRootTranslation((float)f.record->scale / 4096.0f * 30.4309f, (PolygonAnimation *)(((void **)f.record->animations)[f.animIndex]));
        }
        if (f.record->animationCount > 0) {
            field_splitpath(g_FieldModelsData[f.modelIndex].hrcPath, f.drive, f.directory, f.filename, f.extension);
            f.record->partyId = Field_GetPartyIdFromHrcName((int)f.filename);
            strcpy(f.path, f.drive);
            strcat(f.path, f.directory);
            f.record->model = (FieldModelInstance *)Field_LoadSkeletonAndCreateAnimPlayer(0x1e, (int)((void **)f.record->animations)[0], (int)opts, ctx, (int)g_FieldModelsData[f.modelIndex].hrcPath, (int)f.path);
            Field_SetModelAnimation((FieldModel *)f.record, 0);
            if (f.record->model == 0)
                return 0;
            f.record->model->enabled = 1;
            if (f.record->partyId == 9)
                Field_AllocTexturedHundredSlots((FieldTexturedAllocRequest *)&g_FieldEyeTextureList, (FieldTexturedSlots *)f.record);
            else
                Field_AllocTexturedHundredSlots((FieldTexturedAllocRequest *)((char *)&g_FieldEyeTextureList + f.record->partyId * 0x14), (FieldTexturedSlots *)f.record);
        }
    }
    if (g_FieldCurrentMapId == 0x1ac)
        **(int **)&g_FieldModelLightConfig &= ~1;
    return 1;
}

/*
 * Case-insensitively maps one of ten model names to identifiers zero through eight. g_FieldLoadAssets
 * selects the uppercase archive-name set or descriptive-name set; both map two names to identifier
 * two. Returns nine when no name matches.
 */
// FUNCTION: FF7 0x0063f0da
int __cdecl Field_GetPartyIdFromHrcName(int name)
{
    if (g_FieldLoadAssets != 0) {
        if (_stricmp((const char *)name, AdObj_Hrc_AAAA()) == 0) {
            return 0;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_ACGD()) == 0) {
            return 3;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_AAGB()) == 0) {
            return 1;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_ADDA()) == 0) {
            return 4;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_ABDA()) == 0) {
            return 5;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_ABJB()) == 0) {
            return 7;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_AEBC()) == 0) {
            return 8;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_AEHD()) == 0) {
            return 6;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_AUFF()) == 0) {
            return 2;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_CAHC()) == 0) {
            return 2;
        }
    } else {
        if (_stricmp((const char *)name, AdObj_Hrc_n_cloud()) == 0) {
            return 0;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_ballet()) == 0) {
            return 3;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_n_tifa()) == 0) {
            return 1;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_red()) == 0) {
            return 4;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_cid()) == 0) {
            return 5;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_yufi()) == 0) {
            return 7;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_ketcy()) == 0) {
            return 8;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_vincent()) == 0) {
            return 6;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_n_erith()) == 0) {
            return 2;
        }
        if (_stricmp((const char *)name, AdObj_Hrc_earithf()) == 0) {
            return 2;
        }
    }
    return 9;
}
} /* extern "C" */
