/* Copyright (c) bhuiyah, from ff7-recomp-android 69e1951 (https://github.com/bhuiyah/ff7-recomp-android), GPL-3.0-only.
 * Modified for FF7-3DS on 2026-12-05: build_snapshot() of src/ffnx_port/companion.cpp rewritten to read the
 * decomp's globals (gSavemap, gBattleAiGlobals, g_BattleState) into a C struct. See ui_state.h for the mapping. */
#include <string.h>
#include "ff7/types/menu.h"
#include "lib/enums/file.h"
#include "ff7/api/battle.h"
#include "ff7/api/menu.h"
#include "ff7/api/main.h"
#include "ff7/api/wm.h"
#include "ff7/enums/main.h"
#include "ff7/enums/battle.h"
#include "ff7/savemap.h"
#include "ff7/types/battle.h"
#include "ff7/battle.h"
#include "platform.h"
#include "lib/api/movie.h"
#include "lib/api/token.h"
#include "ui_state.h"

extern "C" {

/* FF7 text (ASCII shifted down by 0x20; 0xFF ends it) to printable ASCII. */
static void ff7_text(const unsigned char *s, unsigned max, char *out, unsigned cap)
{
    unsigned o = 0;
    for (unsigned i = 0; i < max && o + 1 < cap; i++) {
        unsigned c = s[i];
        if (c == 0xFF) break;
        if (c > 0x5E) continue;
        out[o++] = (char)(c + 0x20);
    }
    out[o] = 0;
}

static int in_game_mode(int m)
{
    return m == GAME_MODE_FIELD || m == GAME_MODE_BATTLE || m == GAME_MODE_WORLD_MAP || m == GAME_MODE_MENU ||
           m == GAME_MODE_MENU_AFTER_BATTLE;
}

/* The page the bottom screen draws for this snapshot, named after the draw code's own choice (ui_draw.c
 * plat_ui_frame): cinematic draws nothing, opening and other draw logo_panel, the rest draw the party cards. */
static void page_log(const UiSnapshot *s, int gm)
{
    static char shown[16];
    const char *name;
    if (s->layout == UI_LAYOUT_CINEMATIC) name = "cinematic";
    else if (s->layout == UI_LAYOUT_OPENING) name = "opening";
    else if (!in_game_mode(s->gameMode)) name = "other";
    else if (s->mode == UI_MODE_BATTLE) name = "battle";
    else if (s->mode == UI_MODE_WORLD) name = "world";
    else if (s->mode == UI_MODE_MENU) name = "menu";
    else name = "field";
    if (strcmp(shown, name)) {
        strcpy(shown, name);
        plat_log("ui: page %s (game mode %d)", name, gm);
    }
}

#define CALM_READS 3 /* consecutive snapshot reads in a game module with no FMV before gameplay counts as started */
static int s_calm, s_started, s_last = -1;
static UiSnapshot s_good; /* the last snapshot read in a real game mode after gameplay started */
static int s_have_good;

static void fill_game(UiSnapshot *s, int gm)
{
    int i;
    /* Nothing to show until a game is under way (title, credits and the opening leave the savemap holding
     * whatever was there). */
    if (!s_started || s->movie || !in_game_mode(gm)) return;

    s->seconds = gSavemap.seconds;
    s->gil = (unsigned)gSavemap.gil;
    ff7_text((const unsigned char *)gSavemap.location, sizeof gSavemap.location, s->location, sizeof s->location);

    for (i = 0; i < 3; i++) {
        unsigned id = gSavemap.party[i];
        UiMember *m = &s->party[i];
        if (id >= 9) continue;
        const SavemapCharacter *c = &gSavemap.chars[id];
        m->valid = 1;
        ff7_text(c->name, sizeof c->name, m->name, sizeof m->name);
        m->level = c->level;
        m->hp = c->hp; m->mhp = c->maxHp; m->mp = c->mp; m->mmp = c->maxMp;
        /* maxHp/maxMp are the last stat calculation; a member who joined since has stale ones. */
        if (m->hp > m->mhp) m->mhp = c->baseHp;
        if (m->mp > m->mmp) m->mmp = c->baseMp;
        m->limit = c->limitBar;
        m->limitLevel = c->limitLevel;
        if (s->mode == UI_MODE_BATTLE) {
            const BattleCombatant *b = &gBattleAiGlobals.combatants[i];
            if (b->maxHp > 0) { m->hp = b->curHp; m->mhp = b->maxHp; m->mp = b->curMp; m->mmp = b->maxMp; }
        }
        if (m->mhp < 1) m->mhp = 1;
        if (m->mmp < 1) m->mmp = 1;
    }
    s->inGame = s->party[0].valid;
    if (!s->inGame) return;

    if (s->mode == UI_MODE_BATTLE) {
        for (i = 0; i < 6; i++) {
            const BattleCombatant *b = &gBattleAiGlobals.combatants[4 + i];
            UiEnemy *e = &s->enemy[i];
            short idx = g_BattleScene.enemies[i].enemyIndex;
            if (!b->isEnemy || b->maxHp <= 0 || idx < 0 || idx > 2) continue;
            e->valid = 1;
            e->hp = b->curHp; e->mhp = b->maxHp;
            ff7_text(g_BattleState.enemyRecords[idx].name, 32, e->name, sizeof e->name);
            if (b->status & BATTLE_STATUS_DEATH) e->hp = 0;
        }
    }
    if (s->mode == UI_MODE_WORLD) {
        VECTOR p;
        memset(&p, 0, sizeof p);
        WorldEntity_GetPlayerPosition(&p);
        s->hasWorldPos = 1;
        s->worldX = p.vx; s->worldZ = p.vz;
    }

    /* Tab content: only outside battle (the kernel text slot buffers are busy there). */
    if (s->mode == UI_MODE_BATTLE) return;
    for (i = 0; i < UI_MAX_ITEMS; i++) {
        unsigned w = gSavemap.items[i];
        unsigned id = w & 0x1FF, qty = w >> 9;
        if (w == 0xFFFF || !qty || id >= 384) continue;
        UiRow *r = &s->items[s->nItems++];
        ff7_text(Kernel_LookupItemNameText((int)id), 24, r->name, sizeof r->name);
        r->qty = (int)qty;
    }
    for (i = 0; i < UI_MAX_MATERIA; i++) {
        unsigned m = (unsigned)gSavemap.materia[i];
        unsigned id = m & 0xFF, ap = m >> 8;
        if (m == 0xFFFFFFFFu || id == 0xFF || id >= 96) continue;
        UiRow *r = &s->materia[s->nMateria++];
        ff7_text(Kernel_LookupMateriaNameText((int)id), 24, r->name, sizeof r->name);
        r->qty = ap == 0xFFFFFF ? 0 : (int)ap;
    }
    for (i = 0; i < UI_MAX_KEYS; i++) {
        if (!(gSavemap.keyItems[i / 8] >> (i % 8) & 1)) continue;
        UiRow *r = &s->keys[s->nKeys++];
        ff7_text((const unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_KEY_ITEM, i, 8), 24, r->name, sizeof r->name);
    }
}

void ui_state_read(UiSnapshot *s)
{
    int gm = (int)g_EngineGameMode;
    int i;
    memset(s, 0, sizeof(*s));
    s->gameMode = gm;
    /* The game's menu and battle windows draw from g_MenuCornerColor* (BGR + alpha: new-game defaults, a load, the
     * Config menu; the savemap's windowColors were all zero in a new-game run until a save, so they are no source).
     * The decomp's names are swapped on the vertical edge: the vertex at the bottom-left takes g_MenuCornerColorTR
     * and the one at the top-right takes g_MenuCornerColorBL (message_window_draw.cpp). */
    {
        const unsigned char *c[4] = { g_MenuCornerColorTL, g_MenuCornerColorBL, g_MenuCornerColorTR, g_MenuCornerColorBR };
        for (i = 0; i < 4; i++) { /* winColor order: tl, tr (pos), bl (pos), br */
            s->winColor[i][0] = c[i][2];
            s->winColor[i][1] = c[i][1];
            s->winColor[i][2] = c[i][0];
        }
    }
    {
        static unsigned char last[4][3];
        if (memcmp(last, s->winColor, sizeof last)) {
            memcpy(last, s->winColor, sizeof last);
            plat_log("ui: window colours tl %d,%d,%d tr %d,%d,%d bl %d,%d,%d br %d,%d,%d",
                     s->winColor[0][0], s->winColor[0][1], s->winColor[0][2], s->winColor[1][0], s->winColor[1][1],
                     s->winColor[1][2], s->winColor[2][0], s->winColor[2][1], s->winColor[2][2], s->winColor[3][0],
                     s->winColor[3][1], s->winColor[3][2]);
        }
    }
    switch (gm) {
    case GAME_MODE_FIELD: s->mode = UI_MODE_FIELD; break;
    case GAME_MODE_BATTLE: s->mode = UI_MODE_BATTLE; break;
    case GAME_MODE_WORLD_MAP: s->mode = UI_MODE_WORLD; break;
    case GAME_MODE_MENU: case GAME_MODE_MENU_AFTER_BATTLE: s->mode = UI_MODE_MENU; break;
    default: s->mode = UI_MODE_OTHER; break;
    }
    s->movie = !Movie_IsNotPlaying(); /* the decomp's own FMV state (g_Movie_isPlaying) */
    /* Gameplay has started once the field, a battle or the world map has been running with no FMV on screen.
     * The new-game savemap already holds a party (Cloud as the placeholder "Ex-SOLDIER") during the title, NEW GAME
     * and the opening movie, so the savemap alone says nothing. Sticky: menus and the credits keep it. */
    if (!s->movie && (gm == GAME_MODE_FIELD || gm == GAME_MODE_BATTLE || gm == GAME_MODE_WORLD_MAP)) {
        if (++s_calm >= CALM_READS) s_started = 1;
    } else if (s->movie || !in_game_mode(gm)) {
        s_calm = 0;
    }
    s->layout = s->movie ? UI_LAYOUT_CINEMATIC : !s_started ? UI_LAYOUT_OPENING
              : s->mode == UI_MODE_BATTLE ? UI_LAYOUT_BATTLE : UI_LAYOUT_FIELD;
    if (s->layout != s_last) {
        plat_log("ui: layout %d (game mode %d, movie %d, started %d)", s->layout, gm, s->movie, s_started);
        s_last = s->layout;
    }
    if (s_started && !s->movie && !in_game_mode(gm) && s_have_good) {
        /* A transitional game mode (the swirl into a battle, the battle load) keeps the last real page and its data:
         * the cards are not drawn empty and the title panel does not show. Before gameplay starts nothing changes. */
        *s = s_good;
    } else {
        fill_game(s, gm);
        if (s_started && !s->movie && s->inGame) { s_good = *s; s_have_good = 1; }
    }
    page_log(s, gm);
}

const unsigned char *ui_text_spacing(void)
{
    return g_pTextSpacing;
}

} /* extern "C" */
