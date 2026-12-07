/* Native 3DS input for the ff7-pc-decomp port (area: input).
 *
 * Route: the game reads the pad through Input_Update (file_input_poll_bindings.cpp), which
 * ORs three binding rows (keyboard / joystick / extra) into the PSX-style button mask. Here the
 * 3DS controls are presented BOTH as joystick 0 (WinMM-like: 10 buttons, 16-bit axes) and as
 * a synthesized DirectInput keyboard that follows the game's default keyboard bindings, so
 * either default binding row, and the key-capture config screens, see the same buttons.
 *
 *   3DS      PSX         joystick button   default DIK
 *   A        Circle      2                 NUMPADENTER
 *   B        Cross       1                 NUMPAD0 (and ESCAPE)
 *   X        Triangle    3                 ADD
 *   Y        Square      0                 DECIMAL
 *   L        L1          4                 NUMPAD9
 *   R        R1          5                 NUMPAD3
 *   ZL       L2          6                 NUMPAD7   (New 3DS only)
 *   ZR       R2          7                 NUMPAD1   (New 3DS only)
 *   SELECT   Select      8                 SUBTRACT
 *   START    Start       9                 NUMPAD5
 *   D-pad / Circle Pad   directions: joystick axes (D-pad forces full deflection) and
 *                        NUMPAD8/6/2/4 plus the cursor keys UP/RIGHT/DOWN/LEFT.
 * Touch screen is not forwarded (the mouse reports no movement); the bottom-screen UI turns its touch buttons into
 * plat_input_inject() presses of the controls above. */
#include <3ds.h>
#include <string.h>
#include "platform.h"
#include "input_state.h"

#define DIK_ESCAPE 0x01
#define DIK_SUBTRACT 0x4A
#define DIK_ADD 0x4E
#define DIK_DECIMAL 0x53
#define DIK_NUMPAD0 0x52
#define DIK_NUMPAD1 0x4F
#define DIK_NUMPAD2 0x50
#define DIK_NUMPAD3 0x51
#define DIK_NUMPAD4 0x4B
#define DIK_NUMPAD5 0x4C
#define DIK_NUMPAD6 0x4D
#define DIK_NUMPAD7 0x47
#define DIK_NUMPAD8 0x48
#define DIK_NUMPAD9 0x49
#define DIK_NUMPADENTER 0x9C
#define DIK_UP 0xC8
#define DIK_LEFT 0xCB
#define DIK_RIGHT 0xCD
#define DIK_DOWN 0xD0

#define EVQ 32
#define CPAD_DEAD 23 /* of +-156: the game's 35%/65% thresholds leave +-15% of the axis */

typedef struct { u32 hid; unsigned joy; unsigned char dik, dik2; } Map;
static const Map k_map[] = {
    { KEY_A,      2, DIK_NUMPADENTER, 0 },
    { KEY_B,      1, DIK_NUMPAD0,     DIK_ESCAPE },
    { KEY_X,      3, DIK_ADD,         0 },
    { KEY_Y,      0, DIK_DECIMAL,     0 },
    { KEY_L,      4, DIK_NUMPAD9,     0 },
    { KEY_R,      5, DIK_NUMPAD3,     0 },
    { KEY_ZL,     6, DIK_NUMPAD7,     0 },
    { KEY_ZR,     7, DIK_NUMPAD1,     0 },
    { KEY_SELECT, 8, DIK_SUBTRACT,    0 },
    { KEY_START,  9, DIK_NUMPAD5,     0 },
};
#define NMAP ((int)(sizeof(k_map) / sizeof(k_map[0])))

static unsigned char s_dik[256];
static unsigned s_joy_x = 32768, s_joy_y = 32768, s_joy_btn;
static u32 s_held, s_down_latch; /* s_down_latch: HID keys pressed since plat_key_state last saw them */
static struct { unsigned dik, data, t; } s_ev[EVQ];
static int s_ev_head, s_ev_count;
static u32 s_inj_fresh;       /* injected keys not yet seen by a poll: count as pressed this frame */
static signed char s_inj_left[32];

void plat_input_inject(unsigned hid_mask, int frames)
{
    int b;
    if (frames > 120) frames = 120;
    for (b = 0; b < 32; b++) {
        if (!(hid_mask & (1u << b))) continue;
        if (s_inj_left[b] <= 0) s_inj_fresh |= 1u << b;
        if (frames > s_inj_left[b]) s_inj_left[b] = (signed char)frames;
    }
}

static void ev_push(unsigned dik, unsigned data)
{
    int i;
    if (s_ev_count == EVQ) { s_ev_head = (s_ev_head + 1) % EVQ; s_ev_count--; }
    i = (s_ev_head + s_ev_count) % EVQ;
    s_ev[i].dik = dik; s_ev[i].data = data; s_ev[i].t = (unsigned)plat_ticks_ms();
    s_ev_count++;
}

