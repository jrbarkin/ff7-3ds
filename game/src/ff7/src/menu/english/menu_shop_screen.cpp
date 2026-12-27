// src/ff7/src/menu/english/menu_shop_screen.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: The shop menu screen: its setup, frame and module tick, purchase limits, owned and
//   equipped counts, materia sell and base prices, and the materia, gear and comparison panels
//   drawn in both scales, plus counting materia in stock.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "ff7/types/menu.h"
#include "ff7/enums/menu.h"
#include "lib/enums/file.h"
#include "lib/enums/sound.h"
#include <string.h>
#include <stdlib.h>
#include "ff7/api/battle.h"
#include "ff7/api/menu.h"
#include "lib/api/file.h"
#include "lib/api/sound.h"
#include "ff7/savemap.h"
#include "ff7/enums/main.h"
extern "C" {

struct EnglishWindowFrame;

#pragma intrinsic(abs, memcpy, memset)

// clang-format off
// Text: "Wpn." "Arm."
// GLOBAL: FF7 0x009229b0
unsigned char g_MenuShopEquipmentLabels[40] EXE_DATA;
// Text: "Ability list" "Equip effect"
// GLOBAL: FF7 0x009229d8
unsigned char g_MenuShopAbilityLabels[40] EXE_DATA;
#define g_MenuShopEquipEffectLabel (g_MenuShopAbilityLabels + 0x14)
// The shop and menu texts (encoded, mostly 20-byte records; the growth names start at byte 0x3c8 and are 22 bytes
// apart).
// Text: "Check" "Arrange" "AP" "To next level" "MASTER" "Arrange" "Exchange" "Remove all" "Trash"
//       "Dexterity" "Cover" "Magic" "Luck" "MASTER" "Strength" "Vitality" "Magic" "Magic def"
//       "Dexterity" "Luck" "MaxHP" "MaxMP" "MaxHPUP" "MaxMPUP" "EXP.UP" "Gil UP" "Encount Down"
//       "Encount Up" "Meet Chocobos" "Pre-emptive" "Long range attack" "Attack all"
//       "Counter attack" "Attack-All" "Continuous Attack" "HP MP change" "A" "D"
//       "Buy   Sell     Exit" "Gil" "Owned" "Equipped" "Total" "How many" "Item      Materia"
//       "Gil remaining" "Price for Master" "Price through AP" "Wpn." "Arm." "Acc." "Accessory:"
//       "Strength" "Speed" "Stamina" "Spirit" "Magic power" "Luck" "attack" "attack %" "defense"
//       "defense %" "Magic attack" "Magic defense" "magic defense %" "Slot" "Growth" "Nothing"
//       "Normal" "Double" "Triple"
// GLOBAL: FF7 0x00922a00
unsigned char g_MenuShopTextTable[1480] EXE_DATA;
// The 55 FF7-encoded shop caption and dialogue rows (20 bytes per row; prompts span consecutive rows):
//   [0] "Item Shop", [1] "Weapon Shop", [2] "Item Shop", [3] "Materia Shop", [4] "General Store",
//   [5] "Vegetable Store", [6] "Accessory Shop", [7] "Tool Shop", [8] "Hotel Shop",
//   [9] "    Welcome!", [11..12] "          What would you like to buy?",
//   [13..15] "                How many would you like?!", [16..17] "  What would you like to sell?!",
//   [18..20] "        How many would you like to sell?!", [20+14..21] "Thank You!", [23] "Thank You!",
//   [25..26] "      You don't have enough money!",
//   [32] "    Howdy!", [34..35] "          What ken I do ya fer?",
//   [36..38] "                How many of 'em you want?", [39..40] "  You got sumthin' ta sell?",
//   [41..42] "        How many ya want?", [43..44] "              Much Obliged!",
//   [46..47] "Y'all come back now, y'hear?", [48..50] "      This some sorta joke? You ain't got enough!"
// GLOBAL: FF7 0x00922fc8
unsigned char g_MenuCaptions[55][20] EXE_DATA;
/* The 80 shops; each record's count is at most 10 and its entries past count are 0. */
// GLOBAL: FF7 0x00923418
MenuShopRecord g_MenuShopRecords[80] EXE_DATA;
// GLOBAL: FF7 0x00924e58
unsigned char g_MenuShopPriceTable[2052] EXE_DATA;
// GLOBAL: FF7 0x0092565c
int g_MenuShopState = (-1);
// GLOBAL: FF7 0x00925660
EnglishWindowFrame g_MenuShopWindowRects2x[15] EXE_DATA;
// GLOBAL: FF7 0x009256d8
EnglishWindowFrame g_MenuShopWindowRects1x[15] EXE_DATA;
// GLOBAL: FF7 0x00925750
struct EnglishWindowFrame g_ShopWindowRectangle2x EXE_DATA;
// GLOBAL: FF7 0x00925758
struct EnglishWindowFrame g_ShopCaptionRectangle1x EXE_DATA;
// The shop list's scroll bar: the short[7] description Menu_DrawScrollBar2x/1x take (visible rows, row count,
// first row, then the bar's x, y, width and height).
// GLOBAL: FF7 0x00dd4700
MenuShopScrollBar g_MenuShopScrollBar = {0};
// GLOBAL: FF7 0x00dd4710
EnglishWindowFrame *g_MenuShopWindows = 0;
// GLOBAL: FF7 0x00dd4714
MenuMateriaDetail *g_pMenuShopMateriaRecord = 0;
// GLOBAL: FF7 0x00dd4718
unsigned int g_MenuShopFrameCounter = 0;
unsigned char g_bssPad_00dd471c[4] = {0};
// GLOBAL: FF7 0x00dd4720
int *g_MenuShopPrices = 0;
// GLOBAL: FF7 0x00dd4724
int g_MenuShopIndex = 0;
// GLOBAL: FF7 0x00dd4728
int g_MenuShopTitleIndex = 0;
// GLOBAL: FF7 0x00dd472c
int g_MenuShopTextSet = 0;
// GLOBAL: FF7 0x00dd4730
int g_MenuShopTotalCost = 0;
// GLOBAL: FF7 0x00dd4734
int g_MenuShopPhase = MENU_SHOP_FADE_IN;
// GLOBAL: FF7 0x00dd4738
int g_MenuShopFrameParity = 0;
// GLOBAL: FF7 0x00dd473c
int g_MenuShopTradeQuantity = 0;
// GLOBAL: FF7 0x00dd4740
int g_MenuShopQuantitySlide = 0;
// GLOBAL: FF7 0x00dd4744
// PORT(arm): retail relied on the pad that follows; GCC does not keep that order, so give the buffer
// real room (it is used as MenuMateriaDetail / BattleMateriaStatPlusAbility).
unsigned char g_MenuShopBuffer[0x200] = {0};
typedef char g_MenuShopBuffer_size_check[(sizeof(MenuMateriaDetail) <= sizeof(g_MenuShopBuffer)) ? 1 : -1];
unsigned char g_bssPad_00dd4748[9216] = {0};
// The shop's ten 14-dword MenuCursor blocks (block 0 the Buy/Sell/Exit menu, 1 the buy list, 2 the sell list, 3
// the materia list, 6 the two-way choice): MenuCursor_Update walks them as g_MenuShopCursorBlock + state * 56.
// GLOBAL: FF7 0x00dd6b48
MenuCursor g_MenuShopCursorBlock[10] = {0};
// GLOBAL: FF7 0x00dd6d78
int g_MenuShopStarted = 0;
unsigned char g_bssPad_00dd6d7c[4] = {0};
// clang-format on

void __cdecl Savemap_AddItem(int itemRef);

/*
 * Counts total quantity of given materia in player's stock.
 */
// FUNCTION: FF7 0x00719d20
int __cdecl Savemap_CountMateriaInStock(int materiaId)
{
    int count;
    int i;

    if (materiaId == 0xFF) {
        return 0;
    } else {
        i = 0;
        for (count = i; i < 200; i++) {
            if ((gSavemap.materia[i] & 0xFF) == materiaId) {
                count++;
            }
        }
        return count;
    }
}

/*
 * Selects shop `index`: stores it in g_MenuShopIndex, takes the shop record's byte 1 as the
 * shopkeeper's text set (g_MenuShopTextSet, a 460-byte block of g_MenuCaptions) and byte 0 as the
 * title caption (g_MenuShopTitleIndex), and clears the total cost.
 */
// FUNCTION: FF7 0x00719d7a
void __cdecl Menu_ShopSelectShop(int index)
{
    *(char *)&g_MenuNonTopLevelScreenFlag = 1;
    g_MenuShopIndex = index;
    g_MenuShopTextSet = g_MenuShopRecords[index].textSet;
    g_MenuShopTitleIndex = g_MenuShopRecords[index].titleIndex;
    g_MenuShopTotalCost = 0;
}

/*
 * Draws the shop's title (g_MenuCaptions[g_MenuShopTitleIndex]) centred, and its window, in 2x mode.
 */
// FUNCTION: FF7 0x00719dbe
void __cdecl Menu_DrawShopTitle2x(void)
{
    Menu_EmptyTextHook(0x80);
    Menu_DrawEncodedString2x(
        g_ShopWindowRectangle2x.x + 0x76 -
            Menu_MeasureEncodedString2x(g_MenuCaptions[g_MenuShopTitleIndex]) / 2,
        13, g_MenuCaptions[g_MenuShopTitleIndex], 7, 0.0f);
    Menu_DrawWindowFrame2x(&g_ShopWindowRectangle2x, 0.0f);
}

/*
 * Draws the shop's title (g_MenuCaptions[g_MenuShopTitleIndex]) centred, and its window, in 1x mode.
 */
// FUNCTION: FF7 0x00719e27
void __cdecl Menu_DrawShopTitle1x(void)
{
    Menu_EmptyTextHook(0x80);
    Menu_DrawEncodedString1x(
        g_ShopCaptionRectangle1x.x + 0x3b -
            Menu_MeasureEncodedString1x(g_MenuCaptions[g_MenuShopTitleIndex]) / 2,
        7, g_MenuCaptions[g_MenuShopTitleIndex], 7, 0.0f);
    Menu_DrawWindowFrame1x(&g_ShopCaptionRectangle1x, 0.0f);
}

/*
 * Draws equipment comparison panel between shop item and party gear in 2x mode.
 */
// FUNCTION: FF7 0x00719e90
void __cdecl Menu_DrawShopEquipComparisonPanel2x(unsigned int frameCounter)
{
    int newAttack;
    int armorDef;
    unsigned int colorCode;
    int slot;
    int curAtk;
    int posX;
    int posY;
    int isLowerRow;
    int newDef;
    int entId;

    for (slot = 0; slot < 3; slot++) {
        if (gSavemap.party[slot] == PARTY_CHAR_NONE) {
            continue;
        }
        entId = gSavemap.party[slot];
        posX = entId % 3 * 189 + 23;
        posY = entId / 3 * 54 + 311;
        colorCode = frameCounter & 0x7F;
        if (colorCode > 0x3F) {
            colorCode = 0x3F - (colorCode - 0x40);
        }
        Menu_DrawShopPartyTileHighlight2x(posX, posY, 40, 51, colorCode << 2);
    }
    for (slot = 0; slot < 9; slot++) {
        if ((gSavemap.phsVisibilityMask & (1 << slot)) == 0) {
            continue;
        }
        colorCode = slot % 3;
        isLowerRow = slot > 2;
        posX = slot % 3 * 189 + 23;
        posY = slot / 3 * 54 + 311;
        Menu_DrawCharPortraitById2x(posX, posY, 40, 51, slot, 0.2f);
        curAtk = g_KernelWeaponDataArray[gSavemap.chars[slot].weapon].attackBonusByte;
        newAttack = curAtk;
        armorDef = g_KernelArmorDataArray[gSavemap.chars[slot].armor].physicalDefense;
        newDef = armorDef;
        entId = g_MenuShopRecords[g_MenuShopIndex].entries[g_MenuShopCursorBlock[1].row + g_MenuShopCursorBlock[1].scrollTop].id;
        switch (g_MenuShopRecords[g_MenuShopIndex].entries[g_MenuShopCursorBlock[1].row + g_MenuShopCursorBlock[1].scrollTop].kind) {
        case MENU_SHOP_ENTRY_ITEM:
            if (entId < 0x80) {
                continue;
            }
            if (entId < 0x100) {
                if (g_KernelWeaponDataArray[(entId - 0x80)].equipMask & (1 << slot)) {
                    newAttack = g_KernelWeaponDataArray[(entId - 0x80)].attackBonusByte;
                } else {
                    continue;
                }
            } else if (entId < 0x120) {
                if (g_KernelArmorDataArray[(entId - 0x100)].equipMask & (1 << slot)) {
                    newDef = g_KernelArmorDataArray[(entId - 0x100)].physicalDefense;
                } else {
                    continue;
                }
            } else if (entId < 0x140) {
                continue;
            }
            break;
        case MENU_SHOP_ENTRY_MATERIA:
            continue;
        case MENU_SHOP_ENTRY_NOTHING:
            continue;
        }
        if (newAttack > curAtk) {
            colorCode = 6;
        } else if (newAttack < curAtk) {
            colorCode = 2;
        } else {
            colorCode = 7;
        }
        Menu_DrawEncodedString2x(posX + 0x30, posY + 0x1E, &g_MenuShopTextTable[0x2fa], 5, 0.2f);
        Menu_DrawEncodedString2x(posX + 0x30, posY + 4, &g_MenuShopTextTable[0x2f8], 5, 0.2f);
        Menu_DrawDecimalNumber2x(posX + 0x50, posY + 9, curAtk, 3, 7, 0.2f);
        DrawIconGlyph16_2x(posX + 0x73, posY + 9, 0xDA, 5, 0.2f);
        Menu_DrawDecimalNumber2x(posX + 0x80, posY + 9, newAttack, 3, colorCode, 0.2f);
        if (newDef > armorDef) {
            colorCode = 6;
        } else if (newDef < armorDef) {
            colorCode = 2;
        } else {
            colorCode = 7;
        }
        Menu_DrawDecimalNumber2x(posX + 0x50, posY + 0x22, armorDef, 3, 7, 0.2f);
        DrawIconGlyph16_2x(posX + 0x73, posY + 0x22, 0xDA, 5, 0.2f);
        Menu_DrawDecimalNumber2x(posX + 0x80, posY + 0x22, newDef, 3, colorCode, 0.2f);
    }
}

/*
 * Draws equipment comparison panel between shop item and party gear in 1x mode.
 */
// FUNCTION: FF7 0x0071a2c1
void __cdecl Menu_DrawShopEquipComparisonPanel1x(unsigned int frameCounter)
{
    int newAttack;
    int armorDef;
    unsigned int colorCode;
    int slot;
    int curAtk;
    int posX;
    int posY;
    int isLowerRow;
    int newDef;
    int entId;

    for (slot = 0; slot < 3; slot++) {
        if (gSavemap.party[slot] == PARTY_CHAR_NONE) {
            continue;
        }
        entId = gSavemap.party[slot];
        posX = entId % 3 * 96 + 12;
        posY = entId / 3 * 27 + 156;
        colorCode = frameCounter & 0x7F;
        if (colorCode > 0x3F) {
            colorCode = 0x3F - (colorCode - 0x40);
        }
        Menu_DrawShopPartyTileHighlight1x(posX, posY, 20, 26, colorCode << 2);
    }
    for (slot = 0; slot < 9; slot++) {
        if ((gSavemap.phsVisibilityMask & (1 << slot)) == 0) {
            continue;
        }
        colorCode = slot % 3;
        isLowerRow = slot > 2;
        posX = slot % 3 * 96 + 12;
        posY = slot / 3 * 27 + 156;
        Menu_DrawCharPortraitById1x(posX, posY, 20, 26, slot, 0.2f);
        curAtk = g_KernelWeaponDataArray[gSavemap.chars[slot].weapon].attackBonusByte;
        newAttack = curAtk;
        armorDef = g_KernelArmorDataArray[gSavemap.chars[slot].armor].physicalDefense;
        newDef = armorDef;
        entId = g_MenuShopRecords[g_MenuShopIndex].entries[g_MenuShopCursorBlock[1].row + g_MenuShopCursorBlock[1].scrollTop].id;
        switch (g_MenuShopRecords[g_MenuShopIndex].entries[g_MenuShopCursorBlock[1].row + g_MenuShopCursorBlock[1].scrollTop].kind) {
        case MENU_SHOP_ENTRY_ITEM:
            if (entId < 0x80) {
                continue;
            }
            if (entId < 0x100) {
                if (g_KernelWeaponDataArray[(entId - 0x80)].equipMask & (1 << slot)) {
                    newAttack = g_KernelWeaponDataArray[(entId - 0x80)].attackBonusByte;
                } else {
                    continue;
                }
            } else if (entId < 0x120) {
                if (g_KernelArmorDataArray[(entId - 0x100)].equipMask & (1 << slot)) {
                    newDef = g_KernelArmorDataArray[(entId - 0x100)].physicalDefense;
                } else {
                    continue;
                }
            } else if (entId < 0x140) {
                continue;
            }
            break;
        case MENU_SHOP_ENTRY_MATERIA:
            continue;
        case MENU_SHOP_ENTRY_NOTHING:
            continue;
        }
        if (newAttack > curAtk) {
            colorCode = 6;
        } else if (newAttack < curAtk) {
            colorCode = 2;
        } else {
            colorCode = 7;
        }
        Menu_DrawEncodedString1x(posX + 0x18, posY + 0xF, &g_MenuShopTextTable[0x2fa], 5, 0.2f);
        Menu_DrawEncodedString1x(posX + 0x18, posY + 2, &g_MenuShopTextTable[0x2f8], 5, 0.2f);
        Menu_DrawDecimalNumber1x(posX + 0x28, posY + 5, curAtk, 3, 7, 0.2f);
        DrawIconGlyph16_1x(posX + 0x3A, posY + 5, 0xDA, 5, 0.2f);
        Menu_DrawDecimalNumber1x(posX + 0x40, posY + 5, newAttack, 3, colorCode, 0.2f);
        if (newDef > armorDef) {
            colorCode = 6;
        } else if (newDef < armorDef) {
            colorCode = 2;
        } else {
            colorCode = 7;
        }
        Menu_DrawDecimalNumber1x(posX + 0x28, posY + 0x11, armorDef, 3, 7, 0.2f);
        DrawIconGlyph16_1x(posX + 0x3A, posY + 0x11, 0xDA, 5, 0.2f);
        Menu_DrawDecimalNumber1x(posX + 0x40, posY + 0x11, newDef, 3, colorCode, 0.2f);
    }
}

/*
 * Initializes shop menu screen state, cursors, and views.
 */
// FUNCTION: FF7 0x0071a6e6
void __cdecl Menu_ShopScreenInit(void)
{
    g_MenuShopPrices = (int *)g_MenuShopPriceTable;
    MenuCursor_Init(g_MenuShopCursorBlock, 0, 0, 3, 1, 0, 0, 3, 1, 0, 0, 1, 0, 0,
                    0);
    MenuCursor_Init(&g_MenuShopCursorBlock[2], 0, 0, 2, 10, 0, 0, 2, 160, 0, 0, 2,
                    0, 0, 1);
    MenuCursor_Init(&g_MenuShopCursorBlock[3], 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0,
                    0, 0, 0);
    if (g_MenuIsSmallViewport320x240 != 1) {
        g_MenuShopWindows = g_MenuShopWindowRects2x;
    } else {
        g_MenuShopWindows = g_MenuShopWindowRects1x;
    }
    Menu_LoadAllCharPortraits(0);
    g_MenuShopState = SHOP_MENU_MAIN_MENU;
}

/*
 * Calculates maximum purchasable item quantity based on current gil.
 */
// FUNCTION: FF7 0x0071a7a9
int __cdecl Menu_ShopGetMaxPurchasableQuantity(void)
{
    /* The partial result lives in esi across the second call: one
       expression, two calls, and VC5 keeps the difference in a
       callee-saved register rather than a slot. */
    return 0x63 - Menu_ShopGetSelectedEntryOwnedCount() - Menu_ShopCountSelectedEntryEquipped();
}

/*
 * Gets owned quantity of currently selected shop item.
 */
// FUNCTION: FF7 0x0071a7c5
int __cdecl Menu_ShopGetSelectedEntryOwnedCount(void)
{
    int result;
    int item;

    item = g_MenuShopRecords[g_MenuShopIndex].entries[g_MenuShopCursorBlock[1].row + g_MenuShopCursorBlock[1].scrollTop].id;
    switch (g_MenuShopRecords[g_MenuShopIndex].entries[g_MenuShopCursorBlock[1].row + g_MenuShopCursorBlock[1].scrollTop].kind) {
    case MENU_SHOP_ENTRY_ITEM:
        result = Savemap_FindItem((unsigned short)item);
        if (result == 0xffff) {
            result = 0;
        } else {
            result = result >> 9;
        }
        break;
    case MENU_SHOP_ENTRY_MATERIA:
        result = Savemap_CountMateriaInStock(item & 0xff);
        break;
    case MENU_SHOP_ENTRY_NOTHING:
        result = 0;
        break;
    }
    return result;
}

/*
 * Counts equipped copies of selected item across active party.
 */
// FUNCTION: FF7 0x0071a873
int __cdecl Menu_ShopCountSelectedEntryEquipped(void)
{
    int scratch;
    unsigned int materiaIndex;
    unsigned int characterIdx;
    int count;
    int itemId;

    count = 0;
    itemId = g_MenuShopRecords[g_MenuShopIndex].entries[g_MenuShopCursorBlock[1].row + g_MenuShopCursorBlock[1].scrollTop].id;
    for (characterIdx = 0; characterIdx < 9; characterIdx++) {
        if ((gSavemap.phsVisibilityMask & (1 << characterIdx)) == 0) {
            continue;
        }
        switch (g_MenuShopRecords[g_MenuShopIndex].entries[g_MenuShopCursorBlock[1].row + g_MenuShopCursorBlock[1].scrollTop].kind) {
        case MENU_SHOP_ENTRY_ITEM:
            if (itemId < 0x80) { /* empty first arm: lib/codegen.h */
            } else if (itemId < 0x100) {
                if (gSavemap.chars[characterIdx].weapon + 0x80 == itemId) {
                    count++;
                }
            } else if (itemId < 0x120) {
                if (gSavemap.chars[characterIdx].armor + 0x100 == itemId) {
                    count++;
                }
            } else if (itemId < 0x140 &&
                       gSavemap.chars[characterIdx].accessory + 0x120 == itemId) {
                count++;
            }
            break;
        case MENU_SHOP_ENTRY_MATERIA:
            for (materiaIndex = 0; materiaIndex < 8; materiaIndex++) {
                if ((gSavemap.chars[characterIdx].weaponMateria[materiaIndex] & 0xff) ==
                    (itemId & 0xff)) {
                    count++;
                }
            }
            for (materiaIndex = 0; materiaIndex < 8; materiaIndex++) {
                if ((gSavemap.chars[characterIdx].armorMateria[materiaIndex] & 0xff) ==
                    (itemId & 0xff)) {
                    count++;
                }
            }
            break;
        case MENU_SHOP_ENTRY_NOTHING:
            scratch = 0;
            break;
        }
    }
    return count;
}

/*
 * Checks if player has available free inventory slot for materia.
 */
// FUNCTION: FF7 0x0071aa5e
int __cdecl Menu_ShopHasFreeMateriaStockSlot(void)
{
    int any;
    int i;

    any = 0;
    for (i = 0; i < 200; i++) {
        if (gSavemap.materia[i] == -1) {
            any = 1;
        }
    }
    return any;
}

/*
 * Main per-frame update and input dispatcher for shop menu.
 */
// FUNCTION: FF7 0x0071aaa3
int __cdecl Menu_ShopScreenFrame(unsigned int frameCounter)
{
    /* Block-scoped extern retained from retail declaration scope. */
    extern int g_MenuFrameClearFlag;
struct BattleMateriaStatPlusAbility;
    /* Block-scoped extern retained from retail declaration scope. */
    extern struct BattleMateriaStatPlusAbility *g_MateriaCurrentAbilityMask;
    /* Retail call was unprototyped and pushes 32-bit int rather than narrow char/short; local override preserves push width. */
    struct {
        int slide;
        int growth;
        int item;
        int equipped;
        int rows;
        int i;
        int y;
        int row;
        int column;
        int quantity;
        int owned;
        int materiaRow;
        int restrictions;
        int equipType;
        EnglishWindowFrame rect;
        int colour;
        unsigned char *text;
    } v; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    if (g_MenuShopPhase == MENU_SHOP_FADE_IN) {
        if (Menu_LoadScreenFadeStep(-10) == 0)
            g_MenuShopPhase = MENU_SHOP_FADE_ACTIVE;
    } else if (g_MenuShopPhase == MENU_SHOP_FADE_OUT && Menu_LoadScreenFadeStep(10) == 255) {
        g_MenuShopPhase = MENU_SHOP_FADE_DONE;
        g_MenuOverlayActive = 0;
        g_MenuShopStarted = g_MenuOverlayActive;
    }
    g_pMenuShopMateriaRecord = (MenuMateriaDetail *)&g_MenuShopBuffer;
    g_MateriaCurrentAbilityMask = (struct BattleMateriaStatPlusAbility *)&g_MenuShopBuffer;
    if (g_MenuIsSmallViewport320x240 != 1) {
        Menu_DrawShopTitle2x();
        switch (g_MenuShopState) {
        case SHOP_MENU_SELL_ITEM_OR_MATERIA:
            Menu_DrawMoreTextArrow2x(g_MenuShopWindows[10].x - 22 + g_MenuShopCursorBlock[6].col * 67, g_MenuShopWindows[10].y + 17, 0.0f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[10].x + 20, g_MenuShopWindows[10].y + 13, &g_MenuShopTextTable[0x378], 7, 0.1f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[10], 0.1f);
            if (frameCounter & 2)
                Menu_DrawMoreTextArrow2x(g_MenuShopWindows[7].x - 32 + g_MenuShopCursorBlock[0].col * 50, g_MenuShopWindows[7].y + 17, 0.0f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[7].x + 17, g_MenuShopWindows[7].y + 13, &g_MenuShopTextTable[0x300], 7, 0.1f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[7], 0.1f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[8], 0.2f);
            Menu_DrawEncodedString2x(20, 13, (unsigned char *)g_MenuCaptions + 322 + g_MenuShopTextSet * 460, 7, 0.2f);
            break;
        case SHOP_MENU_MAIN_MENU:
            Menu_DrawEncodedString2x(20, 13, (unsigned char *)g_MenuCaptions + 184 + g_MenuShopTextSet * 460, 7, 0.2f);
            Menu_DrawMoreTextArrow2x(g_MenuShopWindows[7].x - 32 + g_MenuShopCursorBlock[0].col * 50, g_MenuShopWindows[7].y + 17, 0.0f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[7].x + 17, g_MenuShopWindows[7].y + 13, &g_MenuShopTextTable[0x300], 7, 0.1f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[7], 0.1f);
            break;
        case SHOP_MENU_SELL_MATERIA_LIST:
            v.owned = Savemap_CountMateriaInStock(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] & 255);
            v.equipped = Menu_ShopCountMateriaEquipped(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] & 255);
            Menu_DrawMoreTextArrow2x(363, g_MenuShopCursorBlock[3].row * 26 + 214, 0.0f);
            Menu_DrawEncodedString2x(20, 13, (unsigned char *)g_MenuCaptions + 322 + g_MenuShopTextSet * 460, 7, 0.0f);
            if (gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] != -1)
                Menu_DrawEncodedString2x(27, g_MenuShopWindows[12].y + 13, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_MATERIA, gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] & 255, 0), 7, 0.1f);
            g_MateriaDescribeModeFlag = 1;
            Kernel_ApplyMateriaToActor(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]);
            Menu_DrawShopMateriaDetailPanel2x(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop], frameCounter);
            Menu_FlushAndSetScissor2x(0, 197, 640, 277);
            v.rows = (g_MenuShopCursorBlock[3].scrollState != 0) + 10;
            for (v.materiaRow = 0; v.materiaRow < v.rows; v.materiaRow++) {
                if (gSavemap.materia[v.materiaRow + g_MenuShopCursorBlock[3].scrollTop] != -1)
                    Menu_DrawEncodedString2x(447, v.materiaRow * 26 + 210 + g_MenuShopCursorBlock[3].scrollAnim * 6, Kernel_LookupMateriaNameText(gSavemap.materia[v.materiaRow + g_MenuShopCursorBlock[3].scrollTop] & 255), 7, 0.1f);
            }
            g_MenuShopScrollBar.visibleRows = 10;
            g_MenuShopScrollBar.totalRows = 200;
            g_MenuShopScrollBar.scrollTop = (short)(g_MenuShopCursorBlock[3].scrollTop);
            g_MenuShopScrollBar.x = 618;
            g_MenuShopScrollBar.y = 197;
            g_MenuShopScrollBar.width = 17;
            g_MenuShopScrollBar.height = 277;
            Menu_DrawScrollBar2x(&g_MenuShopScrollBar.visibleRows, 0.3f);
            for (v.materiaRow = 0; v.materiaRow < v.rows; v.materiaRow++) {
                v.colour = Menu_GetMateriaTypeColorIndex(gSavemap.materia[v.materiaRow + g_MenuShopCursorBlock[3].scrollTop] & 255);
                if (gSavemap.materia[v.materiaRow + g_MenuShopCursorBlock[3].scrollTop] != -1)
                    Menu_DrawAtlasQuad2x(403, v.materiaRow * 26 + 210 + g_MenuShopCursorBlock[3].scrollAnim * 6, 128, 32, 16, 16, v.colour, 0, 0, 0.1f);
            }
            Menu_FlushAndResetScissor2x();
            Menu_DrawDecimalNumber2x(g_MenuShopWindows[6].x + 58, g_MenuShopWindows[6].y - 9, Menu_ShopGetMateriaSellValue(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]) + gSavemap.gil, 10, 7, 0.0f);
            Menu_DrawDecimalNumber2x(207, g_MenuShopWindows[6].y - 2, Menu_ShopGetMateriaBasePrice(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]), 10, 7, 0.0f);
            Menu_DrawDecimalNumber2x(207, g_MenuShopWindows[6].y - 28, Menu_ShopGetMateriaSellValue(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]), 10, 7, 0.0f);
            Menu_DrawDecimalNumber2x(g_MenuShopWindows[6].x + 58, g_MenuShopWindows[6].y + 24, gSavemap.gil, 10, 7, 0.0f);
            Menu_DrawDecimalNumber2x(58, g_MenuShopWindows[6].y + 24, v.owned, 10, 7, 0.0f);
            Menu_DrawDecimalNumber2x(230, g_MenuShopWindows[6].y + 24, v.equipped, 8, 7, 0.0f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[6].x + 30, g_MenuShopWindows[6].y + 19, &g_MenuShopTextTable[0x314], 5, 0.0f);
            Menu_DrawEncodedString2x(30, g_MenuShopWindows[6].y + 19, &g_MenuShopTextTable[0x328], 5, 0.0f);
            Menu_DrawEncodedString2x(188, g_MenuShopWindows[6].y + 19, &g_MenuShopTextTable[0x33c], 5, 0.0f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[6].x - 63, g_MenuShopWindows[6].y - 13, &g_MenuShopTextTable[0x38c], 5, 0.0f);
            Menu_DrawEncodedString2x(30, g_MenuShopWindows[6].y - 6, &g_MenuShopTextTable[0x3a0], 5, 0.0f);
            Menu_DrawEncodedString2x(30, g_MenuShopWindows[6].y - 32, &g_MenuShopTextTable[0x3b4], 5, 0.0f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[11], 0.0f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[12], 0.1f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[13], 0.2f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[14], 0.3f);
            break;
        case SHOP_MENU_BUY_QUANTITY:
            v.item = g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].id;
            g_MenuShopWindows[9].y = g_MenuShopWindows[2].y + 13 + g_MenuShopCursorBlock[1].row * 34;
            Menu_SetRectShorts((short *)&v.rect, g_MenuShopWindows[9].x - 400 + g_MenuShopWindows[9].width, g_MenuShopWindows[9].y - 6 + g_MenuShopWindows[9].height, 400, 103);
            Menu_DrawDecimalNumber2x(g_MenuShopWindows[9].x + 67, g_MenuShopWindows[9].y + 21, g_MenuShopTradeQuantity, 10, 7, 0.0f);
            Menu_DrawDecimalNumber2x(g_MenuShopWindows[9].x + 67, g_MenuShopWindows[9].y + 49, g_MenuShopPrices[v.item & 511] * g_MenuShopTradeQuantity, 10, 7, 0.0f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[9].x + 10, g_MenuShopWindows[9].y + 17, &g_MenuShopTextTable[0x364], 5, 0.0f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[9].x + 10, g_MenuShopWindows[9].y + 45, &g_MenuShopTextTable[0x350], 5, 0.0f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[9], 0.0f);
            if (v.item >= 128 && v.item < 256)
                v.equipType = MENU_SHOP_EQUIP_WEAPON;
            else if (v.item >= 256 && v.item < 288)
                v.equipType = MENU_SHOP_EQUIP_ARMOR;
            else
                v.equipType = MENU_SHOP_EQUIP_NONE;
            if (v.equipType != MENU_SHOP_EQUIP_NONE) {
                Menu_DrawEncodedString2x(v.rect.x + 27, v.rect.y + 19, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 40, 8), 5, 0.0f);
                Menu_DrawEncodedString2x(v.rect.x + 27, v.rect.y + 51, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 41, 8), 5, 0.0f);
                switch (v.equipType) {
                case MENU_SHOP_EQUIP_WEAPON:
                    Menu_DrawShopMateriaSlotLayout2x(v.rect.x + 153, v.rect.y + 19, g_KernelWeaponDataArray[v.item - 128].materiaSlotTable);
                    v.growth = g_KernelWeaponDataArray[v.item - 128].materiaGrowth[0];
                    break;
                case MENU_SHOP_EQUIP_ARMOR:
                    Menu_DrawShopMateriaSlotLayout2x(v.rect.x + 153, v.rect.y + 19, g_KernelArmorDataArray[v.item - 256].materiaSlotBytes);
                    v.growth = g_KernelArmorDataArray[v.item - 256].materiaSlotBytes[8];
                    break;
                }
                switch (v.growth) {
                case GROWTH_NONE:
                case GROWTH_NORMAL:
                case GROWTH_DOUBLE:
                case GROWTH_TRIPLE:
                    break;
                default:
                    v.growth = 4;
                    break;
                }
                Menu_DrawEncodedString2x(v.rect.x + 243 - Menu_MeasureEncodedString2x(&g_MenuShopTextTable[0x3c8] + (v.growth + 19) * 22) / 2, v.rect.y + 51, &g_MenuShopTextTable[0x3c8] + (v.growth + 19) * 22, 7, 0.0f);
                Menu_DrawWindowFrame2x(&v.rect, 0.01f);
            }
        case SHOP_MENU_BUY_LIST:
            v.owned = Menu_ShopGetSelectedEntryOwnedCount();
            v.equipped = Menu_ShopCountSelectedEntryEquipped();
            switch (g_MenuShopState) {
            case SHOP_MENU_BUY_LIST:
                Menu_DrawEncodedString2x(20, 13, (unsigned char *)g_MenuCaptions + 230 + g_MenuShopTextSet * 460, 7, 0.0f);
                break;
            case SHOP_MENU_BUY_QUANTITY:
                Menu_DrawEncodedString2x(20, 13, (unsigned char *)g_MenuCaptions + 276 + g_MenuShopTextSet * 460, 7, 0.0f);
                break;
            }
            Menu_DrawDecimalNumber2x(g_MenuShopWindows[6].x + 25, g_MenuShopWindows[6].y + 47, gSavemap.gil, 10, 7, 0.1f);
            Menu_DrawDecimalNumber2x(g_MenuShopWindows[6].x + 25, g_MenuShopWindows[6].y + 120, v.owned, 10, 7, 0.1f);
            Menu_DrawDecimalNumber2x(g_MenuShopWindows[6].x + 25, g_MenuShopWindows[6].y + 171, v.equipped, 10, 7, 0.1f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[6].x + 30, g_MenuShopWindows[6].y + 21, &g_MenuShopTextTable[0x314], 5, 0.1f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[6].x + 30, g_MenuShopWindows[6].y + 94, &g_MenuShopTextTable[0x328], 5, 0.1f);
            Menu_DrawEncodedString2x(g_MenuShopWindows[6].x + 30, g_MenuShopWindows[6].y + 146, &g_MenuShopTextTable[0x33c], 5, 0.1f);
            v.item = g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].id;
            switch (g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].kind) {
            case MENU_SHOP_ENTRY_ITEM:
                Menu_DrawEncodedString2x(27, g_MenuShopWindows[1].y + 13, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ITEM, v.item, 0), 7, 0.0f);
                break;
            case MENU_SHOP_ENTRY_MATERIA:
                Menu_DrawEncodedString2x(27, g_MenuShopWindows[1].y + 13, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_MATERIA, v.item & 255, 0), 7, 0.0f);
                break;
            }
            Menu_FlushAndSetScissor2x(g_MenuShopWindows[2].x, g_MenuShopWindows[2].y + 9, g_MenuShopWindows[2].width, g_MenuShopWindows[2].height - 15);
            v.rows = (g_MenuShopCursorBlock[1].scrollState != 0) + 5;
            for (v.i = 0; v.i < v.rows; v.i++) {
                if (v.i + g_MenuShopCursorBlock[1].scrollTop >= g_MenuShopRecords[g_MenuShopIndex].count)
                    break;
                v.y = g_MenuShopCursorBlock[1].scrollAnim * 9 + g_MenuShopWindows[2].y + 17 + v.i * 36;
                v.item = g_MenuShopRecords[g_MenuShopIndex].entries[(v.i) + g_MenuShopCursorBlock[1].scrollTop].id;
                switch (g_MenuShopRecords[g_MenuShopIndex].entries[(v.i) + g_MenuShopCursorBlock[1].scrollTop].kind) {
                case MENU_SHOP_ENTRY_ITEM:
                    Menu_DrawEncodedString2x(73, v.y, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ITEM, v.item, 8), 7, 0.1f);
                    Menu_DrawShopItemTypeIcon2x(43, v.y - 6, v.item, 0, 0.1f);
                    Menu_DrawDecimalNumber2x(260, v.y, g_MenuShopPrices[v.item & 511], 10, 7, 0.1f);
                    break;
                case MENU_SHOP_ENTRY_MATERIA:
                    Menu_DrawEncodedString2x(67, v.y, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_MATERIA, v.item & 255, 8), 7, 0.0f);
                    v.colour = Menu_GetMateriaTypeColorIndex(v.item & 255);
                    Menu_DrawAtlasQuad2x(43, v.y, 128, 32, 16, 16, v.colour, 0, 0, 0.1f);
                    Menu_DrawDecimalNumber2x(260, v.y, g_MenuShopPrices[(v.item & 255) + 0x180], 10, 7, 0.1f);
                    break;
                }
            }
            if (g_MenuShopRecords[g_MenuShopIndex].count > 5) {
                v.y = g_MenuShopRecords[g_MenuShopIndex].count > 5 ? 5 : g_MenuShopRecords[g_MenuShopIndex].count;
                g_MenuShopScrollBar.visibleRows = 5;
                g_MenuShopScrollBar.totalRows = g_MenuShopRecords[g_MenuShopIndex].count;
                g_MenuShopScrollBar.scrollTop = (short)(g_MenuShopCursorBlock[1].scrollTop);
                g_MenuShopScrollBar.x = g_MenuShopWindows[2].x - 28 + g_MenuShopWindows[2].width;
                g_MenuShopScrollBar.y = g_MenuShopWindows[2].y + 7;
                g_MenuShopScrollBar.width = 17;
                g_MenuShopScrollBar.height = g_MenuShopWindows[2].height - 13;
                Menu_DrawScrollBar2x(&g_MenuShopScrollBar.visibleRows, 0.1f);
            }
            Menu_FlushAndResetScissor2x();
            if (g_MenuShopState != SHOP_MENU_BUY_QUANTITY)
                Menu_DrawMoreTextArrow2x(0, g_MenuShopWindows[2].y + 24 + g_MenuShopCursorBlock[1].row * 36, 0.1f);
            else {
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow2x(0, g_MenuShopWindows[2].y + 24 + g_MenuShopCursorBlock[1].row * 36, 0.1f);
            }
            Menu_DrawShopEquipComparisonPanel2x(frameCounter);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[1], 0.0f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[3], 0.2f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[6], 0.1f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[2], 0.2f);
            break;
        case SHOP_MENU_SELL_QUANTITY:
            if (g_MenuShopCursorBlock[2].col == 0)
                v.slide = g_MenuShopQuantitySlide * 64 + 320;
            else
                v.slide = g_MenuShopQuantitySlide * -64;
            v.owned = gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2] >> 9;
            v.equipped = Menu_ShopCountGearEquipped(gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2] & 511);
            v.item = gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2] & 511;
            Menu_DrawEncodedString2x(20, 13, (unsigned char *)g_MenuCaptions + 368 + g_MenuShopTextSet * 460, 7, 0.01f);
            Menu_DrawEncodedString2x(v.slide + 30, 124, &g_MenuShopTextTable[0x364], 5, 0.01f);
            Menu_DrawEncodedString2x(v.slide + 30, 150, &g_MenuShopTextTable[0x350], 5, 0.01f);
            Menu_DrawEncodedString2x(v.slide + 30, 176, &g_MenuShopTextTable[0x38c], 5, 0.01f);
            Menu_DrawEncodedString2x(v.slide + 110, 285, &g_MenuShopTextTable[0x314], 5, 0.01f);
            Menu_DrawEncodedString2x(v.slide + 110, 358, &g_MenuShopTextTable[0x328], 5, 0.01f);
            Menu_DrawEncodedString2x(v.slide + 110, 409, &g_MenuShopTextTable[0x33c], 5, 0.01f);
            Menu_DrawDecimalNumber2x(v.slide + 138, 129, g_MenuShopTradeQuantity, 10, 7, 0.01f);
            Menu_DrawDecimalNumber2x(v.slide + 138, 154, ((unsigned int)g_MenuShopPrices[v.item & 511] >> 1) * g_MenuShopTradeQuantity, 10, 7, 0.01f);
            Menu_DrawDecimalNumber2x(v.slide + 138, 206, gSavemap.gil + ((unsigned int)g_MenuShopPrices[v.item & 511] >> 1) * g_MenuShopTradeQuantity, 10, 7, 0.01f);
            Menu_DrawDecimalNumber2x(v.slide + 138, 315, gSavemap.gil, 10, 7, 0.01f);
            Menu_DrawDecimalNumber2x(v.slide + 138, 388, v.owned, 10, 7, 0.01f);
            Menu_DrawDecimalNumber2x(v.slide + 138, 439, v.equipped, 10, 7, 0.01f);
            Menu_SetRectShorts((short *)&v.rect, v.slide, 96, 300, 384);
            Menu_DrawWindowFrame2x(&v.rect, 0.01f);
            if (g_MenuShopQuantitySlide != 0)
                g_MenuShopQuantitySlide--;
        case SHOP_MENU_SELL_ITEM_LIST:
            if (g_MenuShopState == SHOP_MENU_SELL_QUANTITY) {
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow2x(g_MenuShopCursorBlock[2].col * 277 + 5, g_MenuShopCursorBlock[2].row * 36 + 125, 0.0f);
            } else {
                Menu_DrawEncodedString2x(20, 13, (unsigned char *)g_MenuCaptions + 322 + g_MenuShopTextSet * 460, 7, 0.0f);
                Menu_DrawMoreTextArrow2x(g_MenuShopCursorBlock[2].col * 277 + 5, g_MenuShopCursorBlock[2].row * 36 + 125, 0.0f);
            }
            v.item = g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].scrollTop * 2 + g_MenuShopCursorBlock[2].row * 2;
            if (gSavemap.items[v.item] != 65535)
                Menu_DrawEncodedString2x(27, 64, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ITEM, gSavemap.items[v.item] & 511, 0), 7, 0.1f);
            g_MenuShopScrollBar.visibleRows = 10;
            g_MenuShopScrollBar.totalRows = 160;
            g_MenuShopScrollBar.scrollTop = (short)(g_MenuShopCursorBlock[2].scrollTop);
            g_MenuShopScrollBar.x = 618;
            g_MenuShopScrollBar.y = 103;
            g_MenuShopScrollBar.width = 17;
            g_MenuShopScrollBar.height = 371;
            Menu_DrawScrollBar2x(&g_MenuShopScrollBar.visibleRows, 0.1f);
            Menu_FlushAndSetScissor2x(0, 103, 640, 371);
            v.rows = (g_MenuShopCursorBlock[2].scrollState != 0) + 10;
            for (v.row = 0; v.row < v.rows; v.row++) {
                v.slide = g_MenuShopCursorBlock[2].scrollTop * 2 + v.row * 2;
                for (v.column = 0; v.column < 2; v.column++) {
                    if (gSavemap.items[v.slide + v.column] != 65535) {
                        v.item = gSavemap.items[v.slide + v.column] & 511;
                        v.restrictions = Kernel_GetEquipRestrictions(v.item);
                        v.colour = (v.restrictions & 1) ? 0 : 7;
                        v.text = (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ITEM, v.item, 8);
                        Menu_DrawEncodedString2x(v.column * 293 + 73, v.row * 36 + 124 + g_MenuShopCursorBlock[2].scrollAnim * 9, v.text, (unsigned char)v.colour, 0.1f);
                    }
                }
            }
            for (v.row = 0; v.row < v.rows; v.row++) {
                v.slide = g_MenuShopCursorBlock[2].scrollTop * 2 + v.row * 2;
                for (v.column = 0; v.column < 2; v.column++) {
                    if (gSavemap.items[v.slide + v.column] != 65535) {
                        v.item = gSavemap.items[v.slide + v.column] & 511;
                        v.quantity = gSavemap.items[v.slide + v.column] >> 9;
                        v.restrictions = Kernel_GetEquipRestrictions(v.item);
                        v.colour = (v.restrictions & 1) ? 0 : 7;
                        Menu_DrawShopItemTypeIcon2x(v.column * 293 + 43, v.row * 36 + 116 + g_MenuShopCursorBlock[2].scrollAnim * 9, v.item, 0, 0.101f);
                        DrawIconGlyph16_2x(v.column * 293 + 242, v.row * 36 + 129 + g_MenuShopCursorBlock[2].scrollAnim * 9, 213, (unsigned char)v.colour, 0.101f);
                        Menu_DrawDecimalNumber2x(v.column * 294 + 244, v.row * 36 + 127 + g_MenuShopCursorBlock[2].scrollAnim * 9, v.quantity, 3, (unsigned char)v.colour, 0.2f);
                    }
                }
            }
            Menu_FlushAndResetScissor2x();
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[1], 0.1f);
            Menu_DrawWindowFrame2x(&g_MenuShopWindows[8], 0.2f);
            break;
        }
        Menu_DrawWindowFrame2x(&g_MenuShopWindows[0], 0.2f);
    } else {
        Menu_DrawShopTitle1x();
        switch (g_MenuShopState) {
        case SHOP_MENU_SELL_ITEM_OR_MATERIA:
            Menu_DrawMoreTextArrow1x(g_MenuShopWindows[10].x - 11 + g_MenuShopCursorBlock[6].col * 33, g_MenuShopWindows[10].y + 9, 0.0f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[10].x + 10, g_MenuShopWindows[10].y + 7, &g_MenuShopTextTable[0x378], 7, 0.1f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[10], 0.1f);
            if (frameCounter & 2)
                Menu_DrawMoreTextArrow1x(g_MenuShopWindows[7].x - 16 + g_MenuShopCursorBlock[0].col * 25, g_MenuShopWindows[7].y + 9, 0.0f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[7].x + 9, g_MenuShopWindows[7].y + 7, &g_MenuShopTextTable[0x300], 7, 0.1f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[7], 0.1f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[8], 0.2f);
            Menu_DrawEncodedString1x(10, 7, (unsigned char *)g_MenuCaptions + 322 + g_MenuShopTextSet * 460, 7, 0.2f);
            break;
        case SHOP_MENU_MAIN_MENU:
            Menu_DrawEncodedString1x(10, 7, (unsigned char *)g_MenuCaptions + 184 + g_MenuShopTextSet * 460, 7, 0.2f);
            Menu_DrawMoreTextArrow1x(g_MenuShopWindows[7].x - 16 + g_MenuShopCursorBlock[0].col * 25, g_MenuShopWindows[7].y + 9, 0.0f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[7].x + 9, g_MenuShopWindows[7].y + 7, &g_MenuShopTextTable[0x300], 7, 0.1f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[7], 0.1f);
            break;
        case SHOP_MENU_SELL_MATERIA_LIST:
            v.owned = Savemap_CountMateriaInStock(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] & 255);
            v.equipped = Menu_ShopCountMateriaEquipped(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] & 255);
            Menu_DrawMoreTextArrow1x(182, g_MenuShopCursorBlock[3].row * 13 + 107, 0.0f);
            Menu_DrawEncodedString1x(10, 7, (unsigned char *)g_MenuCaptions + 322 + g_MenuShopTextSet * 460, 7, 0.0f);
            if (gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] != -1)
                Menu_DrawEncodedString1x(14, g_MenuShopWindows[12].y + 7, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_MATERIA, gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] & 255, 0), 7, 0.1f);
            g_MateriaDescribeModeFlag = 1;
            Kernel_ApplyMateriaToActor(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]);
            Menu_DrawShopMateriaDetailPanel1x(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop], frameCounter);
            Menu_FlushAndSetScissor1x(0, 99, 320, 139);
            v.rows = (g_MenuShopCursorBlock[3].scrollState != 0) + 10;
            for (v.materiaRow = 0; v.materiaRow < v.rows; v.materiaRow++) {
                if (gSavemap.materia[v.materiaRow + g_MenuShopCursorBlock[3].scrollTop] != -1)
                    Menu_DrawEncodedString1x(224, v.materiaRow * 13 + 105 + g_MenuShopCursorBlock[3].scrollAnim * 3, Kernel_LookupMateriaNameText(gSavemap.materia[v.materiaRow + g_MenuShopCursorBlock[3].scrollTop] & 255), 7, 0.1f);
            }
            g_MenuShopScrollBar.visibleRows = 10;
            g_MenuShopScrollBar.totalRows = 200;
            g_MenuShopScrollBar.scrollTop = (short)(g_MenuShopCursorBlock[3].scrollTop);
            g_MenuShopScrollBar.x = 309;
            g_MenuShopScrollBar.y = 99;
            g_MenuShopScrollBar.width = 9;
            g_MenuShopScrollBar.height = 139;
            Menu_DrawScrollBar1x(&g_MenuShopScrollBar.visibleRows, 0.3f);
            for (v.materiaRow = 0; v.materiaRow < v.rows; v.materiaRow++) {
                v.colour = Menu_GetMateriaTypeColorIndex(gSavemap.materia[v.materiaRow + g_MenuShopCursorBlock[3].scrollTop] & 255);
                if (gSavemap.materia[v.materiaRow + g_MenuShopCursorBlock[3].scrollTop] != -1)
                    Menu_DrawAtlasQuad1x(202, v.materiaRow * 13 + 105 + g_MenuShopCursorBlock[3].scrollAnim * 3, 128, 32, 16, 16, v.colour, 0, 0, 0.1f);
            }
            Menu_FlushAndResetScissor1x();
            Menu_DrawDecimalNumber1x(g_MenuShopWindows[6].x + 29, g_MenuShopWindows[6].y - 5, Menu_ShopGetMateriaSellValue(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]) + gSavemap.gil, 10, 7, 0.0f);
            Menu_DrawDecimalNumber1x(104, g_MenuShopWindows[6].y - 1, Menu_ShopGetMateriaBasePrice(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]), 10, 7, 0.0f);
            Menu_DrawDecimalNumber1x(104, g_MenuShopWindows[6].y - 14, Menu_ShopGetMateriaSellValue(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]), 10, 7, 0.0f);
            Menu_DrawDecimalNumber1x(g_MenuShopWindows[6].x + 29, g_MenuShopWindows[6].y + 12, gSavemap.gil, 10, 7, 0.0f);
            Menu_DrawDecimalNumber1x(29, g_MenuShopWindows[6].y + 12, v.owned, 10, 7, 0.0f);
            Menu_DrawDecimalNumber1x(115, g_MenuShopWindows[6].y + 12, v.equipped, 8, 7, 0.0f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[6].x + 15, g_MenuShopWindows[6].y + 10, &g_MenuShopTextTable[0x314], 5, 0.0f);
            Menu_DrawEncodedString1x(15, g_MenuShopWindows[6].y + 10, &g_MenuShopTextTable[0x328], 5, 0.0f);
            Menu_DrawEncodedString1x(94, g_MenuShopWindows[6].y + 10, &g_MenuShopTextTable[0x33c], 5, 0.0f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[6].x - 32, g_MenuShopWindows[6].y - 7, &g_MenuShopTextTable[0x38c], 5, 0.0f);
            Menu_DrawEncodedString1x(15, g_MenuShopWindows[6].y - 3, &g_MenuShopTextTable[0x3a0], 5, 0.0f);
            Menu_DrawEncodedString1x(15, g_MenuShopWindows[6].y - 16, &g_MenuShopTextTable[0x3b4], 5, 0.0f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[11], 0.0f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[12], 0.1f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[13], 0.2f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[14], 0.3f);
            break;
        case SHOP_MENU_BUY_QUANTITY:
            v.item = g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].id;
            g_MenuShopWindows[9].y = g_MenuShopWindows[2].y + 7 + g_MenuShopCursorBlock[1].row * 17;
            Menu_SetRectShorts((short *)&v.rect, g_MenuShopWindows[9].x - 200 + g_MenuShopWindows[9].width, g_MenuShopWindows[9].y - 3 + g_MenuShopWindows[9].height, 200, 52);
            Menu_DrawDecimalNumber1x(g_MenuShopWindows[9].x + 34, g_MenuShopWindows[9].y + 11, g_MenuShopTradeQuantity, 10, 7, 0.0f);
            Menu_DrawDecimalNumber1x(g_MenuShopWindows[9].x + 34, g_MenuShopWindows[9].y + 25, g_MenuShopPrices[v.item & 511] * g_MenuShopTradeQuantity, 10, 7, 0.0f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[9].x + 5, g_MenuShopWindows[9].y + 9, &g_MenuShopTextTable[0x364], 5, 0.0f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[9].x + 5, g_MenuShopWindows[9].y + 23, &g_MenuShopTextTable[0x350], 5, 0.0f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[9], 0.0f);
            if (v.item >= 128 && v.item < 256)
                v.equipType = MENU_SHOP_EQUIP_WEAPON;
            else if (v.item >= 256 && v.item < 288)
                v.equipType = MENU_SHOP_EQUIP_ARMOR;
            else
                v.equipType = MENU_SHOP_EQUIP_NONE;
            if (v.equipType != MENU_SHOP_EQUIP_NONE) {
                Menu_DrawEncodedString1x(v.rect.x + 14, v.rect.y + 10, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 40, 8), 5, 0.0f);
                Menu_DrawEncodedString1x(v.rect.x + 14, v.rect.y + 26, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 41, 8), 5, 0.0f);
                switch (v.equipType) {
                case MENU_SHOP_EQUIP_WEAPON:
                    Menu_DrawShopMateriaSlotLayout1x(v.rect.x + 77, v.rect.y + 10, g_KernelWeaponDataArray[v.item - 128].materiaSlotTable);
                    v.growth = g_KernelWeaponDataArray[v.item - 128].materiaGrowth[0];
                    break;
                case MENU_SHOP_EQUIP_ARMOR:
                    Menu_DrawShopMateriaSlotLayout1x(v.rect.x + 77, v.rect.y + 10, g_KernelArmorDataArray[v.item - 256].materiaSlotBytes);
                    v.growth = g_KernelArmorDataArray[v.item - 256].materiaSlotBytes[8];
                    break;
                }
                switch (v.growth) {
                case GROWTH_NONE:
                case GROWTH_NORMAL:
                case GROWTH_DOUBLE:
                case GROWTH_TRIPLE:
                    break;
                default:
                    v.growth = 4;
                    break;
                }
                Menu_DrawEncodedString1x(v.rect.x + 122 - Menu_MeasureEncodedString1x(&g_MenuShopTextTable[0x3c8] + (v.growth + 19) * 22) / 2, v.rect.y + 26, &g_MenuShopTextTable[0x3c8] + (v.growth + 19) * 22, 7, 0.0f);
                Menu_DrawWindowFrame1x(&v.rect, 0.01f);
            }
        case SHOP_MENU_BUY_LIST:
            v.owned = Menu_ShopGetSelectedEntryOwnedCount();
            v.equipped = Menu_ShopCountSelectedEntryEquipped();
            switch (g_MenuShopState) {
            case SHOP_MENU_BUY_LIST:
                Menu_DrawEncodedString1x(10, 7, (unsigned char *)g_MenuCaptions + 230 + g_MenuShopTextSet * 460, 7, 0.0f);
                break;
            case SHOP_MENU_BUY_QUANTITY:
                Menu_DrawEncodedString1x(10, 7, (unsigned char *)g_MenuCaptions + 276 + g_MenuShopTextSet * 460, 7, 0.0f);
                break;
            }
            Menu_DrawDecimalNumber1x(g_MenuShopWindows[6].x + 13, g_MenuShopWindows[6].y + 24, gSavemap.gil, 10, 7, 0.1f);
            Menu_DrawDecimalNumber1x(g_MenuShopWindows[6].x + 13, g_MenuShopWindows[6].y + 60, v.owned, 10, 7, 0.1f);
            Menu_DrawDecimalNumber1x(g_MenuShopWindows[6].x + 13, g_MenuShopWindows[6].y + 86, v.equipped, 10, 7, 0.1f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[6].x + 15, g_MenuShopWindows[6].y + 11, &g_MenuShopTextTable[0x314], 5, 0.1f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[6].x + 15, g_MenuShopWindows[6].y + 47, &g_MenuShopTextTable[0x328], 5, 0.1f);
            Menu_DrawEncodedString1x(g_MenuShopWindows[6].x + 15, g_MenuShopWindows[6].y + 73, &g_MenuShopTextTable[0x33c], 5, 0.1f);
            v.item = g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].id;
            switch (g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].kind) {
            case MENU_SHOP_ENTRY_ITEM:
                Menu_DrawEncodedString1x(14, g_MenuShopWindows[1].y + 7, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ITEM, v.item, 0), 7, 0.0f);
                break;
            case MENU_SHOP_ENTRY_MATERIA:
                Menu_DrawEncodedString1x(14, g_MenuShopWindows[1].y + 7, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_MATERIA, v.item & 255, 0), 7, 0.0f);
                break;
            }
            Menu_FlushAndSetScissor1x(g_MenuShopWindows[2].x, g_MenuShopWindows[2].y + 5, g_MenuShopWindows[2].width, g_MenuShopWindows[2].height - 8);
            v.rows = (g_MenuShopCursorBlock[1].scrollState != 0) + 5;
            for (v.i = 0; v.i < v.rows; v.i++) {
                if (v.i + g_MenuShopCursorBlock[1].scrollTop >= g_MenuShopRecords[g_MenuShopIndex].count)
                    break;
                v.y = g_MenuShopCursorBlock[1].scrollAnim * 5 + g_MenuShopWindows[2].y + 9 + v.i * 18;
                v.item = g_MenuShopRecords[g_MenuShopIndex].entries[(v.i) + g_MenuShopCursorBlock[1].scrollTop].id;
                switch (g_MenuShopRecords[g_MenuShopIndex].entries[(v.i) + g_MenuShopCursorBlock[1].scrollTop].kind) {
                case MENU_SHOP_ENTRY_ITEM:
                    Menu_DrawEncodedString1x(37, v.y, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ITEM, v.item, 8), 7, 0.1f);
                    Menu_DrawShopItemTypeIcon1x(22, v.y - 3, v.item, 0, 0.1f);
                    Menu_DrawDecimalNumber1x(130, v.y, g_MenuShopPrices[v.item & 511], 10, 7, 0.1f);
                    break;
                case MENU_SHOP_ENTRY_MATERIA:
                    Menu_DrawEncodedString1x(34, v.y, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_MATERIA, v.item & 255, 8), 7, 0.0f);
                    v.colour = Menu_GetMateriaTypeColorIndex(v.item & 255);
                    Menu_DrawAtlasQuad1x(22, v.y, 128, 32, 16, 16, v.colour, 0, 0, 0.1f);
                    Menu_DrawDecimalNumber1x(130, v.y, g_MenuShopPrices[(v.item & 255) + 0x180], 10, 7, 0.1f);
                    break;
                }
            }
            if (g_MenuShopRecords[g_MenuShopIndex].count > 5) {
                v.y = g_MenuShopRecords[g_MenuShopIndex].count > 5 ? 5 : g_MenuShopRecords[g_MenuShopIndex].count;
                g_MenuShopScrollBar.visibleRows = 5;
                g_MenuShopScrollBar.totalRows = g_MenuShopRecords[g_MenuShopIndex].count;
                g_MenuShopScrollBar.scrollTop = (short)(g_MenuShopCursorBlock[1].scrollTop);
                g_MenuShopScrollBar.x = g_MenuShopWindows[2].x - 14 + g_MenuShopWindows[2].width;
                g_MenuShopScrollBar.y = g_MenuShopWindows[2].y + 4;
                g_MenuShopScrollBar.width = 9;
                g_MenuShopScrollBar.height = g_MenuShopWindows[2].height - 7;
                Menu_DrawScrollBar1x(&g_MenuShopScrollBar.visibleRows, 0.1f);
            }
            Menu_FlushAndResetScissor1x();
            if (g_MenuShopState != SHOP_MENU_BUY_QUANTITY)
                Menu_DrawMoreTextArrow1x(0, g_MenuShopWindows[2].y + 12 + g_MenuShopCursorBlock[1].row * 18, 0.1f);
            else {
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow1x(0, g_MenuShopWindows[2].y + 12 + g_MenuShopCursorBlock[1].row * 18, 0.1f);
            }
            Menu_DrawShopEquipComparisonPanel1x(frameCounter);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[1], 0.0f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[3], 0.2f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[6], 0.1f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[2], 0.2f);
            break;
        case SHOP_MENU_SELL_QUANTITY:
            if (g_MenuShopCursorBlock[2].col == 0)
                v.slide = g_MenuShopQuantitySlide * 32 + 160;
            else
                v.slide = g_MenuShopQuantitySlide * -32;
            v.owned = gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2] >> 9;
            v.equipped = Menu_ShopCountGearEquipped(gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2] & 511);
            v.item = gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2] & 511;
            Menu_DrawEncodedString1x(10, 7, (unsigned char *)g_MenuCaptions + 368 + g_MenuShopTextSet * 460, 7, 0.01f);
            Menu_DrawEncodedString1x(v.slide + 15, 62, &g_MenuShopTextTable[0x364], 5, 0.01f);
            Menu_DrawEncodedString1x(v.slide + 15, 75, &g_MenuShopTextTable[0x350], 5, 0.01f);
            Menu_DrawEncodedString1x(v.slide + 15, 88, &g_MenuShopTextTable[0x38c], 5, 0.01f);
            Menu_DrawEncodedString1x(v.slide + 55, 143, &g_MenuShopTextTable[0x314], 5, 0.01f);
            Menu_DrawEncodedString1x(v.slide + 55, 179, &g_MenuShopTextTable[0x328], 5, 0.01f);
            Menu_DrawEncodedString1x(v.slide + 55, 203, &g_MenuShopTextTable[0x33c], 5, 0.01f);
            Menu_DrawDecimalNumber1x(v.slide + 69, 65, g_MenuShopTradeQuantity, 10, 7, 0.01f);
            Menu_DrawDecimalNumber1x(v.slide + 69, 77, ((unsigned int)g_MenuShopPrices[v.item & 511] >> 1) * g_MenuShopTradeQuantity, 10, 7, 0.01f);
            Menu_DrawDecimalNumber1x(v.slide + 69, 103, gSavemap.gil + ((unsigned int)g_MenuShopPrices[v.item & 511] >> 1) * g_MenuShopTradeQuantity, 10, 7, 0.01f);
            Menu_DrawDecimalNumber1x(v.slide + 69, 158, gSavemap.gil, 10, 7, 0.01f);
            Menu_DrawDecimalNumber1x(v.slide + 69, 194, v.owned, 10, 7, 0.01f);
            Menu_DrawDecimalNumber1x(v.slide + 69, 220, v.equipped, 10, 7, 0.01f);
            Menu_SetRectShorts((short *)&v.rect, v.slide, 48, 150, 192);
            Menu_DrawWindowFrame1x(&v.rect, 0.01f);
            if (g_MenuShopQuantitySlide != 0)
                g_MenuShopQuantitySlide--;
        case SHOP_MENU_SELL_ITEM_LIST:
            if (g_MenuShopState == SHOP_MENU_SELL_QUANTITY) {
                if (frameCounter & 2)
                    Menu_DrawMoreTextArrow1x(g_MenuShopCursorBlock[2].col * 139 + 3, g_MenuShopCursorBlock[2].row * 18 + 63, 0.0f);
            } else {
                Menu_DrawEncodedString1x(10, 7, (unsigned char *)g_MenuCaptions + 322 + g_MenuShopTextSet * 460, 7, 0.0f);
                Menu_DrawMoreTextArrow1x(g_MenuShopCursorBlock[2].col * 139 + 3, g_MenuShopCursorBlock[2].row * 18 + 63, 0.0f);
            }
            v.item = g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].scrollTop * 2 + g_MenuShopCursorBlock[2].row * 2;
            if (gSavemap.items[v.item] != 65535)
                Menu_DrawEncodedString1x(14, 32, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ITEM, gSavemap.items[v.item] & 511, 0), 7, 0.1f);
            g_MenuShopScrollBar.visibleRows = 10;
            g_MenuShopScrollBar.totalRows = 160;
            g_MenuShopScrollBar.scrollTop = (short)(g_MenuShopCursorBlock[2].scrollTop);
            g_MenuShopScrollBar.x = 309;
            g_MenuShopScrollBar.y = 52;
            g_MenuShopScrollBar.width = 9;
            g_MenuShopScrollBar.height = 185;
            Menu_DrawScrollBar1x(&g_MenuShopScrollBar.visibleRows, 0.1f);
            Menu_FlushAndSetScissor1x(0, 52, 320, 185);
            v.rows = (g_MenuShopCursorBlock[2].scrollState != 0) + 10;
            for (v.row = 0; v.row < v.rows; v.row++) {
                v.slide = g_MenuShopCursorBlock[2].scrollTop * 2 + v.row * 2;
                for (v.column = 0; v.column < 2; v.column++) {
                    if (gSavemap.items[v.slide + v.column] != 65535) {
                        v.item = gSavemap.items[v.slide + v.column] & 511;
                        v.restrictions = Kernel_GetEquipRestrictions(v.item);
                        v.colour = (v.restrictions & 1) ? 0 : 7;
                        v.text = (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ITEM, v.item, 8);
                        Menu_DrawEncodedString1x(v.column * 146 + 37, v.row * 18 + 62 + g_MenuShopCursorBlock[2].scrollAnim * 5, v.text, (unsigned char)v.colour, 0.1f);
                    }
                }
            }
            for (v.row = 0; v.row < v.rows; v.row++) {
                v.slide = g_MenuShopCursorBlock[2].scrollTop * 2 + v.row * 2;
                for (v.column = 0; v.column < 2; v.column++) {
                    if (gSavemap.items[v.slide + v.column] != 65535) {
                        v.item = gSavemap.items[v.slide + v.column] & 511;
                        v.quantity = gSavemap.items[v.slide + v.column] >> 9;
                        v.restrictions = Kernel_GetEquipRestrictions(v.item);
                        v.colour = (v.restrictions & 1) ? 0 : 7;
                        Menu_DrawShopItemTypeIcon1x(v.column * 146 + 21, v.row * 18 + 59 + g_MenuShopCursorBlock[2].scrollAnim * 5, v.item, 0, 0.101f);
                        DrawIconGlyph16_1x(v.column * 146 + 122, v.row * 18 + 65 + g_MenuShopCursorBlock[2].scrollAnim * 5, 213, (unsigned char)v.colour, 0.101f);
                        Menu_DrawDecimalNumber1x(v.column * 147 + 126, v.row * 18 + 64 + g_MenuShopCursorBlock[2].scrollAnim * 5, v.quantity, 3, (unsigned char)v.colour, 0.2f);
                    }
                }
            }
            Menu_FlushAndResetScissor1x();
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[1], 0.1f);
            Menu_DrawWindowFrame1x(&g_MenuShopWindows[8], 0.2f);
            break;
        }
        Menu_DrawWindowFrame1x(&g_MenuShopWindows[0], 0.2f);
    }
    if (g_MenuShopPhase == MENU_SHOP_FADE_ACTIVE) {
        MenuCursor_Update(&g_MenuShopCursorBlock[g_MenuShopState]);
        switch (g_MenuShopState) {
        case SHOP_MENU_MAIN_MENU:
            if (Input_GetPressed(INPUT_CIRCLE)) {
                switch (g_MenuShopCursorBlock[0].col) {
                case MENU_SHOP_COMMAND_BUY:
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    v.y = g_MenuShopRecords[g_MenuShopIndex].count > 5 ? 5 : g_MenuShopRecords[g_MenuShopIndex].count;
                    MenuCursor_Init(&g_MenuShopCursorBlock[1], 0, 0, 1, v.y, 0, 0, 1, g_MenuShopRecords[g_MenuShopIndex].count, 0, 0, 0, 0, 0, 1);
                    g_MenuShopState = SHOP_MENU_BUY_LIST;
                    g_MenuFrameClearFlag = 0;
                    break;
                case MENU_SHOP_COMMAND_SELL:
                    MenuCursor_Init(&g_MenuShopCursorBlock[6], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 1);
                    g_MenuShopState = SHOP_MENU_SELL_ITEM_OR_MATERIA;
                    g_MenuFrameClearFlag = 0;
                    break;
                case MENU_SHOP_COMMAND_EXIT:
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    g_MenuShopPhase = MENU_SHOP_FADE_OUT;
                    Menu_SetRequestedScreen(0);
                    break;
                }
            } else if (Input_GetPressed(INPUT_CROSS)) {
                g_MenuShopPhase = MENU_SHOP_FADE_OUT;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
                Menu_SetRequestedScreen(0);
            }
            break;
        case SHOP_MENU_BUY_LIST:
            if (Input_GetPressed(INPUT_CIRCLE)) {
                v.item = g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].id;
                switch (g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].kind) {
                case MENU_SHOP_ENTRY_ITEM:
                    if ((unsigned int)g_MenuShopPrices[v.item] <= (unsigned int)gSavemap.gil && Menu_ShopGetMaxPurchasableQuantity() > 0) {
                        SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                        g_MenuShopState = SHOP_MENU_BUY_QUANTITY;
                        g_MenuShopTradeQuantity = 1;
                    } else
                        SfxPreloadAndPlayOnChannel5(SFX_MENU_INVALID);
                    break;
                case MENU_SHOP_ENTRY_MATERIA:
                    v.item &= 255;
                    if ((unsigned int)g_MenuShopPrices[v.item + 0x180] <= (unsigned int)gSavemap.gil) {
                        if (Menu_ShopHasFreeMateriaStockSlot()) {
                            Savemap_AddMateria(v.item);
                            gSavemap.gil -= g_MenuShopPrices[v.item + 0x180];
                            SfxPreloadAndPlayOnChannel5(SFX_MENU_SHOP_TRADE);
                        } else
                            SfxPreloadAndPlayOnChannel5(SFX_MENU_INVALID);
                    } else
                        SfxPreloadAndPlayOnChannel5(SFX_MENU_INVALID);
                    break;
                }
            } else if (Input_GetPressed(INPUT_CROSS)) {
                g_MenuShopState = SHOP_MENU_MAIN_MENU;
                g_MenuFrameClearFlag = 1;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
            }
            break;
        case SHOP_MENU_SELL_ITEM_LIST:
            if (Input_GetPressed(INPUT_CIRCLE)) {
                v.item = gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2];
                if (v.item != 65535 && !(Kernel_GetEquipRestrictions(v.item & 511) & 1)) {
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                    g_MenuShopQuantitySlide = 10;
                    g_MenuShopTradeQuantity = 1;
                    g_MenuShopState = SHOP_MENU_SELL_QUANTITY;
                } else
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_INVALID);
            } else if (Input_GetPressed(INPUT_CROSS)) {
                g_MenuShopState = SHOP_MENU_SELL_ITEM_OR_MATERIA;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
            }
            break;
        case SHOP_MENU_SELL_MATERIA_LIST:
            if (g_MenuShopCursorBlock[3].scrollState == 0) {
                if (Input_GetPressed(INPUT_CIRCLE)) {
                    if (gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] != -1) {
                        SfxPreloadAndPlayOnChannel5(SFX_MENU_SHOP_TRADE);
                        gSavemap.gil += Menu_ShopGetMateriaSellValue(gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop]);
                        gSavemap.materia[g_MenuShopCursorBlock[3].row + g_MenuShopCursorBlock[3].scrollTop] = -1;
                    } else
                        SfxPreloadAndPlayOnChannel5(SFX_MENU_INVALID);
                } else if (Input_GetPressed(INPUT_CROSS)) {
                    g_MenuShopState = SHOP_MENU_SELL_ITEM_OR_MATERIA;
                    Menu_SetFrameClearFlag(0);
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
                }
            }
            break;
        case SHOP_MENU_BUY_QUANTITY:
            v.item = g_MenuShopRecords[g_MenuShopIndex].entries[(g_MenuShopCursorBlock[1].row) + g_MenuShopCursorBlock[1].scrollTop].id;
            if (Input_GetPressed(INPUT_CIRCLE)) {
                Savemap_SpendGil(g_MenuShopPrices[v.item] * g_MenuShopTradeQuantity);
                SfxPreloadAndPlayOnChannel5(SFX_MENU_SHOP_TRADE);
                Savemap_AddItem(v.item | g_MenuShopTradeQuantity << 9);
                g_MenuShopState = SHOP_MENU_BUY_LIST;
            } else if (MenuCursor_ReadRepeat(INPUT_RIGHT, MOUSE_DIR_RIGHT) && g_MenuShopTradeQuantity < Menu_ShopGetMaxPurchasableQuantity()) {
                if ((unsigned int)(g_MenuShopPrices[v.item] * (g_MenuShopTradeQuantity + 1)) <= (unsigned int)gSavemap.gil)
                    g_MenuShopTradeQuantity++;
            } else if (MenuCursor_ReadRepeat(INPUT_UP, MOUSE_DIR_UP) && g_MenuShopTradeQuantity + 10 < Menu_ShopGetMaxPurchasableQuantity()) {
                if ((unsigned int)(g_MenuShopPrices[v.item] * (g_MenuShopTradeQuantity + 10)) <= (unsigned int)gSavemap.gil)
                    g_MenuShopTradeQuantity += 10;
            } else if (MenuCursor_ReadRepeat(INPUT_LEFT, MOUSE_DIR_LEFT)) {
                g_MenuShopTradeQuantity--;
                if (g_MenuShopTradeQuantity < 1)
                    g_MenuShopTradeQuantity = 1;
            } else if (MenuCursor_ReadRepeat(INPUT_DOWN, MOUSE_DIR_DOWN)) {
                g_MenuShopTradeQuantity -= 10;
                if (g_MenuShopTradeQuantity < 1)
                    g_MenuShopTradeQuantity = 1;
            } else if (Input_GetPressed(INPUT_CROSS)) {
                g_MenuShopState = SHOP_MENU_BUY_LIST;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
            }
            break;
        case SHOP_MENU_SELL_QUANTITY:
            if (g_MenuShopQuantitySlide == 0) {
                v.quantity = gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2] >> 9;
                v.item = gSavemap.items[g_MenuShopCursorBlock[2].col + g_MenuShopCursorBlock[2].row * 2 + g_MenuShopCursorBlock[2].scrollTop * 2] & 511;
                if (Input_GetPressed(INPUT_CIRCLE)) {
                    Savemap_RemoveItem(v.item | g_MenuShopTradeQuantity << 9);
                    Savemap_AddGil(((unsigned int)g_MenuShopPrices[v.item] >> 1) * g_MenuShopTradeQuantity);
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_SHOP_TRADE);
                    g_MenuShopState = SHOP_MENU_SELL_ITEM_LIST;
                } else if (Input_GetPressed(INPUT_CROSS)) {
                    g_MenuShopState = SHOP_MENU_SELL_ITEM_LIST;
                    SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
                } else if (MenuCursor_ReadRepeat(INPUT_RIGHT, MOUSE_DIR_RIGHT) && g_MenuShopTradeQuantity < v.quantity) {
                    g_MenuShopTradeQuantity++;
                } else if (MenuCursor_ReadRepeat(INPUT_UP, MOUSE_DIR_UP) && g_MenuShopTradeQuantity + 10 < v.quantity) {
                    g_MenuShopTradeQuantity += 10;
                } else if (MenuCursor_ReadRepeat(INPUT_LEFT, MOUSE_DIR_LEFT)) {
                    g_MenuShopTradeQuantity--;
                    if (g_MenuShopTradeQuantity < 1)
                        g_MenuShopTradeQuantity = 1;
                } else if (MenuCursor_ReadRepeat(INPUT_DOWN, MOUSE_DIR_DOWN)) {
                    g_MenuShopTradeQuantity -= 10;
                    if (g_MenuShopTradeQuantity < 1)
                        g_MenuShopTradeQuantity = 1;
                }
            }
            break;
        case SHOP_MENU_SELL_ITEM_OR_MATERIA:
            if (Input_GetPressed(INPUT_CIRCLE)) {
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CURSOR);
                if (g_MenuShopCursorBlock[6].col != 0) {
                    MenuCursor_Init(&g_MenuShopCursorBlock[3], 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 1);
                    g_MenuShopState = SHOP_MENU_SELL_MATERIA_LIST;
                } else
                    g_MenuShopState = SHOP_MENU_SELL_ITEM_LIST;
            } else if (Input_GetPressed(INPUT_CROSS)) {
                g_MenuShopState = SHOP_MENU_MAIN_MENU;
                SfxPreloadAndPlayOnChannel5(SFX_MENU_CANCEL);
                g_MenuFrameClearFlag = 1;
            }
            break;
        }
    }
    return 0;
}

