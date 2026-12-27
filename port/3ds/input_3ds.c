/* Native 3DS input for the ff7-pc-decomp port (area: input). Contract: input_native.h; design: docs/input.md.
 *
 * The game keeps its own input model: the semantic held word of Input_Update (file_input_poll_bindings.cpp),
 * PSX pad bits plus a few fixed PC-era extras. Here the 3DS controls become that word directly. Each action of
 * FF7's Config > Controller screen (PlatAction) has a fixed game mask and is bound to one 3DS control
 * (PlatControl); the ten button actions are remappable, the four directions are always the D-pad and the
 * Circle Pad. Nothing here models a PC keyboard, joystick or mouse.
 *
 *   action    mask        default (New 3DS)   game bits
 *   OK        0x01000020  A                   Circle + 0x1000000
 *   CANCEL    0x00010040  B                   Cross + 0x10000
 *   MENU      0x00000010  X                   Triangle
 *   SWITCH    0x00800080  Y                   Square + 0x800000
 *   PAGEUP    0x00000004  L                   L1
 *   PAGEDOWN  0x00000008  R                   R1
 *   CAMERA    0x00000001  ZL (Old 3DS: none)  L2
 *   TARGET    0x00000002  ZR (Old 3DS: none)  R2
 *   ASSIST    0x00000100  SELECT              Select
 *   START     0x00000800  START               Start
 *   UP..RIGHT 0x00021000 / 0x00044000 / 0x00088000 / 0x00102000: D-pad, else Circle Pad beyond |23|
 *
 * The extras (0x10000, 0x800000, 0x1000000 and the cursor bits 0x20000..0x100000) are what the PC game's fixed
 * bindings added on top of the pad bits; they are kept bit for bit so INPUT_TRACE logs match the earlier
 * keyboard/joystick build. One hidScanInput per frame (plat_input_poll); the shell's START+SELECT check, the
 * perf marker chord and the bottom-screen UI read the same scan. */
#include <3ds.h>
#include <stdio.h>
#include <string.h>
#include "platform.h"
#include "input_native.h"

#define CPAD_DEAD 23 /* of about +-156: the PC joystick's 35%/65% thresholds left +-15% of the axis */
#define CFG_SIZE 24
#define CFG_VERSION 1
#define INJECT_MAX 120

static const unsigned k_action_mask[PLAT_ACT_COUNT] = {
    0x01000020u, /* OK: Circle + fixed joystick button 3 bit */
    0x00010040u, /* CANCEL: Cross + the Escape / joystick button 1 bit */
    0x00000010u, /* MENU: Triangle */
    0x00800080u, /* SWITCH: Square + fixed joystick button 1 bit */
    0x00000004u, /* PAGEUP: L1 */
    0x00000008u, /* PAGEDOWN: R1 */
    0x00000001u, /* CAMERA: L2 */
    0x00000002u, /* TARGET: R2 */
    0x00000100u, /* ASSIST: Select */
    0x00000800u, /* START */
    0x00021000u, /* UP + cursor up */
    0x00044000u, /* DOWN + cursor down */
    0x00088000u, /* LEFT + cursor left */
    0x00102000u, /* RIGHT + cursor right */
};

/* PlatControl -> HID key bit (0 for PLAT_CTL_NONE). */
static const u32 k_ctl_key[PLAT_CTL_COUNT] = {
    0, KEY_A, KEY_B, KEY_X, KEY_Y, KEY_L, KEY_R, KEY_ZL, KEY_ZR, KEY_START, KEY_SELECT,
    KEY_DUP, KEY_DDOWN, KEY_DLEFT, KEY_DRIGHT,
    KEY_CSTICK_UP, KEY_CSTICK_DOWN, KEY_CSTICK_LEFT, KEY_CSTICK_RIGHT,
};

#define BUTTON_ACTIONS (PLAT_ACT_START + 1) /* OK..START are remappable; UP..RIGHT are fixed */

static struct {
    int up;                                /* map initialised */
    int new3ds;                            /* -1 until asked */
    unsigned char map[PLAT_ACT_COUNT];
    unsigned serial;
    u32 held, down;                        /* this frame's hidKeysHeld / hidKeysDown */
    u32 capture_used;                      /* this frame's presses plat_input_capture already reported or dropped */
    int cx, cy;                            /* this frame's Circle Pad */
    signed char inj_left[PLAT_ACT_COUNT];  /* polls each injected action still has */
    unsigned inj_active;                   /* actions injected for this frame (bit = PlatAction) */
    int suppress_pending;                  /* set by plat_input_suppress_until_release, applied at the next scan */
    u32 suppress;                          /* HID bits held when suppression began, until each is released */
    int suppress_cpad;                     /* the Circle Pad was deflected then: ignore it until centred */
    int touch_edge, tx, ty;
} s = { 0, -1 };

