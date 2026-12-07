/* Native 3DS button glyphs for FF7's button references in text (area: prompts).
 *
 * Field and world-map text names buttons with text codes: F7 Triangle, F8 Square, F9 Cross, and
 * the two-byte F6 d (d = 0x10..0x1A: Circle, L1, L2, R1, R2, START, SELECT, UP, DOWN, LEFT, RIGHT).
 * The message window renderers (game/src/ff7/src/menu/btlmenu/english/message_window_draw.cpp)
 * decode them here, map the PSX bit through the current input map (port/3ds/prompt_input.h) and
 * draw the glyph of the bound 3DS control from a port-owned atlas of original, procedurally drawn
 * art (prompt_glyphs.c). The glyph is chosen at draw time, so a remap shows on the next frame.
 * See docs/button-prompts.md. */
#ifndef FF7_3DS_PROMPT_GLYPHS_H
#define FF7_3DS_PROMPT_GLYPHS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Cells of the atlas. 1..18 are the PlatControl values (the contract fixes them as atlas indices);
 * 0 is the "unbound" cap, 19 and 20 the bottom-screen touch buttons for L2 and R2, which stand in
 * for CAMERA and TARGET when they are unbound (Old 3DS). */
enum {
    PROMPT_CELL_NONE = 0,
    PROMPT_CELL_TOUCH_L2 = 19,
    PROMPT_CELL_TOUCH_R2 = 20,
    PROMPT_CELL_COUNT = 21
};

#define PROMPT_ATLAS_W 256
#define PROMPT_ATLAS_H 128
#define PROMPT_PALETTE_SIZE 16

typedef struct PortPromptRect {
    unsigned char x, y, w, h; /* atlas pixels; drawn 1:1 by the 640x480 (2x) renderer */
} PortPromptRect;

/* Decode the button reference at p: returns the bytes it takes (F7/F8/F9 one, F6 plus a digit
 * 0x10..0x1A two, a stray F6 one, taken as Circle) and stores the PSX bit (INPUT_CIRCLE ...) in
 * *psxBit; returns 0 for any other byte. */
int PortPrompt_Decode(const unsigned char *p, unsigned *psxBit);

/* The cell that shows psxBit under the current map; *action and *control (either may be null)
 * receive plat_input_action_for_bit and plat_input_control_for_action. */
int PortPrompt_CellForBit(unsigned psxBit, int *action, int *control);
const PortPromptRect *PortPrompt_CellRect(int cell);

/* The atlas: PROMPT_ATLAS_W x PROMPT_ATLAS_H palette indices (0 transparent), generated on first
 * use from the tables in prompt_glyphs.c, and its palette as 0xAARRGGBB words. */
const unsigned char *PortPrompt_AtlasPixels(void);
const unsigned *PortPrompt_Palette(void);

/* Render objects (prompt_render.cpp). Menu_LoadFontAndWindowTextures creates them next to the
 * window objects from its window load options; every path that destroys or clears those handles
 * does the same to these. */
struct PfileLoadOptions;
void PortPrompt_CreateRenderObjects(const struct PfileLoadOptions *windowLoadConfig, void *renderObjectBank);
void PortPrompt_DestroyRenderObjects(void);
void PortPrompt_ClearRenderObjects(void);
/* The batch Menu_FlushUiBatches emits and invalidates beside the WinA/WinB Blend4 lists. */
void *PortPrompt_Batch(void);

/* Draw helpers of Menu_DrawMessageText2x/1x: append the glyph of psxBit at the pen (the quad's top
 * left is (penX, penY - 4) at 2x, (penX, penY - 2) at 1x, as the PC icons were) and return the pen
 * advance in pixels. `code` is the text byte, for the trace. */
int PortPrompt_Draw2x(unsigned code, unsigned psxBit, int penX, int penY, float z);
int PortPrompt_Draw1x(unsigned code, unsigned psxBit, int penX, int penY, float z);

/* -DPROMPT_TRACE (no-ops otherwise). TraceTick runs once per Menu_RenderMessageWindows; a drawn
 * reference is logged when it appears ("prompt: code f9 psx 0040 act 1 ctl 2 x 284 y 322 s 2") and
 * when it stops being drawn ("prompt: gone ctl 2 x 284 y 322 s 2"). TraceAtlas dumps the atlas to
 * texdump/prompt_atlas.rgba and logs its size. */
void PortPrompt_TraceTick(void);
void PortPrompt_TraceRef(unsigned code, unsigned psxBit, int action, int control, int x, int y, int scale);
void PortPrompt_TraceAtlas(int fallback);

/* -DPROMPT_PROBE: called from Menu_DrawMoreTextArrow2x; on the title menu it opens a message window
 * holding every button code and walks the map through default, OK/CANCEL swapped and CAMERA/TARGET
 * unbound, logging "prompt: probe cue <name>" when each is on screen. */
void PortPrompt_ProbeTitleFrame(void);

#ifdef __cplusplus
}
#endif

#endif