/*
 * Draws item category icon glyph on shop screen in 2x mode.
 */
// FUNCTION: FF7 0x0071e1e7
void __cdecl Menu_DrawShopItemTypeIcon2x(int x, int y, int itemId, int unused, float z)
{
    int item;
    int su;
    int sv;
    int kind;

    if (itemId < 0x80) {
        kind = 0;
    } else if (itemId < 0x100) {
        item = itemId - 0x80;
        if (item < 16) {
            kind = 1;
        } else if (item < 32) {
            kind = 3;
        } else if (item < 48) {
            kind = 2;
        } else if (item < 62) {
            kind = 5;
        } else if (item < 73) {
            kind = 4;
        } else if (item < 87) {
            kind = 9;
        } else if (item < 101) {
            kind = 6;
        } else if (item < 114) {
            kind = 7;
        } else {
            kind = 8;
        }
    } else if (itemId < 0x120) {
        kind = 0xa;
    } else {
        kind = 0xb;
    }
    su = (kind & 1) * 16 + 0x60;
    sv = kind / 2 * 16 + 0x70;
    Menu_DrawAtlasQuad2x(x, y, su, sv, 16, 16, 1, 0, 0, z);
}

/*
 * Draws item category icon glyph on shop screen in 1x mode.
 */
// FUNCTION: FF7 0x0071e2fe
void __cdecl Menu_DrawShopItemTypeIcon1x(int x, int y, int itemId, int unused, float z)
{
    int item;
    int su;
    int sv;
    int kind;

    if (itemId < 0x80) {
        kind = 0;
    } else if (itemId < 0x100) {
        item = itemId - 0x80;
        if (item < 16) {
            kind = 1;
        } else if (item < 32) {
            kind = 3;
        } else if (item < 48) {
            kind = 2;
        } else if (item < 62) {
            kind = 5;
        } else if (item < 73) {
            kind = 4;
        } else if (item < 87) {
            kind = 9;
        } else if (item < 101) {
            kind = 6;
        } else if (item < 114) {
            kind = 7;
        } else {
            kind = 8;
        }
    } else if (itemId < 0x120) {
        kind = 0xa;
    } else {
        kind = 0xb;
    }
    su = (kind & 1) * 16 + 0x60;
    sv = kind / 2 * 16 + 0x70;
    Menu_DrawAtlasQuad1x(x, y, su, sv, 16, 16, 1, 0, 0, z);
}