int plat_input_is_new3ds(void)
{
    if (s.new3ds < 0) {
        bool n = false;
        s.new3ds = (R_SUCCEEDED(APT_CheckNew3DS(&n)) && n) ? 1 : 0;
    }
    return s.new3ds;
}

void plat_input_default_map(unsigned char map[PLAT_ACT_COUNT])
{
    int n3 = plat_input_is_new3ds();
    map[PLAT_ACT_OK] = PLAT_CTL_A;
    map[PLAT_ACT_CANCEL] = PLAT_CTL_B;
    map[PLAT_ACT_MENU] = PLAT_CTL_X;
    map[PLAT_ACT_SWITCH] = PLAT_CTL_Y;
    map[PLAT_ACT_PAGEUP] = PLAT_CTL_L;
    map[PLAT_ACT_PAGEDOWN] = PLAT_CTL_R;
    map[PLAT_ACT_CAMERA] = n3 ? PLAT_CTL_ZL : PLAT_CTL_NONE; /* Old 3DS: the companion UI's L2 touch button */
    map[PLAT_ACT_TARGET] = n3 ? PLAT_CTL_ZR : PLAT_CTL_NONE; /* Old 3DS: the companion UI's R2 touch button */
    map[PLAT_ACT_ASSIST] = PLAT_CTL_SELECT;
    map[PLAT_ACT_START] = PLAT_CTL_START;
    map[PLAT_ACT_UP] = PLAT_CTL_DPAD_UP;
    map[PLAT_ACT_DOWN] = PLAT_CTL_DPAD_DOWN;
    map[PLAT_ACT_LEFT] = PLAT_CTL_DPAD_LEFT;
    map[PLAT_ACT_RIGHT] = PLAT_CTL_DPAD_RIGHT;
}

static void ensure_up(void)
{
    if (s.up) return;
    s.up = 1;
    plat_input_default_map(s.map);
    plat_log("input: native 3DS input (%s 3DS)", plat_input_is_new3ds() ? "New" : "Old");
}

static int bindable(int ctl)
{
    return (ctl >= PLAT_CTL_A && ctl <= PLAT_CTL_SELECT) || (ctl >= PLAT_CTL_CSTICK_UP && ctl <= PLAT_CTL_CSTICK_RIGHT);
}

/* A map is valid when every button action is unbound or on a distinct bindable control and the four
 * directions are their fixed D-pad entries. */
static int map_valid(const unsigned char *m)
{
    int a, b;
    for (a = 0; a < BUTTON_ACTIONS; a++) {
        if (m[a] == PLAT_CTL_NONE) continue;
        if (!bindable(m[a])) return 0;
        for (b = 0; b < a; b++)
            if (m[b] == m[a]) return 0;
    }
    return m[PLAT_ACT_UP] == PLAT_CTL_DPAD_UP && m[PLAT_ACT_DOWN] == PLAT_CTL_DPAD_DOWN &&
           m[PLAT_ACT_LEFT] == PLAT_CTL_DPAD_LEFT && m[PLAT_ACT_RIGHT] == PLAT_CTL_DPAD_RIGHT;
}

void plat_input_get_map(unsigned char map[PLAT_ACT_COUNT])
{
    ensure_up();
    memcpy(map, s.map, PLAT_ACT_COUNT);
}

void plat_input_set_map(const unsigned char map[PLAT_ACT_COUNT])
{
    ensure_up();
    if (!map_valid(map)) { /* keep the current map: a caller bug must not leave OK or CANCEL on a D-pad arm */
        plat_log("input: rejected an invalid map");
        return;
    }
    memcpy(s.map, map, PLAT_ACT_COUNT);
    s.serial++;
}

unsigned plat_input_map_serial(void) { return s.serial; }

unsigned plat_input_action_mask(int action)
{
    return action >= 0 && action < PLAT_ACT_COUNT ? k_action_mask[action] : 0;
}

