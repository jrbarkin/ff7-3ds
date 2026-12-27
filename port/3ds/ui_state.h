/* Copyright (c) bhuiyah, from ff7-recomp-android 69e1951 (https://github.com/bhuiyah/ff7-recomp-android), GPL-3.0-only.
 * Modified for FF7-3DS on 2026-12-05: the companion game-state snapshot (src/ffnx_port/companion.cpp) rebuilt
 * as a plain C struct filled from the decomp's own globals instead of recomp PC-address reads and JSON.
 *
 * Game-state snapshot for the bottom-screen UI (area: ui). ui_state.cpp fills it from the decomp's globals;
 * ui_draw.c only reads it. Mapping from companion.cpp's PC-address reads:
 *   savemap 0xDBFD38              -> gSavemap (ff7/savemap.h)
 *   mode (getmode_cached)         -> g_EngineGameMode (0xCBF9DC, enum GameMode)
 *   play time (ff7_ss_location)   -> gSavemap.seconds (+0xB80); location -> gSavemap.location (+0xF0C, FF7 text)
 *   gil                           -> gSavemap.gil (+0xB7C)
 *   party / chars / items / keys  -> gSavemap.party, .chars[], .items[0x140] (id = w & 0x1FF, qty = w >> 9,
 *                                    0xFFFF empty), .materia[0xC8] (id low byte, AP above; 0xFFFFFFFF empty),
 *                                    .keyItems[8] (one bit per key item)
 *   item/materia/key names        -> Kernel_LookupItemNameText / Kernel_LookupMateriaNameText /
 *                                    Kernel_LookupUiText(KERNEL_TEXT_KEY_ITEM) instead of kernel2_sections
 *   battle party HP/MP            -> gBattleAiGlobals.combatants[0..2] (0x9AB0DC)
 *   battle enemies                -> combatants[4..9] (curHp/maxHp/status/isEnemy); the name is
 *                                    g_BattleState.enemyRecords[g_BattleScene.enemies[i].enemyIndex].name
 *                                    (the companion read scene.bin at 0x9A8E9C directly)
 *   world map position            -> WorldEntity_GetPlayerPosition (companion read 0xE04918)
 *   ATB gauge (0x9A8B14), field UC flag (0xCC040C), speed/booster state, achievements: not mapped. */
#ifndef FF7_3DS_UI_STATE_H
#define FF7_3DS_UI_STATE_H

#ifdef __cplusplus
extern "C" {
#endif

/* What the bottom screen shows. Decided in ui_state_read from real state, not from the savemap. */
enum UiLayout { UI_LAYOUT_OPENING = 0, UI_LAYOUT_FIELD, UI_LAYOUT_BATTLE, UI_LAYOUT_CINEMATIC };

enum UiMode { UI_MODE_NONE = 0, UI_MODE_FIELD, UI_MODE_BATTLE, UI_MODE_WORLD, UI_MODE_MENU, UI_MODE_OTHER };

#define UI_MAX_ITEMS 320
#define UI_MAX_MATERIA 200
#define UI_MAX_KEYS 64

typedef struct UiMember {
    int valid;
    char name[14];
    int level;
    int hp, mhp, mp, mmp;
    int limit;       /* 0..255 */
    int limitLevel;
} UiMember;

typedef struct UiEnemy {
    int valid;
    char name[22];
    int hp, mhp;
} UiEnemy;

typedef struct UiRow {
    char name[24];
    int qty; /* item count, materia AP, or 0 */
} UiRow;

typedef struct UiSnapshot {
    int mode;        /* enum UiMode */
    int gameMode;    /* raw g_EngineGameMode */
    int inGame;      /* gameplay has really started and a party exists */
    int movie;       /* an FMV is playing */
    int layout;      /* enum UiLayout */
    /* The game's window colours, RGB per corner: [0] top-left, [1] top-right, [2] bottom-left, [3] bottom-right.
     * Live (g_MenuCornerColor*; the Config menu edits them); read every snapshot, even before a game starts. */
    unsigned char winColor[4][3];
    char location[26];
    unsigned seconds;
    unsigned gil;
    UiMember party[3];
    UiEnemy enemy[6];
    int hasWorldPos;
    int worldX, worldZ; /* world units; the map is 36*8192 by 28*8192 */
    int nItems, nMateria, nKeys;
    UiRow items[UI_MAX_ITEMS];
    UiRow materia[UI_MAX_MATERIA];
    UiRow keys[UI_MAX_KEYS];
} UiSnapshot;

/* Re-read the decomp globals into *s (the caller throttles; the lists cost a few hundred lookups). */
void ui_state_read(UiSnapshot *s);

/* The game's glyph advance table (kernel/window.bin metrics, g_pTextSpacing: per FF7 text code, bits 7..5 lead, bits
 * 4..0 width), or NULL until the kernel files are loaded. */
const unsigned char *ui_text_spacing(void);

#ifdef __cplusplus
}
#endif
#endif