/*
 * Draws materia detail panel on shop screen in 2x mode.
 */
// FUNCTION: FF7 0x0071e415
void __cdecl Menu_DrawShopMateriaDetailPanel2x(unsigned int materiaEntry, int frameCounter)
{
    struct {
        unsigned int skills;
        unsigned int ap;
        int column;
        int row;
        int line;
        unsigned int id;
        EnglishWindowFrame box;
        int colour;
        unsigned char *text;
    } v; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    extern unsigned char g_MateriaDetailPanelKind;

    v.id = materiaEntry & 0xff;
    if (materiaEntry != 0xffffffff) {
        v.text = (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 11, 8);
        v.column = g_KernelMateriaDataArray[v.id].elementId;
        if (v.column < 9)
            Menu_DrawEncodedString2x(40, 244, g_MenuStatusElementNames + v.column * 10, 6, 0.1f);
        Menu_DrawEncodedString2x(40, 214, Kernel_LookupMateriaNameText(v.id), 7, 0.101f);
        v.colour = Menu_GetMateriaTypeColorIndex(materiaEntry & 0xff);
        Menu_DrawAtlasQuad2x(13, 212, 128, 32, 16, 16, v.colour, 0, 0, 0.1f);
        if (v.id != MATERIA_MASTER_COMMAND && v.id != MATERIA_MASTER_MAGIC && v.id != MATERIA_MASTER_SUMMON && v.id != MATERIA_ENEMY_SKILL) {
            for (v.row = 0; v.row < g_pMenuShopMateriaRecord->maxLevel; v.row++) {
                if (v.row < g_pMenuShopMateriaRecord->level)
                    Menu_DrawAtlasQuad2x(v.row * 25 + 207, 212, 144, 32, 16, 16, v.colour, 0, 0, 0.1f);
                else
                    Menu_DrawAtlasQuad2x(v.row * 25 + 207, 212, 144, 48, 16, 16, v.colour, 0, 0, 0.1f);
            }
            Menu_DrawDecimalNumber2x(250, 270, g_pMenuShopMateriaRecord->nextLevelAp, 7, 7, 0.1f);
            v.ap = (materiaEntry >> 8) & 0xffffff;
            if (v.ap != 0xffffff)
                Menu_DrawDecimalNumber2x(238, 244, v.ap, 8, 7, 0.1f);
            else
                Menu_DrawEncodedString2x(250, 244, &g_MenuShopTextTable[0x64], 7, 0.1f);
            Menu_DrawEncodedString2x(108, 270, &g_MenuShopTextTable[0x50], 5, 0.1f);
            Menu_DrawEncodedString2x(187, 300, g_MenuShopEquipEffectLabel, 5, 0.1f);
            Menu_DrawEncodedString2x(207, 244, &g_MenuShopTextTable[0x3c], 5, 0.1f);
            Menu_DrawEncodedString2x(8, 300, g_MenuShopAbilityLabels, 5, 0.1f);
            Menu_DrawEncodedString2x(187, 300, g_MenuShopEquipEffectLabel, 5, 0.1f);
            switch (g_MateriaDetailPanelKind) {
            case MATERIA_DETAIL_PANEL_MAGIC:
                for (v.line = v.row = 0; v.row < 5; v.row++) {
                    if (g_pMenuShopMateriaRecord->entries[v.row].id != 0xff) {
                        v.colour = g_pMenuShopMateriaRecord->entries[v.row].enabled ? 7 : 0;
                        Menu_DrawEncodedString2x(40, v.line * 26 + 326,
                                          (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_MAGIC, g_pMenuShopMateriaRecord->entries[v.row].id, 8),
                                          (unsigned char)v.colour, 0.101f);
                        v.line++;
                    }
                }
                break;
            case MATERIA_DETAIL_PANEL_SUMMON:
                Menu_DrawEncodedString2x(33, 326, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_SUMMON, g_pMenuShopMateriaRecord->entries[0].id, 8), 7, 0.101f);
                break;
            case MATERIA_DETAIL_PANEL_COMMAND:
            case MATERIA_DETAIL_PANEL_EXTRA_CUT:
                for (v.line = v.row = 0; v.row < 5; v.row++) {
                    if (g_pMenuShopMateriaRecord->entries[v.row].id != 0xff) {
                        v.colour = g_pMenuShopMateriaRecord->entries[v.row].enabled ? 7 : 0;
                        Menu_DrawEncodedString2x(40, v.line * 26 + 326,
                                          (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_COMMAND, g_pMenuShopMateriaRecord->entries[v.row].id, 8),
                                          (unsigned char)v.colour, 0.101f);
                        v.line++;
                    }
                }
                break;
            default:
                switch (v.id) {
                case MATERIA_MP_PLUS:
                    Menu_DrawEncodedString2x(30, 326, &g_MenuShopTextTable[0x1f4], 7, 0.0f);
                    Menu_DrawDecimalNumberZeroPad2x(140, 330, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.101f);
                    DrawIconGlyph16_2x(127, 330, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_2x(163, 330, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_HP_PLUS:
                    Menu_DrawEncodedString2x(30, 326, &g_MenuShopTextTable[0x1e0], 7, 0.1f);
                    Menu_DrawDecimalNumberZeroPad2x(140, 330, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.1f);
                    DrawIconGlyph16_2x(127, 330, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_2x(163, 330, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_SPEED_PLUS:
                    Menu_DrawEncodedString2x(30, 326, &g_MenuShopTextTable[0xdc], 7, 0.1f);
                    Menu_DrawDecimalNumberZeroPad2x(143, 330, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.1f);
                    DrawIconGlyph16_2x(130, 330, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_2x(166, 330, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_MAGIC_PLUS:
                    Menu_DrawEncodedString2x(30, 326, &g_MenuShopTextTable[0x104], 7, 0.0f);
                    Menu_DrawDecimalNumberZeroPad2x(113, 328, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.1f);
                    DrawIconGlyph16_2x(100, 330, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_2x(137, 330, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_LUCK_PLUS:
                    Menu_DrawEncodedString2x(18, 326, &g_MenuShopTextTable[0x118], 7, 0.1f);
                    Menu_DrawDecimalNumberZeroPad2x(100, 330, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.1f);
                    DrawIconGlyph16_2x(87, 328, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_2x(123, 328, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_COVER:
                    Menu_DrawEncodedString2x(30, 326, &g_MenuShopTextTable[0xf0], 7, 0.1f);
                    Menu_DrawDecimalNumberZeroPad2x(113, 330, g_pMenuShopMateriaRecord->entries[0].enabled, 3, 6, 0.1f);
                    DrawIconGlyph16_2x(102, 330, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_2x(148, 330, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_EXP_PLUS:
                case MATERIA_GIL_PLUS:
                case MATERIA_ENEMY_AWAY:
                case MATERIA_ENEMY_LURE:
                case MATERIA_CHOCOBO_LURE:
                case MATERIA_PRE_EMPTIVE:
                case MATERIA_LONG_RANGE:
                case MATERIA_MEGA_ALL:
                case MATERIA_COUNTER_ATTACK:
                case MATERIA_SLASH_ALL:
                case MATERIA_DOUBLE_CUT:
                    Menu_DrawEncodedString2x(30, 326, g_MenuShopEquipmentLabels + (v.id + 25) * 20, 7, 0.1f);
                    break;
                default:
                    Menu_DrawEncodedString2x(30, 326, Kernel_LookupMateriaNameText(v.id), 7, 0.1f);
                    break;
                }
                break;
            }
            Menu_DrawShopMateriaStatModifierRows2x();
        } else {
            switch (v.id) {
            case MATERIA_ENEMY_SKILL:
                v.skills = materiaEntry >> 8;
                Menu_FlushAndSetScissor2x(40, 306, 300, 156);
                for (v.row = 0; v.row < 7; v.row++) {
                    for (v.column = 0; v.column < 2; v.column++) {
                        if (v.skills & (1 << ((v.column + v.row * 2 + (frameCounter / 26) * 2) % 24)))
                            Menu_DrawEncodedString2x((v.column ? 155 : 0) + 48,
                                              v.row * 26 + 309 - frameCounter % 26,
                                              (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ENEMY_SKILL, (v.column + v.row * 2 + (frameCounter / 26) * 2) % 24, 8), 7, 0.1f);
                    }
                }
                Menu_FlushAndResetScissor2x();
                v.box.x = 40;
                v.box.y = 304;
                v.box.width = 300;
                v.box.height = 161;
                Menu_DrawEtchedBox2x(&v.box, 0.11f);
                for (v.row = 0; v.row < 24; v.row++) {
                    if (v.skills & (1 << v.row))
                        Menu_DrawAtlasQuad2x((v.row % 12) * 25 + 40, (v.row / 12) * 29 + 246, 144, 32, 16, 16, v.colour, 0, 0, 0.1f);
                    else
                        Menu_DrawAtlasQuad2x((v.row % 12) * 25 + 40, (v.row / 12) * 29 + 246, 144, 48, 16, 16, v.colour, 0, 0, 0.1f);
                }
                break;
            }
        }
    }
}

/*
 * Draws materia stat modifier delta preview rows in 2x mode.
 */
// FUNCTION: FF7 0x0071ee01
void __cdecl Menu_DrawShopMateriaStatModifierRows2x(void)
{
    int colour;
    int drawn;
    int n;

    for (drawn = n = 0; n < 8; n++) {
        if (g_pMenuShopMateriaRecord->statModifier[n] != 0) {
            if (Menu_ShopValueIsNegative(g_pMenuShopMateriaRecord->statModifier[n]) != 0) {
                DrawIconGlyph16_2x(300, drawn * 24 + 0x14a, 0xe1, 7, 0.1f);
                colour = 2;
            } else {
                DrawIconGlyph16_2x(300, drawn * 24 + 0x14a, 0xb3, 7, 0.1f);
                colour = 6;
            }
            Menu_DrawDecimalNumberZeroPad2x(
                313, drawn * 24 + 0x14a,
                Menu_ShopAbsValue(g_pMenuShopMateriaRecord->statModifier[n]), 2, colour,
                0.1f);
            Menu_DrawEncodedString2x(200, drawn * 0x18 + 0x146,
                              &g_MenuShopEquipmentLabels[(n + 0x14) * 0x14], 7, 0.1f);
            if (n > 5) {
                DrawIconGlyph16_2x(337, drawn * 24 + 0x148, 0xd3, 7, 0.1f);
            }
            drawn++;
        }
    }
}

/*
 * Returns non-zero if shop stat delta value is negative.
 */
// FUNCTION: FF7 0x0071ef5d
int __cdecl Menu_ShopValueIsNegative(int value)
{
    return value < 0;
}

/*
 * Returns absolute value of integer shop stat delta.
 */
// FUNCTION: FF7 0x0071ef6b
int __cdecl Menu_ShopAbsValue(int v)
{
    int result;

    if (v < 0) {
        result = 0 - v;
    } else {
        result = v;
    }
    return result;
}

/*
 * Draws materia detail panel on shop screen in 1x mode.
 */
// FUNCTION: FF7 0x0071ef8c
void __cdecl Menu_DrawShopMateriaDetailPanel1x(unsigned int materiaEntry, int frameCounter)
{
    struct {
        unsigned int skills;
        unsigned int ap;
        int column;
        int row;
        int line;
        unsigned int id;
        EnglishWindowFrame box;
        int colour;
        unsigned char *text;
    } v; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    extern unsigned char g_MateriaDetailPanelKind;

    v.id = materiaEntry & 0xff;
    if (materiaEntry != 0xffffffff) {
        v.text = (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_BATTLE_MESSAGE, 11, 8);
        v.column = g_KernelMateriaDataArray[v.id].elementId;
        if (v.column < 9)
            Menu_DrawEncodedString1x(20, 122, g_MenuStatusElementNames + v.column * 10, 6, 0.1f);
        Menu_DrawEncodedString1x(20, 107, Kernel_LookupMateriaNameText(v.id), 7, 0.101f);
        v.colour = Menu_GetMateriaTypeColorIndex(materiaEntry & 0xff);
        Menu_DrawAtlasQuad1x(7, 106, 128, 32, 16, 16, v.colour, 0, 0, 0.1f);
        if (v.id != MATERIA_MASTER_COMMAND && v.id != MATERIA_MASTER_MAGIC && v.id != MATERIA_MASTER_SUMMON && v.id != MATERIA_ENEMY_SKILL) {
            for (v.row = 0; v.row < g_pMenuShopMateriaRecord->maxLevel; v.row++) {
                if (v.row < g_pMenuShopMateriaRecord->level)
                    Menu_DrawAtlasQuad1x(v.row * 13 + 104, 106, 144, 32, 16, 16, v.colour, 0, 0, 0.1f);
                else
                    Menu_DrawAtlasQuad1x(v.row * 13 + 104, 106, 144, 48, 16, 16, v.colour, 0, 0, 0.1f);
            }
            Menu_DrawDecimalNumber1x(125, 135, g_pMenuShopMateriaRecord->nextLevelAp, 7, 7, 0.1f);
            v.ap = (materiaEntry >> 8) & 0xffffff;
            if (v.ap != 0xffffff)
                Menu_DrawDecimalNumber1x(119, 122, v.ap, 8, 7, 0.1f);
            else
                Menu_DrawEncodedString1x(125, 122, &g_MenuShopTextTable[0x64], 7, 0.1f);
            Menu_DrawEncodedString1x(54, 135, &g_MenuShopTextTable[0x50], 5, 0.1f);
            Menu_DrawEncodedString1x(94, 150, g_MenuShopEquipEffectLabel, 5, 0.1f);
            Menu_DrawEncodedString1x(104, 122, &g_MenuShopTextTable[0x3c], 5, 0.1f);
            Menu_DrawEncodedString1x(4, 150, g_MenuShopAbilityLabels, 5, 0.1f);
            Menu_DrawEncodedString1x(94, 150, g_MenuShopEquipEffectLabel, 5, 0.1f);
            switch (g_MateriaDetailPanelKind) {
            case MATERIA_DETAIL_PANEL_MAGIC:
                for (v.line = v.row = 0; v.row < 5; v.row++) {
                    if (g_pMenuShopMateriaRecord->entries[v.row].id != 0xff) {
                        v.colour = g_pMenuShopMateriaRecord->entries[v.row].enabled ? 7 : 0;
                        Menu_DrawEncodedString1x(20, v.line * 13 + 163,
                                             (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_MAGIC, g_pMenuShopMateriaRecord->entries[v.row].id, 8),
                                             (unsigned char)v.colour, 0.101f);
                        v.line++;
                    }
                }
                break;
            case MATERIA_DETAIL_PANEL_SUMMON:
                Menu_DrawEncodedString1x(17, 163, (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_SUMMON, g_pMenuShopMateriaRecord->entries[0].id, 8), 7, 0.101f);
                break;
            case MATERIA_DETAIL_PANEL_COMMAND:
            case MATERIA_DETAIL_PANEL_EXTRA_CUT:
                for (v.line = v.row = 0; v.row < 5; v.row++) {
                    if (g_pMenuShopMateriaRecord->entries[v.row].id != 0xff) {
                        v.colour = g_pMenuShopMateriaRecord->entries[v.row].enabled ? 7 : 0;
                        Menu_DrawEncodedString1x(20, v.line * 13 + 163,
                                             (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_COMMAND, g_pMenuShopMateriaRecord->entries[v.row].id, 8),
                                             (unsigned char)v.colour, 0.101f);
                        v.line++;
                    }
                }
                break;
            default:
                switch (v.id) {
                case MATERIA_MP_PLUS:
                    Menu_DrawEncodedString1x(15, 163, &g_MenuShopTextTable[0x1f4], 7, 0.0f);
                    Menu_DrawDecimalNumberZeroPad1x(70, 165, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.101f);
                    DrawIconGlyph16_1x(64, 165, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_1x(82, 165, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_HP_PLUS:
                    Menu_DrawEncodedString1x(15, 163, &g_MenuShopTextTable[0x1e0], 7, 0.1f);
                    Menu_DrawDecimalNumberZeroPad1x(70, 165, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.1f);
                    DrawIconGlyph16_1x(64, 165, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_1x(82, 165, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_SPEED_PLUS:
                    Menu_DrawEncodedString1x(15, 163, &g_MenuShopTextTable[0xdc], 7, 0.1f);
                    Menu_DrawDecimalNumberZeroPad1x(72, 165, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.1f);
                    DrawIconGlyph16_1x(65, 165, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_1x(83, 165, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_MAGIC_PLUS:
                    Menu_DrawEncodedString1x(15, 163, &g_MenuShopTextTable[0x104], 7, 0.0f);
                    Menu_DrawDecimalNumberZeroPad1x(57, 164, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.1f);
                    DrawIconGlyph16_1x(50, 165, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_1x(69, 165, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_LUCK_PLUS:
                    Menu_DrawEncodedString1x(9, 163, &g_MenuShopTextTable[0x118], 7, 0.1f);
                    Menu_DrawDecimalNumberZeroPad1x(50, 165, g_pMenuShopMateriaRecord->entries[0].enabled, 2, 6, 0.1f);
                    DrawIconGlyph16_1x(44, 164, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_1x(62, 164, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_COVER:
                    Menu_DrawEncodedString1x(15, 163, &g_MenuShopTextTable[0xf0], 7, 0.1f);
                    Menu_DrawDecimalNumberZeroPad1x(57, 165, g_pMenuShopMateriaRecord->entries[0].enabled, 3, 6, 0.1f);
                    DrawIconGlyph16_1x(51, 165, 0xb3, 7, 0.101f);
                    DrawIconGlyph16_1x(74, 165, 0xd3, 7, 0.101f);
                    break;
                case MATERIA_EXP_PLUS:
                case MATERIA_GIL_PLUS:
                case MATERIA_ENEMY_AWAY:
                case MATERIA_ENEMY_LURE:
                case MATERIA_CHOCOBO_LURE:
                case MATERIA_PRE_EMPTIVE:
                case MATERIA_LONG_RANGE:
                case MATERIA_MEGA_ALL:
                case MATERIA_COUNTER_ATTACK:
                case MATERIA_SLASH_ALL:
                case MATERIA_DOUBLE_CUT:
                    Menu_DrawEncodedString1x(15, 163, g_MenuShopEquipmentLabels + (v.id + 25) * 20, 7, 0.1f);
                    break;
                default:
                    Menu_DrawEncodedString1x(15, 163, Kernel_LookupMateriaNameText(v.id), 7, 0.1f);
                    break;
                }
                break;
            }
            Menu_DrawShopMateriaStatModifierRows1x();
        } else {
            switch (v.id) {
            case MATERIA_ENEMY_SKILL:
                v.skills = materiaEntry >> 8;
                Menu_FlushAndSetScissor1x(20, 153, 150, 78);
                for (v.row = 0; v.row < 7; v.row++) {
                    for (v.column = 0; v.column < 2; v.column++) {
                        if (v.skills & (1 << ((v.column + v.row * 2 + (frameCounter / 13) * 2) % 24)))
                            Menu_DrawEncodedString1x((v.column ? 78 : 0) + 24,
                                                 v.row * 13 + 155 - frameCounter % 13,
                                                 (unsigned char *)Kernel_LookupUiText(KERNEL_TEXT_ENEMY_SKILL, (v.column + v.row * 2 + (frameCounter / 13) * 2) % 24, 8), 7, 0.1f);
                    }
                }
                Menu_FlushAndResetScissor1x();
                v.box.x = 20;
                v.box.y = 152;
                v.box.width = 150;
                v.box.height = 81;
                Menu_DrawEtchedBox1x(&v.box, 0.11f);
                for (v.row = 0; v.row < 24; v.row++) {
                    if (v.skills & (1 << v.row))
                        Menu_DrawAtlasQuad1x((v.row % 12) * 13 + 20, (v.row / 12) * 15 + 123, 144, 32, 16, 16, v.colour, 0, 0, 0.1f);
                    else
                        Menu_DrawAtlasQuad1x((v.row % 12) * 13 + 20, (v.row / 12) * 15 + 123, 144, 48, 16, 16, v.colour, 0, 0, 0.1f);
                }
                break;
            }
        }
    }
}

/*
 * Draws materia stat modifier delta preview rows in 1x mode.
 */
// FUNCTION: FF7 0x0071f924
void __cdecl Menu_DrawShopMateriaStatModifierRows1x(void)
{
    int colour;
    int drawn;
    int n;

    for (drawn = n = 0; n < 8; n++) {
        if (g_pMenuShopMateriaRecord->statModifier[n] != 0) {
            if (Menu_ShopValueIsNegative(g_pMenuShopMateriaRecord->statModifier[n]) != 0) {
                DrawIconGlyph16_1x(150, drawn * 12 + 0xa5, 0xe1, 7, 0.1f);
                colour = 2;
            } else {
                DrawIconGlyph16_1x(150, drawn * 12 + 0xa5, 0xb3, 7, 0.1f);
                colour = 6;
            }
            Menu_DrawDecimalNumberZeroPad1x(
                157, drawn * 12 + 0xa5,
                Menu_ShopAbsValue(g_pMenuShopMateriaRecord->statModifier[n]), 2, colour,
                0.1f);
            Menu_DrawEncodedString1x(100, drawn * 0xc + 0xa3,
                                 &g_MenuShopEquipmentLabels[(n + 0x14) * 0x14], 7, 0.1f);
            if (n > 5) {
                DrawIconGlyph16_1x(169, drawn * 12 + 0xa4, 0xd3, 7, 0.1f);
            }
            drawn++;
        }
    }
}

/*
 * Draws weapon or armour materia slot layout in 2x mode.
 */
// FUNCTION: FF7 0x0071fa7d
void __cdecl Menu_DrawShopMateriaSlotLayout2x(int x, int y, unsigned char *slots)
{
    EnglishWindowFrame rect;
    int i;

    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            if (slots[i] > 4) {
                Menu_DrawAtlasQuad2x(x + i * 27, y, 0x80, 0x30, 16, 16, 1, 0, 0,
                                     0.01f);
            } else {
                Menu_DrawAtlasQuad2x(x + i * 27, y, 0x70, 0x20, 16, 16, 1, 0, 0,
                                     0.01f);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (slots[i] != 0 && (slots[i] == 3 || slots[i] == 7)) {
            Menu_DrawAtlasQuad2x(x + i * 27 - 0xd, y, 0x70, 0x30, 16, 16, 1,
                                 0, 0, 0.0f);
        }
    }
    rect.x = (short)(x - 3);
    rect.y = (short)y;
    rect.width = 213;
    rect.height = 24;
    Menu_DrawEtchedBox2x(&rect, 0.01f);
}

/*
 * Draws weapon or armour materia slot layout in 1x mode.
 */
// FUNCTION: FF7 0x0071fbbb
void __cdecl Menu_DrawShopMateriaSlotLayout1x(int x, int y, unsigned char *slots)
{
    EnglishWindowFrame rect;
    int i;

    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            if (slots[i] > 4) {
                Menu_DrawAtlasQuad1x(x + i * 14, y, 128, 48, 16, 16, 1, 0, 0,
                                     0.01f);
            } else {
                Menu_DrawAtlasQuad1x(x + i * 14, y, 112, 32, 16, 16, 1, 0, 0,
                                     0.01f);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (slots[i] != 0 && (slots[i] == 3 || slots[i] == 7)) {
            Menu_DrawAtlasQuad1x(x + i * 14 - 7, y, 112, 48, 16, 16, 1,
                                 0, 0, 0.0f);
        }
    }
    rect.x = (short)(x - 2);
    rect.y = (short)y;
    rect.width = 107;
    rect.height = 12;
    Menu_DrawEtchedBox1x(&rect, 0.01f);
}

/*
 * Calculates resell price for specified materia item.
 */
// FUNCTION: FF7 0x0071fcf9
int __cdecl Menu_ShopGetMateriaSellValue(unsigned int packed)
{
    int price;

    if (packed == -1) {
        return 0;
    } else if (g_MenuShopPrices[(packed & 0xFF) + 0x180] == 1) {
        return 1;
    } else {
        price = packed >> 8;
        if (price == 0xFFFFFF) {
            price = g_MenuShopPrices[(packed & 0xFF) + 0x180] * 70;
        }
        return price;
    }
}

/*
 * Gets base retail purchase price for specified materia.
 */
// FUNCTION: FF7 0x0071fd5a
int __cdecl Menu_ShopGetMateriaBasePrice(int packed)
{
    int price;

    if (packed == -1) {
        return 0;
    } else if (g_MenuShopPrices[(packed & 0xFF) + 0x180] == 1) {
        return 1;
    } else {
        price = g_MenuShopPrices[(packed & 0xFF) + 0x180] * 70;
        return price;
    }
}

/*
 * Counts equipped copies of specified materia across party.
 */
// FUNCTION: FF7 0x0071fda9
int __cdecl Menu_ShopCountMateriaEquipped(unsigned int materiaId)
{
    int characterIdx;
    int slot;
    int n;

    n = 0;
    if (materiaId == 0xff) {
        return 0;
    }
    for (characterIdx = 0; characterIdx < 9; characterIdx++) {
        if ((gSavemap.phsVisibilityMask & (1 << characterIdx)) == 0) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if ((gSavemap.chars[characterIdx].weaponMateria[slot] & 0xff) ==
                (materiaId & 0xff)) {
                n++;
            }
        }
        for (slot = 0; slot < 8; slot++) {
            if ((gSavemap.chars[characterIdx].armorMateria[slot] & 0xff) ==
                (materiaId & 0xff)) {
                n++;
            }
        }
    }
    return n;
}

/*
 * Counts equipped copies of specified gear across party.
 */
// FUNCTION: FF7 0x0071fe9d
int __cdecl Menu_ShopCountGearEquipped(int gearId)
{
    int num;
    int i;

    num = 0;
    for (i = 0; i < 9; i++) {
        if ((gSavemap.phsVisibilityMask & (1 << i)) == 0) {
            continue;
        }
        if (gearId < 0x80) { /* empty first arm: lib/codegen.h */
        } else if (gearId < 0x100) {
            if (gSavemap.chars[i].weapon + 0x80 == gearId) {
                num++;
            }
        } else if (gearId < 0x120) {
            if (gSavemap.chars[i].armor + 0x100 == gearId) {
                num++;
            }
        } else if (gearId < 0x140) {
            if (gSavemap.chars[i].accessory + 0x120 == gearId) {
                num++;
            }
        }
    }
    return num;
}

/*
 * Releases character portrait resources on shop exit.
 */
// FUNCTION: FF7 0x0071ff8b
void __cdecl Menu_ShopReleaseCharacterPortraits(void)
{
    Menu_FreeAllCharPortraits();
}

/*
 * One frame of a shop, which the field opens with FIELD_REQUEST_SHOP; the menu dispatcher passes
 * the request's parameter as `shopId`, an index into the 80 records of g_MenuShopRecords. On the
 * first frame it selects the shop (its shopkeeper text set and title, Menu_ShopSelectShop), resets
 * the phase and frame count, sets up the screen (Menu_ShopScreenInit), sets menu module id 0xF,
 * the input auto-repeat to a first delay of 200 and an interval of 50, and the overlay flag. Each
 * frame until the shop's phase becomes -1 it runs Menu_ShopScreenFrame with the frame count,
 * flips the frame parity and counts on. When the player has left, it frees the character
 * portraits and sets g_MenuExitRequested so the menu module returns to the field.
 */
// FUNCTION: FF7 0x0071ff95
void __cdecl Menu_ShopModuleUpdate(int shopId)
{
    if (g_MenuShopStarted == 0) {
        Menu_ShopSelectShop(shopId);
        g_MenuShopPhase = MENU_SHOP_FADE_IN;
        g_MenuShopFrameCounter = g_MenuShopPhase;
        Menu_ShopScreenInit();
        g_MenuShopFrameParity = 0;
        g_MenuModuleId = 0xf;
        Input_SetRepeatRates(0xc8, 50);
        g_MenuOverlayActive = 1;
        g_MenuShopStarted = g_MenuOverlayActive;
    }
    if (g_MenuShopPhase != MENU_SHOP_FADE_DONE && g_MenuShopStarted == 1) {
        Menu_ShopScreenFrame(g_MenuShopFrameCounter);
        if (g_MenuShopPhase == MENU_SHOP_FADE_DONE) {
            g_MenuOverlayActive = 0;
            g_MenuShopStarted = g_MenuOverlayActive;
        }
        g_MenuShopFrameParity ^= 1;
        g_MenuShopFrameCounter += 1;
    }
    if (g_MenuShopStarted != 1 && g_MenuShopPhase == MENU_SHOP_FADE_DONE) {
        Menu_ShopReleaseCharacterPortraits();
        g_MenuExitRequested = 1;
    }
}
} /* extern "C" */