int plat_input_action_for_bit(unsigned psxBit)
{
    switch (psxBit) {
    case 0x0001: return PLAT_ACT_CAMERA;   /* L2 */
    case 0x0002: return PLAT_ACT_TARGET;   /* R2 */
    case 0x0004: return PLAT_ACT_PAGEUP;   /* L1 */
    case 0x0008: return PLAT_ACT_PAGEDOWN; /* R1 */
    case 0x0010: return PLAT_ACT_MENU;     /* Triangle */
    case 0x0020: return PLAT_ACT_OK;       /* Circle */
    case 0x0040: return PLAT_ACT_CANCEL;   /* Cross */
    case 0x0080: return PLAT_ACT_SWITCH;   /* Square */
    case 0x0100: return PLAT_ACT_ASSIST;   /* Select */
    case 0x0800: return PLAT_ACT_START;
    case 0x1000: return PLAT_ACT_UP;
    case 0x2000: return PLAT_ACT_RIGHT;
    case 0x4000: return PLAT_ACT_DOWN;
    case 0x8000: return PLAT_ACT_LEFT;
    default: return -1;
    }
}

int plat_input_control_for_action(int action)
{
    ensure_up();
    return action >= 0 && action < PLAT_ACT_COUNT ? s.map[action] : PLAT_CTL_NONE;
}

void plat_input_inject_action(int action, int frames)
{
    if (action < 0 || action >= PLAT_ACT_COUNT || frames <= 0) return;
    if (frames > INJECT_MAX) frames = INJECT_MAX;
    if (frames > s.inj_left[action]) s.inj_left[action] = (signed char)frames; /* re-injecting extends */
}

void plat_input_suppress_until_release(void) { s.suppress_pending = 1; }

static int cpad_deflected(int cx, int cy)
{
    return cx > CPAD_DEAD || cx < -CPAD_DEAD || cy > CPAD_DEAD || cy < -CPAD_DEAD;
}

void plat_input_poll(void)
{
    circlePosition cp;
    touchPosition tp;
    int a;

    ensure_up();
    hidScanInput();
    plat_note_input_poll();
    s.held = hidKeysHeld();
    s.down = hidKeysDown();
    s.capture_used = 0;
    hidCircleRead(&cp);
    s.cx = cp.dx;
    s.cy = cp.dy; /* +y is up on the 3DS */

    if (s.suppress_pending) { /* the first scan after a system applet: whatever is held now came from it */
        s.suppress_pending = 0;
        s.suppress = s.held;
        s.suppress_cpad = cpad_deflected(s.cx, s.cy);
    }
    s.suppress &= s.held; /* a released control counts again from its next press */
    if (s.suppress_cpad && !cpad_deflected(s.cx, s.cy)) s.suppress_cpad = 0;

    s.inj_active = 0;
    for (a = 0; a < PLAT_ACT_COUNT; a++) {
        if (s.inj_left[a] > 0) {
            s.inj_active |= 1u << a;
            s.inj_left[a]--;
        }
    }

    s.touch_edge = 0;
    if ((s.held & KEY_TOUCH) && !(s.suppress & KEY_TOUCH)) {
        hidTouchRead(&tp);
        s.tx = tp.px;
        s.ty = tp.py;
        s.touch_edge = (s.down & KEY_TOUCH) != 0;
    }
}

unsigned plat_input_held(void)
{
    u32 keys;
    unsigned held = 0;
    int a, dx = 0, dy = 0;

    ensure_up();
    keys = s.held & ~s.suppress;
    for (a = 0; a < BUTTON_ACTIONS; a++) {
        int ctl = s.map[a];
        if (ctl != PLAT_CTL_NONE && (keys & k_ctl_key[ctl])) held |= k_action_mask[a];
    }
    /* Directions, each axis on its own so diagonals work: a held D-pad arm decides the axis, otherwise
     * the Circle Pad beyond the dead zone does. */
    if (!s.suppress_cpad) {
        if (s.cx > CPAD_DEAD) dx = 1; else if (s.cx < -CPAD_DEAD) dx = -1;
        if (s.cy > CPAD_DEAD) dy = -1; else if (s.cy < -CPAD_DEAD) dy = 1; /* screen sense: down = +1 */
    }
    if (keys & KEY_DLEFT) dx = -1; else if (keys & KEY_DRIGHT) dx = 1;
    if (keys & KEY_DUP) dy = -1; else if (keys & KEY_DDOWN) dy = 1;
    if (dy < 0) held |= k_action_mask[PLAT_ACT_UP];
    if (dy > 0) held |= k_action_mask[PLAT_ACT_DOWN];
    if (dx < 0) held |= k_action_mask[PLAT_ACT_LEFT];
    if (dx > 0) held |= k_action_mask[PLAT_ACT_RIGHT];
    for (a = 0; a < PLAT_ACT_COUNT; a++)
        if (s.inj_active & (1u << a)) held |= k_action_mask[a];
    return held;
}