void plat_input_poll(void)
{
    unsigned char prev[256];
    circlePosition cp;
    int i, dx = 0, dy = 0, cx, cy, ax, ay;

    memcpy(prev, s_dik, sizeof(prev));
    hidScanInput();
    s_held = hidKeysHeld();
    s_down_latch |= hidKeysDown();
#ifdef INPUT_TRACE
    if (hidKeysDown())
        plat_log("input: down %08lx held %08lx", (unsigned long)hidKeysDown(), (unsigned long)s_held);
#endif
    for (i = 0; i < 32; i++) {
        if (s_inj_left[i] > 0) { s_held |= 1u << i; s_inj_left[i]--; }
    }
    s_down_latch |= s_inj_fresh;
    s_inj_fresh = 0;
    i = 0;
    hidCircleRead(&cp);

    cx = cp.dx; cy = cp.dy; /* +y is up on the 3DS */
    if (cx > CPAD_DEAD) dx = 1; else if (cx < -CPAD_DEAD) dx = -1;
    if (cy > CPAD_DEAD) dy = -1; else if (cy < -CPAD_DEAD) dy = 1; /* screen sense: down = +1 */
    if (s_held & KEY_DLEFT) dx = -1; else if (s_held & KEY_DRIGHT) dx = 1;
    if (s_held & KEY_DUP) dy = -1; else if (s_held & KEY_DDOWN) dy = 1;

    /* Joystick: analog from the circle pad, forced to the rail by the D-pad. */
    ax = 32768 + cx * 210;
    ay = 32768 - cy * 210;
    if (s_held & (KEY_DLEFT | KEY_DRIGHT)) ax = dx < 0 ? 0 : 65535;
    if (s_held & (KEY_DUP | KEY_DDOWN)) ay = dy < 0 ? 0 : 65535;
    if (ax < 0) ax = 0;
    if (ax > 65535) ax = 65535;
    if (ay < 0) ay = 0;
    if (ay > 65535) ay = 65535;
    s_joy_x = (unsigned)ax;
    s_joy_y = (unsigned)ay;

    s_joy_btn = 0;
    memset(s_dik, 0, sizeof(s_dik));
    for (i = 0; i < NMAP; i++) {
        if (s_held & k_map[i].hid) {
            s_joy_btn |= 1u << k_map[i].joy;
            s_dik[k_map[i].dik] = 0x80;
            if (k_map[i].dik2) s_dik[k_map[i].dik2] = 0x80;
        }
    }
    if (dy < 0) s_dik[DIK_NUMPAD8] = s_dik[DIK_UP] = 0x80;
    if (dy > 0) s_dik[DIK_NUMPAD2] = s_dik[DIK_DOWN] = 0x80;
    if (dx < 0) s_dik[DIK_NUMPAD4] = s_dik[DIK_LEFT] = 0x80;
    if (dx > 0) s_dik[DIK_NUMPAD6] = s_dik[DIK_RIGHT] = 0x80;

    for (i = 0; i < 256; i++)
        if (s_dik[i] != prev[i]) ev_push((unsigned)i, s_dik[i]);
}

const unsigned char *plat_input_dik_state(void) { return s_dik; }

int plat_input_dik_pop(unsigned *dik, unsigned *data, unsigned *t)
{
    if (s_ev_count == 0) return 0;
    *dik = s_ev[s_ev_head].dik; *data = s_ev[s_ev_head].data; *t = s_ev[s_ev_head].t;
    s_ev_head = (s_ev_head + 1) % EVQ;
    s_ev_count--;
    return 1;
}
int plat_input_dik_pending(void) { return s_ev_count; }
void plat_input_dik_flush(void) { s_ev_head = s_ev_count = 0; }

int plat_input_joy_state(unsigned *x, unsigned *y, unsigned *buttons)
{
    *x = s_joy_x; *y = s_joy_y; *buttons = s_joy_btn;
    return 1;
}

/* Windows virtual key -> 3DS control, for call sites outside the input area. */
short plat_key_state(int vk)
{
    u32 mask;
    short r;
    switch (vk) {
    case 0x0D: mask = KEY_A; break;                 /* VK_RETURN */
    case 0x1B: case 0x08: mask = KEY_B; break;      /* VK_ESCAPE, VK_BACK */
    case 0x20: mask = KEY_Y; break;                 /* VK_SPACE */
    case 0x09: mask = KEY_SELECT; break;            /* VK_TAB */
    case 0x10: mask = KEY_L; break;                 /* VK_SHIFT */
    case 0x11: mask = KEY_R; break;                 /* VK_CONTROL */
    case 0x25: mask = KEY_DLEFT | KEY_CPAD_LEFT; break;
    case 0x26: mask = KEY_DUP | KEY_CPAD_UP; break;
    case 0x27: mask = KEY_DRIGHT | KEY_CPAD_RIGHT; break;
    case 0x28: mask = KEY_DDOWN | KEY_CPAD_DOWN; break;
    default: return 0;
    }
    r = (s_held & mask) ? (short)0x8000 : 0;
    if (s_down_latch & mask) { r |= 1; s_down_latch &= ~mask; }
    return r;
}
