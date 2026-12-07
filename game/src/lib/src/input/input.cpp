// src/lib/src/input/input.cpp
// Original: C:\lib\src\input\input.cpp
// Contents: Input layer: keyboard, mouse and joystick state and buffered events. The 1998 DirectInput /
//   WinMM back end is replaced by the 3DS snapshot of port/3ds/input_3ds.c (synthesized keyboard from the
//   3DS buttons, joystick 0 from the same buttons and the circle pad, no mouse motion).

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include <string.h>
#include "lib/api/input.h"
#include "lib/types/file.h"
#include "lib/api/graphics.h"
#include "lib/types/input.h"
#include "input_state.h"
#include "platform.h"

extern "C" {

// clang-format off
struct InputEventRecord {
    unsigned long offset, data, timestamp, sequence;
};
struct InputMouseState {
    long x, y, z;
    unsigned char buttons[4];
};
// PORT: retail record layouts are kept; the DirectInput members (device pointer, DIPROPDWORD, DIDEVCAPS) and the
// WinMM JOYCAPSA/JOYINFOEX are opaque padding of the same size, unused on the 3DS.
struct InputKeyboardRecord {
    void *device;               /* +0x000 */
    unsigned char property[20]; /* +0x004 */
    unsigned char caps[44];     /* +0x018 */
    InputEventRecord event;     /* +0x044 */
    unsigned char state[256];   /* +0x054 */
    int acquired;               /* +0x154 */
    int flag158;                /* +0x158 */
};

// JOYCAPSA (404 bytes) followed by JOYINFOEX (52 bytes); only wXmax, wYmax and wNumButtons are used.
struct JoystickDevData {
    unsigned char capsHead[40]; /* wMid, wPid, szPname, wXmin */
    unsigned int wXmax;         /* +0x28 */
    unsigned int wYmin;
    unsigned int wYmax;         /* +0x30 */
    unsigned int wZmin, wZmax;
    unsigned int wNumButtons;   /* +0x3c */
    unsigned char capsTail[404 - 64];
    unsigned char info[52];
};

struct InputMouseRecord {
    void *device;               /* +0x00 */
    unsigned char property[20]; /* +0x04 */
    unsigned char caps[44];     /* +0x18 */
    InputEventRecord event;     /* +0x44 */
    InputMouseState state;      /* +0x54 */
    int acquired;               /* +0x64 */
    int flag68;                 /* +0x68 */
};
typedef char JoystickDevDataSize[(sizeof(JoystickDevData) == 456) ? 1 : -1];
typedef char InputKeyboardRecordSize[(sizeof(InputKeyboardRecord) == 0x15c) ? 1 : -1];
// GLOBAL: FF7 0x009ada90
struct InputKeyboardRecord g_InputKeyboard = {0};
unsigned char g_bssPad_009adbec[4] = {0};

// GLOBAL: FF7 0x009adbf0
struct InputMouseRecord g_InputMouse = {0};
unsigned char g_bssPad_009adc5c[4] = {0};

// GLOBAL: FF7 0x009adc60
struct JoystickDevData g_JoystickDevData = {0};

// GLOBAL: FF7 0x009ade28
struct JoystickOutput g_JoystickOutput = {0};

unsigned char g_bssPad_009ade80[64] = {0};

// GLOBAL: FF7 0x009adec0
int g_InputJoystickAvailable = 0;

// GLOBAL: FF7 0x009adec4
int g_JoystickThresholdLeft = 0;

// GLOBAL: FF7 0x009adec8
int g_JoystickThresholdRight = 0;

// GLOBAL: FF7 0x009adecc
int g_JoystickThresholdUp = 0;

// GLOBAL: FF7 0x009aded0
int g_JoystickThresholdDown = 0;

// PORT: set by DI_InputInit; stands for the IDirectInput object.
void *g_pDirectInput = 0;
// clang-format on

// Layouts follow the DX5 DIDEVICEOBJECTDATA and DIMOUSESTATE.
typedef char InputEventRecordSize[(sizeof(InputEventRecord) == 16) ? 1 : -1];
typedef char InputMouseStateSize[(sizeof(InputMouseState) == 16) ? 1 : -1];

/*
 * PORT: the retail definition lives in graphics/dx_dbg.cpp (graphics area). This weak fallback only keeps the
 * symbol defined if that file is ever left out of the build; the strong definition overrides it at link time.
 * Returns one for result zero, else zero.
 */
__attribute__((weak)) int __cdecl CheckDirectDrawResult(int result, const char *file, int line)
{
    (void)file;
    (void)line;
    return result == 0;
}

/*
 * Initializes the input subsystems: keyboard, mouse and joystick.
 * Returns 1 on success, or 0 on error.
 */
// FUNCTION: FF7 0x0041eea0
int __cdecl DI_InputInit(void *context)
{
    g_pDirectInput = (void *)1;
    if (DI_KeyboardCreate(context) != 0)
        DI_KeyboardAcquire();
    if (DI_MouseCreate(context) != 0)
        DI_MouseAcquire();
    g_InputJoystickAvailable = Joystick_Init();
    return 1;
}

/*
 * Releases the input devices.
 */
// FUNCTION: FF7 0x0041ef0e
void __cdecl DI_InputShutdown(void)
{
    DI_KeyboardUnacquire();
    DI_MouseUnacquire();
    g_pDirectInput = 0;
}

/*
 * Creates the mouse device. PORT-STUB(input): the 3DS has no mouse; the device reports no movement and no buttons.
 * Returns 1 on success, or 0 on error.
 */
// FUNCTION: FF7 0x0041ef89
int __cdecl DI_MouseCreate(void *context)
{
    memset(&g_InputMouse, 0, sizeof(g_InputMouse));
    return 1;
}

/*
 * Acquires the mouse device for input polling.
 * Returns 1 on success, or 0 on error.
 */
// FUNCTION: FF7 0x0041f0ce
int __cdecl DI_MouseAcquire(void)
{
    g_InputMouse.acquired = 1;
    return g_InputMouse.acquired;
}

/*
 * Releases acquisition of the mouse device.
 */
// FUNCTION: FF7 0x0041f110
void __cdecl DI_MouseUnacquire(void)
{
    g_InputMouse.acquired = 0;
}

/*
 * Returns the current mouse state: always zero deltas and no buttons held.
 */
// FUNCTION: FF7 0x0041f139
int __cdecl DI_MouseGetState(void)
{
    memset(&g_InputMouse.state, 0, sizeof(g_InputMouse.state));
    return (int)&g_InputMouse.state;
}

/*
 * Retrieves the next buffered mouse event. There never is one.
 */
// FUNCTION: FF7 0x0041f1c3
int __cdecl DI_MouseGetNextEvent(void)
{
    g_InputMouse.flag68 = 0;
    return 0;
}

/*
 * Flushes all pending buffered events of the mouse. Returns the number dropped (0).
 */
// FUNCTION: FF7 0x0041f23c
int __cdecl DI_MouseFlushBuffer(void)
{
    g_InputMouse.flag68 = 0;
    return 0;
}

/*
 * Checks if the mouse input buffer has overflowed. Never.
 */
// FUNCTION: FF7 0x0041f2a9
int __cdecl DI_MouseBufferOverflowed(void)
{
    return 0;
}

/*
 * Number of buffered mouse events pending: always 0.
 */
// FUNCTION: FF7 0x0041f32a
int __cdecl DI_MouseGetPendingCount(void)
{
    return 0;
}

/*
 * Creates the keyboard device: the keyboard is synthesized from the 3DS buttons by plat_input_poll.
 * Returns 1 on success, or 0 on error.
 */
// FUNCTION: FF7 0x0041f39c
int __cdecl DI_KeyboardCreate(void *context)
{
    memset(&g_InputKeyboard, 0, sizeof(g_InputKeyboard));
    return 1;
}

/*
 * Acquires the keyboard device for input polling.
 * Returns 1 on success, or 0 on error.
 */
// FUNCTION: FF7 0x0041f4f0
int __cdecl DI_KeyboardAcquire(void)
{
    g_InputKeyboard.acquired = 1;
    return g_InputKeyboard.acquired;
}

/*
 * Releases acquisition of the keyboard device.
 */
// FUNCTION: FF7 0x0041f535
void __cdecl DI_KeyboardUnacquire(void)
{
    g_InputKeyboard.acquired = 0;
}

/*
 * Reads the immediate 256-byte keyboard key state array (0x80 = down), synthesized from the 3DS buttons
 * by the default keyboard mapping (see port/3ds/input_3ds.c).
 * Returns pointer to the 256-byte keyboard state array.
 */
// FUNCTION: FF7 0x0041f55e
unsigned char *__cdecl DI_KeyboardGetState(void)
{
    memcpy(g_InputKeyboard.state, plat_input_dik_state(), sizeof(g_InputKeyboard.state));
    return g_InputKeyboard.state;
}
/*
 * Retrieves the next buffered keyboard event (offset = DIK_* code, data = 0x80 press / 0 release).
 * Returns pointer to the event if one was retrieved, or 0 if the queue is empty.
 */
// FUNCTION: FF7 0x0041f5f5
int __cdecl DI_KeyboardGetNextEvent(void)
{
    unsigned dik, data, t;
    if (plat_input_dik_pop(&dik, &data, &t) == 0)
        return 0;
    g_InputKeyboard.event.offset = dik;
    g_InputKeyboard.event.data = data;
    g_InputKeyboard.event.timestamp = t;
    g_InputKeyboard.event.sequence++;
    g_InputKeyboard.flag158 = 0;
    return (int)&g_InputKeyboard.event;
}

/*
 * Flushes all pending buffered events of the keyboard. Returns the number dropped.
 */
// FUNCTION: FF7 0x0041f678
int __cdecl DI_KeyboardFlushBuffer(void)
{
    int count = plat_input_dik_pending();
    plat_input_dik_flush();
    g_InputKeyboard.flag158 = 0;
    return count;
}

/*
 * Checks if the keyboard input buffer has overflowed. Never reported.
 */
// FUNCTION: FF7 0x0041f6e5
int __cdecl DI_KeyboardBufferOverflowed(void)
{
    return 0;
}

/*
 * Number of buffered keyboard events pending.
 */
// FUNCTION: FF7 0x0041f766
int __cdecl DI_KeyboardGetPendingCount(void)
{
    return plat_input_dik_pending();
}

/*
 * Polls joystick 0 (the 3DS buttons and circle pad / D-pad, via the per-frame snapshot).
 * Computes digital directional flags (up, down, left, right) from axis thresholds.
 * Returns pointer to g_JoystickOutput on success, or NULL if unavailable.
 */
// FUNCTION: FF7 0x0041f7d8
struct JoystickOutput *__cdecl Joystick_Poll(void)
{
    unsigned x, y, btn;
    int i;
    if (g_InputJoystickAvailable != 0) {
        plat_input_joy_state(&x, &y, &btn);
        for (i = 0; i < 16; i++)
            g_JoystickOutput.buttons[i] = btn & (1u << i);
        g_JoystickOutput.x = x;
        g_JoystickOutput.y = y;
        g_JoystickOutput.up = g_JoystickOutput.y < g_JoystickThresholdUp;
        g_JoystickOutput.down = g_JoystickOutput.y > g_JoystickThresholdDown;
        g_JoystickOutput.left = g_JoystickOutput.x < g_JoystickThresholdLeft;
        g_JoystickOutput.right = g_JoystickOutput.x > g_JoystickThresholdDown;
        return &g_JoystickOutput;
    }
    return 0;
}

/*
 * Sets up joystick 0 capabilities (0..65535 axes, 10 buttons) and the axis deadzone thresholds
 * (35% and 65% of the axis maxima). Returns 1: the 3DS pad is always present.
 */
// FUNCTION: FF7 0x0041f99e
int __cdecl Joystick_Init(void)
{
    g_JoystickDevData.wXmax = 65535;
    g_JoystickDevData.wYmax = 65535;
    g_JoystickDevData.wNumButtons = 10;
    g_JoystickThresholdLeft = (int)(g_JoystickDevData.wXmax * 0.35);
    g_JoystickThresholdRight = (int)(g_JoystickDevData.wXmax * 0.65);
    g_JoystickThresholdUp = (int)(g_JoystickDevData.wYmax * 0.35);
    g_JoystickThresholdDown = (int)(g_JoystickDevData.wYmax * 0.65);
    return 1;
}
/*
 * Returns the number of buttons reported by joystick device 0 capabilities.
 */
// FUNCTION: FF7 0x0041fa5a
int __cdecl Joystick_GetButtonCount(void)
{
    return g_JoystickDevData.wNumButtons;
}
} /* extern "C" */