/* Each press is reported once: the game can run two logical frames on one scan (Menu_ModuleFrame catches up
 * when behind), and a press must not be captured twice. Calling it once and ignoring the result drops this
 * frame's presses, as the PC flushed its keyboard buffer when the capture began. */
int plat_input_capture(void)
{
    u32 down = s.down & ~s.suppress & ~s.capture_used;
    int c;
    s.capture_used |= s.down;
    for (c = PLAT_CTL_A; c < PLAT_CTL_COUNT; c++) {
        if (!bindable(c)) continue;
        if (c >= PLAT_CTL_CSTICK_UP && !plat_input_is_new3ds()) continue;
        if (down & k_ctl_key[c]) return c;
    }
    return PLAT_CTL_NONE;
}

int plat_input_touch_pressed(int *x, int *y)
{
    if (!s.touch_edge) return 0;
    s.touch_edge = 0; /* one edge per scan, even if the UI draws twice before the next poll */
    if (x) *x = s.tx;
    if (y) *y = s.ty;
    return 1;
}

unsigned plat_input_hid_held(void) { return s.held; }

/* ---- controls.cfg (24 bytes) ----
 *   0  "F73I"
 *   4  u8 version 1, u8 mode (0 Normal, 1 Customize), u8 count 14, u8 0
 *   8  14 PlatControl bytes, the custom map in PlatAction order
 *   22 u16 little-endian sum of bytes 0..21 */

static unsigned cfg_sum(const unsigned char *b)
{
    unsigned sum = 0;
    int i;
    for (i = 0; i < CFG_SIZE - 2; i++) sum += b[i];
    return sum & 0xFFFF;
}

static void cfg_hex(const unsigned char *b, char *out)
{
    int i;
    for (i = 0; i < CFG_SIZE; i++) sprintf(out + i * 2, "%02x", b[i]);
}

static void cfg_path(char *out, unsigned cap) { snprintf(out, cap, "%scontrols.cfg", plat_root_dir()); }

int plat_input_save(int customMode)
{
    unsigned char b[CFG_SIZE];
    char path[128], hex[CFG_SIZE * 2 + 1];
    unsigned sum;
    FILE *f;
    int ok;

    ensure_up();
    memcpy(b, "F73I", 4);
    b[4] = CFG_VERSION;
    b[5] = customMode ? 1 : 0;
    b[6] = PLAT_ACT_COUNT;
    b[7] = 0;
    memcpy(b + 8, s.map, PLAT_ACT_COUNT);
    sum = cfg_sum(b);
    b[22] = (unsigned char)(sum & 0xFF);
    b[23] = (unsigned char)(sum >> 8);
    cfg_path(path, sizeof path);
    f = fopen(path, "wb");
    ok = f && fwrite(b, 1, CFG_SIZE, f) == CFG_SIZE;
    if (f && fclose(f) != 0) ok = 0;
    if (!ok) {
        plat_log("input: controls.cfg write failed");
        return 0;
    }
    cfg_hex(b, hex);
    plat_log("input: saved controls.cfg %s", hex);
    return 1;
}

/* Applies the stored map whatever the mode and reports the mode: InputConfig_LoadFromFile keeps the map
 * as the saved custom map and switches to the default one for Normal. */
int plat_input_load(int *customMode)
{
    unsigned char b[CFG_SIZE + 1], m[PLAT_ACT_COUNT];
    char path[128], hex[CFG_SIZE * 2 + 1];
    size_t n;
    FILE *f;

    ensure_up();
    if (customMode) *customMode = 0;
    cfg_path(path, sizeof path);
    f = fopen(path, "rb");
    if (!f) {
        plat_input_default_map(m);
        plat_input_set_map(m);
        plat_log("input: controls.cfg missing");
        return 0;
    }
    n = fread(b, 1, sizeof b, f);
    fclose(f);
    if (n != CFG_SIZE || memcmp(b, "F73I", 4) != 0 || b[4] != CFG_VERSION || b[5] > 1 || b[6] != PLAT_ACT_COUNT ||
        b[7] != 0 || (unsigned)(b[22] | b[23] << 8) != cfg_sum(b) || !map_valid(b + 8)) {
        plat_input_default_map(m);
        plat_input_set_map(m);
        plat_log("input: controls.cfg invalid");
        return 0;
    }
    plat_input_set_map(b + 8);
    if (customMode) *customMode = b[5];
    cfg_hex(b, hex);
    plat_log("input: controls.cfg loaded %s", hex);
    return 1;
}
