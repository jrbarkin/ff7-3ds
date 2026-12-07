// src/lib/src/graphics/directx.cpp
// Original: C:\lib\src\graphics\directx.cpp
// Contents: Creates and destroys the engine context and game window, enumerates DirectDraw and
//   Direct3D drivers and devices, and manages surfaces and engine error reporting.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/api/file.h"
#include "lib/codegen.h"
#include "lib/api/graphics.h"
#include "lib/api/list.h"
#include "lib/api/mem.h"
#include "lib/api/stack.h"
#include "lib/types/graphics.h"
#include "lib/types/stack.h"
#include "lib/types/list.h"
#include "lib/types/polygon.h"
#include "lib/enums/graphics.h"
#include "lib/enums/win32.h"
#include "platform.h"
#include "gfx_native.h"
#include "lib/crt.h"
#include "lib/com_abi.h"

struct GfxEngineContext;
struct GfxDirectDrawDriverCaps;

extern "C" {
// clang-format off
// GLOBAL: FF7 0x0090d268
int g_GfxBitDepths[5] = {16, 32, 8, 24, 0};
// directx.cpp's literal stream in retail order: the code literals up to InitGraphicsDevice's 0x818 check
// (0x0090D288..0x0090DB03), then "HW" and "SW", g_GfxDriverTypeNames's initializer literals, then the rest. Each literal
// ahead of "HW" is returned by a static __inline function, a parse-time unit ahead of the table; under /Ob1 the call
// expands to the plain operand.
static __inline char *DirectXLit_AppLog(void)
{
    // STRING: FF7 0x0090d288
    return "APP.LOG";
}
static __inline char *DirectXLit_SourcePath_1(void)
{
    // STRING: FF7 0x0090d290
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_PercentS(void)
{
    // STRING: FF7 0x0090d2b0
    return "%s";
}
static __inline char *DirectXLit_PathJoin(void)
{
    // STRING: FF7 0x0090d2b4
    return "%s/%s";
}
static __inline char *DirectXLit_SourcePath_2(void)
{
    // STRING: FF7 0x0090d2bc
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_WmClose(void)
{
    // STRING: FF7 0x0090d2dc
    return "WM_CLOSE \n";
}
static __inline char *DirectXLit_WmQuit(void)
{
    // STRING: FF7 0x0090d2e8
    return "WM_QUIT \n";
}
static __inline char *DirectXLit_RequestedBitsPerPixel(void)
{
    // STRING: FF7 0x0090d2f4
    return "Requested bits per pixel (%d) doesn't match desktop bits per pixel (%d)";
}
static __inline char *DirectXLit_Error(void)
{
    // STRING: FF7 0x0090d33c
    return "ERROR";
}
static __inline char *DirectXLit_LineS(void)
{
    // STRING: FF7 0x0090d344
    return "%s\n";
}
static __inline char *DirectXLit_IndentedLineS(void)
{
    // STRING: FF7 0x0090d348
    return "  %s\n";
}
static __inline char *DirectXLit_Default(void)
{
    // STRING: FF7 0x0090d350
    return "DEFAULT";
}
static __inline char *DirectXLit_DefaultClass(void)
{
    // STRING: FF7 0x0090d358
    return "DEFAULT CLASS";
}
static __inline char *DirectXLit_SourcePath_3(void)
{
    // STRING: FF7 0x0090d368
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_4(void)
{
    // STRING: FF7 0x0090d388
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_5(void)
{
    // STRING: FF7 0x0090d3a8
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_6(void)
{
    // STRING: FF7 0x0090d3c8
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_7(void)
{
    // STRING: FF7 0x0090d3e8
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_8(void)
{
    // STRING: FF7 0x0090d408
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_LineSS(void)
{
    // STRING: FF7 0x0090d428
    return "%s%s\n";
}
static __inline char *DirectXLit_SourcePath_9(void)
{
    // STRING: FF7 0x0090d430
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_10(void)
{
    // STRING: FF7 0x0090d450
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_11(void)
{
    // STRING: FF7 0x0090d470
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_12(void)
{
    // STRING: FF7 0x0090d490
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_TwoSpaces_1(void)
{
    // STRING: FF7 0x0090d4b0
    return "  ";
}
static __inline char *DirectXLit_DdModeWH(void)
{
    // STRING: FF7 0x0090d4b4
    return "DD MODE: W %d H %d P %d RGB %d BPP %d \n";
}
static __inline char *DirectXLit_DisplayModeMatch(void)
{
    // STRING: FF7 0x0090d4dc
    return "DISPLAY MODE MATCH \n";
}
static __inline char *DirectXLit_SourcePath_13(void)
{
    // STRING: FF7 0x0090d4f4
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_14(void)
{
    // STRING: FF7 0x0090d514
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_15(void)
{
    // STRING: FF7 0x0090d534
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_16(void)
{
    // STRING: FF7 0x0090d554
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_17(void)
{
    // STRING: FF7 0x0090d574
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_18(void)
{
    // STRING: FF7 0x0090d594
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_TwoSpaces_2(void)
{
    // STRING: FF7 0x0090d5b4
    return "  ";
}
static __inline char *DirectXLit_SourcePath_19(void)
{
    // STRING: FF7 0x0090d5b8
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_20(void)
{
    // STRING: FF7 0x0090d5d8
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_21(void)
{
    // STRING: FF7 0x0090d5f8
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_22(void)
{
    // STRING: FF7 0x0090d618
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_23(void)
{
    // STRING: FF7 0x0090d638
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_PaletteBitsRgba(void)
{
    // STRING: FF7 0x0090d658
    return "  PALETTE %d BITS %d RGBA %d:%d:%d:%d \n";
}
static __inline char *DirectXLit_MatrixInitialize(void)
{
    // STRING: FF7 0x0090d680
    return "MATRIX INITIALIZE \n";
}
static __inline char *DirectXLit_SourcePath_24(void)
{
    // STRING: FF7 0x0090d694
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_InitializeDdD3dStart(void)
{
    // STRING: FF7 0x0090d6b4
    return "INITIALIZE DD/D3D START \n";
}
static __inline char *DirectXLit_SourcePath_25(void)
{
    // STRING: FF7 0x0090d6d0
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_26(void)
{
    // STRING: FF7 0x0090d6f0
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_27(void)
{
    // STRING: FF7 0x0090d710
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_28(void)
{
    // STRING: FF7 0x0090d730
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_29(void)
{
    // STRING: FF7 0x0090d750
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_30(void)
{
    // STRING: FF7 0x0090d770
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_31(void)
{
    // STRING: FF7 0x0090d790
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_32(void)
{
    // STRING: FF7 0x0090d7b0
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_Hal(void)
{
    // STRING: FF7 0x0090d7d0
    return "HAL \n";
}
static __inline char *DirectXLit_Hel(void)
{
    // STRING: FF7 0x0090d7d8
    return "HEL \n";
}
static __inline char *DirectXLit_SourcePath_33(void)
{
    // STRING: FF7 0x0090d7e0
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_DirectDraw2(void)
{
    // STRING: FF7 0x0090d800
    return "DIRECT DRAW 2 \n";
}
static __inline char *DirectXLit_SourcePath_34(void)
{
    // STRING: FF7 0x0090d810
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_TotalFree(void)
{
    // STRING: FF7 0x0090d830
    return "TOTAL %d FREE %d \n";
}
static __inline char *DirectXLit_SourcePath_35(void)
{
    // STRING: FF7 0x0090d844
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_36(void)
{
    // STRING: FF7 0x0090d864
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_37(void)
{
    // STRING: FF7 0x0090d884
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_NoRequestedDisplayModes(void)
{
    // STRING: FF7 0x0090d8a4
    return "NO REQUESTED DISPLAY MODES SUPPORTED \n";
}
static __inline char *DirectXLit_SourcePath_38(void)
{
    // STRING: FF7 0x0090d8cc
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_ExclusiveMode(void)
{
    // STRING: FF7 0x0090d8ec
    return "EXCLUSIVE MODE \n";
}
static __inline char *DirectXLit_SourcePath_39(void)
{
    // STRING: FF7 0x0090d900
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_40(void)
{
    // STRING: FF7 0x0090d920
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_DirectDrawNoHardware(void)
{
    // STRING: FF7 0x0090d940
    return "DIRECT DRAW: NO HARDWARE \n";
}
static __inline char *DirectXLit_SourcePath_41(void)
{
    // STRING: FF7 0x0090d95c
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_DdFrontSurface(void)
{
    // STRING: FF7 0x0090d97c
    return "DD FRONT SURFACE \n";
}
static __inline char *DirectXLit_SourcePath_42(void)
{
    // STRING: FF7 0x0090d990
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_43(void)
{
    // STRING: FF7 0x0090d9b0
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_DdBackSurface(void)
{
    // STRING: FF7 0x0090d9d0
    return "DD BACK SURFACE \n";
}
static __inline char *DirectXLit_SourcePath_44(void)
{
    // STRING: FF7 0x0090d9e4
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_45(void)
{
    // STRING: FF7 0x0090da04
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_46(void)
{
    // STRING: FF7 0x0090da24
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_47(void)
{
    // STRING: FF7 0x0090da44
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_48(void)
{
    // STRING: FF7 0x0090da64
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_49(void)
{
    // STRING: FF7 0x0090da84
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_50(void)
{
    // STRING: FF7 0x0090daa4
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_51(void)
{
    // STRING: FF7 0x0090dac4
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
static __inline char *DirectXLit_SourcePath_52(void)
{
    // STRING: FF7 0x0090dae4
    return "C:\\lib\\src\\graphics\\directx.cpp";
}
// GLOBAL: FF7 0x0090d280
char *g_GfxDriverTypeNames[2] = {
    // STRING: FF7 0x0090db04
    "HW",
    // STRING: FF7 0x0090db08
    "SW"};
// GLOBAL: FF7 0x00db2af0
unsigned char g_GfxDriverCapsBuffer[200] = {0};
// GLOBAL: FF7 0x00db2bb8
struct GfxEngineContext *g_pGfxEngineContext = 0;
// GLOBAL: FF7 0x00db2bbc
unsigned char g_GfxPrimaryDriverFlag[4] = {0};
// The seam to file.cpp's .bss (D1: the left TU's): the shadow COMMON 0xDB2BC0 resolves to this definition (its marker
char g_DirectDrawEnumDevicePrefix[1] = {0};
unsigned char g_bssPad_00db2bc4[4] = {0};
// clang-format on

#pragma intrinsic(memset)

/* PORT: the window-system imports (MessageBoxA, RegisterClassA, CreateWindowExA, GetDC, ...) are gone: the 3DS
 * has no window. DirectDraw and Direct3D objects come from port/3ds/gfx_com.cpp. */
extern "C" {
void *Gfx3dsCreateDirectDraw(void);
void *Gfx3dsCreateDirect3D(void);
void *Gfx3dsDirect3D2Of(void *d3d);
void *Gfx3dsCreateDevice1(void);
void Gfx3dsEnumTextureFormats(int (*cb)(void *desc, int arg), int arg);
}
typedef struct GfxWindowClassRec {
    int e[10];
} GfxWindowClass;
// Original caller supplies two DWORDs; the callee only reads the first.
extern void __cdecl Gfx_DestroyPresetStateTable(int arg1, int unused); // src/lib/src/graphics/dx_rendi.cpp

/* PORT: DirectDrawCreate/DirectDrawEnumerateA and the IID_* GUIDs are gone (see gfx_com.cpp). */

/*
 * Initializes application descriptor with zeroed fields and default size.
 */
// FUNCTION: FF7 0x006763f0
void __cdecl InitAppDescriptor(GfxAppDescriptor *descriptor)
{
    ZeroFillMemory32(8, descriptor);
    descriptor->debugLogEnabled = 1;
    descriptor->logFileName = (int)(DirectXLit_AppLog());
}

/*
 * Allocates and initializes the main engine context structure.
 */
// FUNCTION: FF7 0x00676416
void *__cdecl AllocEngineContext(GfxAppDescriptor *descriptor)
{
    GfxEngineContext *pEngine;
    char cwd[200];

    pEngine = (GfxEngineContext *)(GameHeapAlloc(1, 2720,

                           DirectXLit_SourcePath_1(), 56));
    if (pEngine != 0) {
        pEngine->activeA = 1;
        pEngine->activeB = 1;
        sprintf((char *)&g_GfxDriverCapsBuffer,

                DirectXLit_PercentS(), (char *)descriptor->logFileName);
        /* PORT: the log lives in the app's sdmc: folder (retail used the current directory). */
        sprintf((char *)&g_GfxDriverCapsBuffer, "%s%s", plat_root_dir(), (char *)descriptor->logFileName);
        if (descriptor != 0) {
            pEngine->activeB = descriptor->debugLogEnabled;
            if (descriptor->debugLogEnabled != 0) {
                pEngine->debugLogTarget = Gfx_CreateDebugLogTargetTruncating((int)&g_GfxDriverCapsBuffer);
            }
        }
        pEngine->tscFrequency = Timer_CalibrateTscFrequency(&pEngine->tscCalibration);
        pEngine->fov = 90.0f;
        pEngine->nearPlane = 5.0f;
        pEngine->farPlane = 2000.0f;
        pEngine->presentEnable = 1;
        pEngine->driverExportTable = (int)g_GfxDllDriverExportTable;
        pEngine->configApplied = 0;
    }
    return (void *)pEngine;
}

/*
 * Creates engine context using default descriptor parameters.
 */
// FUNCTION: FF7 0x00676549
void __cdecl CreateEngineContextFromDefaultDescriptor(void)
{
    int val[2];

    InitAppDescriptor((struct GfxAppDescriptor *)val);
    AllocEngineContext((GfxAppDescriptor *)val);
}

/*
 * Sets the active global engine context pointer.
 */
// FUNCTION: FF7 0x0067656b
void __cdecl SetEngineContext(int value)
{
    g_pGfxEngineContext = (struct GfxEngineContext *)(value);
}

/*
 * Returns the active engine context, g_pGfxEngineContext, which SetEngineContext installs
 * (App_Bootstrap and WinMain at startup; DestroyEngineContext clears it). Nearly every subsystem
 * reaches the window, the driver and the module callbacks through it; the result is null before
 * the context exists and after it is destroyed.
 */
// FUNCTION: FF7 0x00676578
struct GfxEngineContext *__cdecl GetEngineContext(void)
{
    return g_pGfxEngineContext;
}

/*
 * Converts engine context pointer to callback user parameter.
 */
// FUNCTION: FF7 0x00676582
int __cdecl EngineContextToCallbackParam(struct GfxEngineContext *context)
{
    return (int)context;
}

/*
 * Extracts engine context pointer from callback user parameter.
 */
// FUNCTION: FF7 0x0067658a
int __cdecl GetEngineContextFromCallbackParam(int value)
{
    return value;
}

/*
 * Retrieves main window handle from active engine context.
 */
// FUNCTION: FF7 0x00676592
int __cdecl GetEngineWindowHandle(void)
{
    int hwnd;
    GfxEngineContext *pEngine;

    hwnd = 0;
    pEngine = GetEngineContext();
    if (pEngine != 0) {
        hwnd = pEngine->hwnd;
    }
    return hwnd;
}

/*
 * Destroys engine context and releases its allocated memory.
 */
// FUNCTION: FF7 0x006765bd
void __cdecl DestroyEngineContext(void)
{
    GfxEngineContext *ctx;

    ctx = GetEngineContext();
    if (ctx != 0) {
        Gfx_DestroyDebugLogTarget((GfxDebugLogTarget *)(ctx->debugLogTarget));

        GameHeapFree(ctx, DirectXLit_SourcePath_2(), 146);
        SetEngineContext(0);
    }
}

/*
 * Sets the quit flag, the engine context's word +0x00, to 1 when the context is not null. The exit
 * code at +0x60 is set elsewhere (GameWindowProc, WM_QUERYENDSESSION).
 */
// FUNCTION: FF7 0x00676605
void __cdecl RequestEngineQuit(int engine)
{
    if (engine != 0) {
        ((GfxEngineContext *)engine)->quitFlag = 1;
    }
}

/*
 * PORT: GameWindowProc, the Win32 window procedure, is gone. The 3DS has no window or message queue: input
 * comes from plat_input_poll and the shell loop quits through plat_should_quit.
 */

/*
 * Opens the game window and brings the engine up in it. It registers the window class with
 * GameWindowProc as its procedure: the context's own class when customWindowClass is set,
 * otherwise style CS_VREDRAW | CS_HREDRAW | CS_DBLCLKS, the arrow cursor, a black brush and the
 * context's windowClassName. The window style is WS_POPUP in full screen and WS_POPUP |
 * WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX in a window, or the context's windowStyle when
 * customWindowStyle is set; OpenGL adds WS_CLIPSIBLINGS | WS_CLIPCHILDREN. The window
 * (WS_EX_APPWINDOW, default position) is displayWidth x displayHeight with the context's
 * windowTitle. The cursor is hidden when showCursor is 0.
 *
 * From the window's DC it stores the desktop width, height and bits per pixel. A windowed context
 * that asks for a colour depth other than the desktop's reports an error and fails; a depth of 0
 * takes the desktop's. Then it calls the active module's init callback (App_InitSubsystems, which sets up
 * the graphics device) and, when that succeeds, its enter callback (GameModeDispatcher_Enter
 * in the game).
 *
 * Returns 1 when the window exists and initialisation succeeded, else 0 (WinMain then skips the
 * message loop). In a window, AdjustWindowRect computes the outer size for the requested client
 * area, but the result is never used: the window is created at the client size, so its client
 * area is smaller than displayWidth x displayHeight by the frame and caption.
 */
// FUNCTION: FF7 0x0067692a
int __cdecl CreateGameWindow(int hInstance, GfxEngineContext *ctx)
{
    int valid;

    /* PORT: no window is created. The context keeps its sizes (640x480, 16 bits) and the 3DS top screen shows
     * that area pillarboxed to 320x240. The module callbacks run exactly as in retail: init
     * (App_InitSubsystems, which calls InitGraphicsDevice), then enter. */
    valid = 1;
    ctx->hwnd = 1; /* a non-null placeholder: nothing dereferences it */
    ctx->desktopWidth = 640;
    ctx->desktopHeight = 480;
    ctx->desktopBitsPerPixel = 16;
    if (ctx->colorDepth == 0) {
        ctx->colorDepth = ctx->desktopBitsPerPixel;
    }
    if (ctx->activeModule.init != 0) {
        if (ctx->activeModule.init(ctx) == 0) {
            valid = 0;
        } else {
            if (ctx->activeModule.enter != 0) {
                ctx->activeModule.enter(ctx);
            }
        }
    }
    return valid;
}

/*
 * Displays error message dialog and logs engine failure.
 */
// FUNCTION: FF7 0x00676c56
int __cdecl ReportEngineError(struct GfxEngineContext *ctx, char *message, char *title, int type)
{
    int result;
    char line[200];

    result = 2;
    if (ctx != 0) {
        sprintf(line,

                DirectXLit_LineS(), title);
        Gfx_DebugPrint(line);
        sprintf(line,

                DirectXLit_IndentedLineS(), message);
        Gfx_DebugPrint(line);
        /* PORT: MessageBoxA is gone; the error goes to the log. */
        plat_log("gfx: %s: %s", title, message);
        result = 1;
    }
    return result;
}

/*
 * Creates engine context with default configuration and drivers.
 */
// FUNCTION: FF7 0x00676d0b
void *__cdecl CreateEngineContextDefaults(GfxAppDescriptor *descriptor)
{
    GfxEngineContext *ctx;

    ctx = (GfxEngineContext *)AllocEngineContext(descriptor);
    if (ctx != 0) {
        ctx->displayWidth = 640;
        ctx->displayHeight = 480;
        ctx->clipLeft = 0;
        ctx->clipTop = 0;
        ctx->viewSizeX = 640;
        ctx->viewSizeY = 480;
        ctx->clipRight = ctx->clipLeft + ctx->viewSizeX - 1;
        ctx->clipBottom = ctx->clipTop + ctx->viewSizeY - 1;
        ctx->colorDepth = 0x10;
        ctx->fullScreen = 1;
        ctx->modeActive = 1;
        ctx->modeTransition = 0;
        ctx->bufferCount = 2;
        ctx->driverType = GFX_DRIVER_DIRECTX;
        ctx->use3DDevice = 1;
        ctx->modeSetupDone = 1;
        ctx->zBufferEnabled = 1;
        ctx->modeLoaded = 1;
        ctx->matrixStackSize = 32;
        ctx->windowTitle =

            DirectXLit_Default();
        ctx->windowClassName =

            DirectXLit_DefaultClass();
        ctx->activeModule.shutdown = (GameModuleCallback)RequestEngineQuit;
        ctx->presentEnable = 1;
    }
    return (void *)ctx;
}

/*
 * Creates a new engine context with the library's defaults and returns it (null when the heap
 * allocation fails); it does not make it active. The descriptor from InitAppDescriptor names the
 * debug log APP.LOG and enables it, so AllocEngineContext allocates the 0xAA0-byte context, opens
 * APP.LOG in the current directory, calibrates the timestamp counter and sets the perspective to
 * 90 degrees, near 5, far 2000. CreateEngineContextDefaults then sets a 640x480 display and
 * viewport, 16 bits per pixel, full screen, two buffers, the Direct3D driver, a Z buffer, a
 * 0x20-entry matrix stack, the title "DEFAULT" and class "DEFAULT CLASS", RequestEngineQuit as the
 * shutdown callback, and presenting enabled. App_Bootstrap, the game's caller, then applies the
 * registry settings over these (ApplyConfigToContext) and installs its own callbacks.
 */
// FUNCTION: FF7 0x00676e7e
void *__cdecl CreateEngineContext(void)
{
    GfxAppDescriptor rec;

    InitAppDescriptor(&rec);
    return CreateEngineContextDefaults(&rec);
}

/*
 * Updates per-frame timing and frame rate calculations.
 */
// FUNCTION: FF7 0x00676ea0
void __cdecl UpdateFrameTiming(struct GfxEngineContext *ctx)
{
    double elapsed;
    unsigned int diff[2];
    double excess;
    unsigned int now[2];

    // The names deliberately select the original VC5 local-slot buckets.
    ReadTimestampCounter((struct Timestamp64 *)now);
    Sub64((struct Timestamp64 *)now, &ctx->secondStart, (struct Timestamp64 *)diff);
    elapsed = CombineSplitValueToFloat((struct Timestamp64 *)diff);
    if (elapsed >= ctx->tscFrequency) {
        excess = elapsed - ctx->tscFrequency;
        *(unsigned __int64 *)&ctx->fps = *(unsigned __int64 *)&ctx->framesThisSecond;
        *(unsigned __int64 *)&ctx->framesThisSecond = 0;
        ReadTimestampCounter(&ctx->secondStart);
    }
}

/*
 * Restores lost DirectDraw surfaces and reloads textures.
 */
// FUNCTION: FF7 0x00676f2a
int __cdecl RestoreLostSurfaces(GfxEngineContext *context)
{
    int val;
    val = 0;
    if (context->driverType == GFX_DRIVER_DIRECTX) {
        if (context->primarySurface != 0) {
            if (((ComDirectDrawSurface *)context->primarySurface)->IsLost() == DDERR_SURFACELOST) {
                val |= !CheckDirectDrawResult(((ComDirectDrawSurface *)context->primarySurface)->Restore(),

                                            DirectXLit_SourcePath_3(), 634);
            }
        }
        if (context->backSurface != 0) {
            if (((ComDirectDrawSurface *)context->backSurface)->IsLost() == DDERR_SURFACELOST) {
                val |= !CheckDirectDrawResult(((ComDirectDrawSurface *)context->backSurface)->Restore(),

                                            DirectXLit_SourcePath_4(), 642);
            }
        }
        if (context->zBufferSurface != 0) {
            if (((ComDirectDrawSurface *)context->zBufferSurface)->IsLost() == DDERR_SURFACELOST) {
                val |= CheckDirectDrawResult(((ComDirectDrawSurface *)context->zBufferSurface)->Restore(),

                                           DirectXLit_SourcePath_5(), 651);
            }
        }
    }
    return val == 0;
}

/*
 * Flips back buffer or blits rendered frame to primary surface.
 */
// FUNCTION: FF7 0x00677067
void __cdecl GfxPresentBackBuffer(struct GfxEngineContext *context)
{
    /* PORT: the frame is presented by Citro3D (C3D_FrameEnd), not by flipping or blitting DirectDraw surfaces. */
    gfxn_present();
    UpdateFrameTiming(context);
}

/*
 * Formats diagnostic description text for enumerated DirectDraw driver.
 */
// FUNCTION: FF7 0x00677272
void __cdecl FormatDDEnumText(int index, int value, int buffer)
{
    sprintf((char *)buffer,
            DirectXLit_LineSS(), index, value);
}

/*
 * Allocates a new DirectDraw driver information record.
 */
// FUNCTION: FF7 0x00677290
int __cdecl AllocDDDriverRecord(void)
{
    int val;

    val = (int)GameHeapAlloc(1, 32, DirectXLit_SourcePath_9(), 768);
    return val;
}

/*
 * Releases DirectDraw driver information record and display mode list.
 */
// FUNCTION: FF7 0x006772b4
void __cdecl FreeDDDriverRecord(GfxDdDriverRecord *driverRecord)
{
    if (driverRecord != 0) {

        GameHeapFree((void *)driverRecord->driverDescription, DirectXLit_SourcePath_10(), 777);

        GameHeapFree((void *)driverRecord->driverName, DirectXLit_SourcePath_11(), 778);

        GameHeapFree(driverRecord, DirectXLit_SourcePath_12(), 779);
    }
}

/*
 * Appends DirectDraw driver record to driver linked list.
 */
// FUNCTION: FF7 0x00677307
void __cdecl AppendDDDriverRecord(int record, GfxEngineContext *holder)
{
    if (record != 0) {
        if (holder->ddDriverList == 0) {
            holder->ddDriverList = (int)CreateList((ListFreeValueFn)FreeDDDriverRecord);
        }
        ListPrependValue(record, (List *)(holder->ddDriverList));
    }
}

/*
 * Callback that processes enumerated DirectDraw display drivers.
 */
// FUNCTION: FF7 0x00677341
int __stdcall DDEnumDriversCallback(DxGuid *guid, int description, int name, int data)
{
    struct {
        int record;
        GfxEngineContext *context;
        int result;
        char text[200];
    } f; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    f.result = 1;
    if (guid != 0) {
        FormatDDEnumText((int)&g_GfxPrimaryDriverFlag, name, (int)f.text);
        Gfx_DebugPrint(f.text);
        FormatDDEnumText((int)
                             DirectXLit_TwoSpaces_1(),
                         description, (int)f.text);
        Gfx_DebugPrint(f.text);
        f.context = (GfxEngineContext *)GetEngineContextFromCallbackParam(data);
        if (f.context != 0) {
            f.record = AllocDDDriverRecord();
            if (f.record != 0) {
                *(DxGuid *)f.record = *guid;
                ((GfxDdDriverRecord *)f.record)->driverName = (int)GameHeapStrDup((char *)name);
                ((GfxDdDriverRecord *)f.record)->driverDescription = (int)GameHeapStrDup((char *)description);
                AppendDDDriverRecord(f.record, f.context);
            }
        }
    }
    return f.result;
}

/*
 * Callback that records enumerated DirectDraw display modes.
 */
// FUNCTION: FF7 0x00677446
int __stdcall DDEnumDisplayModesCallback(GfxDisplayModeDesc *desc, int data)
{
    struct {
        GfxEngineContext *context;
        char text[200];
        int mask;
        int result;
    } f;
    f.result = 1;
    f.mask = 0x100e;
    if (((desc->flags | 1) & f.mask) == f.mask) {
        sprintf(f.text,
                DirectXLit_DdModeWH(), desc->width, desc->height, desc->pitch, (desc[1].height & 0x40) != 0, desc[1].pitch);
        Gfx_DebugPrint(f.text);
        f.context = (GfxEngineContext *)GetEngineContextFromCallbackParam(data);
        if (f.context != 0) {
            (f.context->displayModeCount)++;
            if (desc->width == f.context->displayWidth && desc->height == f.context->displayHeight && (desc[1].height & 0x40) != 0 && desc[1].pitch == f.context->colorDepth) {
                (f.context->matchingDisplayModes)++;
                Gfx_DebugPrint(
                                           DirectXLit_DisplayModeMatch());
            }
        }
    }
    return f.result;
}

/*
 * Allocates a new Direct3D device capability record.
 */
// FUNCTION: FF7 0x00677569
int __cdecl AllocD3DDeviceRecord(void)
{
    int val;

    val = (int)GameHeapAlloc(1, 32, DirectXLit_SourcePath_13(), 888);
    return val;
}

/*
 * Releases Direct3D device capability record.
 */
// FUNCTION: FF7 0x0067758d
void __cdecl FreeD3DDeviceRecord(GfxD3DDeviceRecord *deviceRecord)
{
    if (deviceRecord != 0) {

        GameHeapFree((void *)deviceRecord->name, DirectXLit_SourcePath_14(), 897);

        GameHeapFree((void *)deviceRecord->description, DirectXLit_SourcePath_15(), 898);

        GameHeapFree((void *)deviceRecord->hardwareDesc, DirectXLit_SourcePath_16(), 899);

        GameHeapFree((void *)deviceRecord->softwareDesc, DirectXLit_SourcePath_17(), 900);

        GameHeapFree(deviceRecord, DirectXLit_SourcePath_18(), 902);
    }
}

/*
 * Appends Direct3D device record to device linked list.
 */
// FUNCTION: FF7 0x00677612
void __cdecl AppendD3DDeviceRecord(int record, GfxEngineContext *holder)
{
    if (record != 0) {
        if (holder->d3dDeviceList == 0) {
            holder->d3dDeviceList = (int)CreateList((ListFreeValueFn)FreeD3DDeviceRecord);
        }
        ListPrependValue(record, (List *)(holder->d3dDeviceList));
    }
}

/*
 * Callback that processes enumerated Direct3D devices and capabilities.
 */
// FUNCTION: FF7 0x00677655
int __stdcall D3DEnumDevicesCallback(DxGuid *guid, int description, int name, GfxD3DDeviceDesc *hardware, GfxD3DDeviceDesc *software, int data)
{
    struct {
        GfxD3DDeviceRecord *record;
        GfxEngineContext *context;
        int result;
        char text[200];
    } f; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    f.result = 0;
    f.result = 1;
    if (guid != 0) {
        FormatDDEnumText((int)g_DirectDrawEnumDevicePrefix, name, (int)f.text);
        Gfx_DebugPrint(f.text);
        FormatDDEnumText((int)
                             DirectXLit_TwoSpaces_2(),
                         description, (int)f.text);
        Gfx_DebugPrint(f.text);
        f.context = (GfxEngineContext *)GetEngineContextFromCallbackParam(data);
        if (f.context != 0) {
            f.record = (GfxD3DDeviceRecord *)AllocD3DDeviceRecord();
            if (f.record != 0) {
                *(DxGuid *)f.record = *guid;
                f.record->name = (int)GameHeapStrDup((char *)name);
                f.record->description = (int)GameHeapStrDup((char *)description);
                f.record->hardwareDesc = (int)GameHeapMemDup(hardware->size, hardware);
                f.record->softwareDesc = (int)GameHeapMemDup(software->size, software);
                AppendD3DDeviceRecord((int)f.record, f.context);
            }
        }
    }
    return f.result;
}

/*
 * Tests whether Direct3D device matches required capability mask.
 */
// FUNCTION: FF7 0x006777a2
int __cdecl TestD3DDeviceCapabilityMask(int mask, GfxD3DDeviceDesc *record)
{
    int result;

    result = 0;
    if (record->flags != 0 && (record->flags & mask) != 0) {
        result = 1;
    }
    return result;
}

/*
 * Checks if Direct3D device color model matches requested model.
 */
// FUNCTION: FF7 0x006777d1
int __cdecl D3DDeviceColorModelMatches(GfxD3DDeviceDesc *device, struct GfxEngineContext *config)
{
    int result;

    result = 0;
    if (TestD3DDeviceCapabilityMask(D3DDD_COLORMODEL, device) != 0) {
        switch (device->colorModel) {
        case D3DCOLOR_MONO:
            if (config->modeLoaded == 0) {
                result = 1;
            }
            break;
        case D3DCOLOR_RGB:
            if (config->modeLoaded != 0) {
                result = 1;
            }
        }
    }
    return result;
}

/*
 * Callback to select preferred Direct3D device from candidate list.
 */
// FUNCTION: FF7 0x00677836
int __cdecl D3DPickDeviceCallback(GfxD3DDeviceRecord *candidate, GfxD3DDeviceRecord **outDevice)
{
    int result;
    GfxEngineContext *ctx;
    GfxD3DDeviceDesc *model;
    int isMatch;
    GfxD3DDeviceDesc *hwDesc;

    result = 1;
    isMatch = 0;
    ctx = GetEngineContext();
    if (ctx != 0) {
        hwDesc = (GfxD3DDeviceDesc *)candidate->hardwareDesc;
        model = (GfxD3DDeviceDesc *)candidate->softwareDesc;
        if (ctx->modeSetupDone != 0) {
            if (hwDesc->flags == 0) {
                if (D3DDeviceColorModelMatches(model, ctx) != 0) {
                    isMatch = 1;
                }
            }
        } else if (hwDesc->flags != 0) {
            isMatch = 1;
        }
        if (isMatch != 0) {
            *outDevice = candidate;
            result = 0;
        }
    }
    return result;
}

/*
 * Retrieves DirectDraw surface pointer for given buffer index.
 */
// FUNCTION: FF7 0x006778c8
int __cdecl GfxGetSurfaceByIndex(int bufferIndex)
{
    GfxEngineContext *ctx;
    int surface;

    surface = 0;
    ctx = GetEngineContext();
    if (ctx != 0) {
        surface = ctx->surfaces[bufferIndex];
    }
    return surface;
}

/*
 * Retrieves current 3D rendering target DirectDraw surface.
 */
// FUNCTION: FF7 0x006778f7
int __cdecl GfxGetRenderTargetSurface(struct GfxEngineContext *context)
{
    int surface;
    int index;

    if (context->bufferCount > 1) {
        index = 1;
    } else {
        index = 0;
    }
    surface = context->surfaces[index];
    return surface;
}

/*
 * Creates Direct3D device interface from DirectDraw surface.
 */
// FUNCTION: FF7 0x0067792d
int __cdecl D3DCreateDeviceFromSurface(int surface, int iid)
{
    int result;
    result = 0;
    if (CheckDirectDrawResult(((ComUnknown *)surface)->QueryInterface((const void *)iid, &result),
                              DirectXLit_SourcePath_19(), 1091)) { /* empty first arm: lib/codegen.h */
    } else {
        result = 0;
    }
    return result;
}

/*
 * Creates Direct3D device interface using engine context.
 */
// FUNCTION: FF7 0x00677972
int __cdecl GfxCreateD3DDevice(int iid, struct GfxEngineContext *context)
{
    context->d3dDevice = D3DCreateDeviceFromSurface(GfxGetRenderTargetSurface(context), iid);
    return context->d3dDevice != 0;
}

/*
 * Creates Direct3D2 device interface from DirectDraw surface.
 */
// FUNCTION: FF7 0x006779aa
int __cdecl D3DCreateDevice2FromSurface(int iid, struct GfxEngineContext *context)
{
    int result;
    result = 0;
    if (CheckDirectDrawResult(((ComDirect3D2 *)context->direct3D2)->CreateDevice((const void *)iid, GfxGetRenderTargetSurface(context), &result),
                              DirectXLit_SourcePath_20(), 1115)) { /* empty first arm: lib/codegen.h */
    } else {
        result = 0;
    }
    return result;
}

/*
 * Creates Direct3D2 device interface using engine context.
 */
// FUNCTION: FF7 0x00677a09
int __cdecl GfxCreateD3DDevice2(int iid, struct GfxEngineContext *context)
{
    context->d3dDevice2 = D3DCreateDevice2FromSurface(iid, context);
    return context->d3dDevice2 != 0;
}

/*
 * Allocates a new texture pixel format record structure.
 */
// FUNCTION: FF7 0x00677a38
int __cdecl AllocTextureFormatRecord(void)
{
    GfxTextureFormatRecord *rec;

    rec = (GfxTextureFormatRecord *)((int)GameHeapAlloc(1, 132, DirectXLit_SourcePath_21(), 1138));
    return (int)rec;
}

/*
 * Frees a texture pixel format record structure.
 */
// FUNCTION: FF7 0x00677a5f
void __cdecl FreeTextureFormatRecord(int formatRecord)
{
    if (formatRecord != 0) {

        GameHeapFree(((GfxTextureFormatRecord *)formatRecord)->surfaceDesc, DirectXLit_SourcePath_22(), 1147);

        GameHeapFree((void *)formatRecord, DirectXLit_SourcePath_23(), 1148);
    }
}

/*
 * Compares two texture format records for sort ordering.
 */
// FUNCTION: FF7 0x00677a9c
int __cdecl CompareTextureFormatRecords(GfxTextureFormatRecord *recordA, GfxTextureFormatRecord *recordB)
{
    int result;

    result = 0;
    if (recordA->format.bitsPerPixel == recordB->format.bitsPerPixel) {
        if (recordA->format.alphaBits == recordB->format.alphaBits) {
            result = 0;
        } else if (recordA->format.alphaBits < recordB->format.alphaBits) {
            result = 0xFFFFFFFF;
        } else {
            result = 1;
        }
    } else if (recordA->format.bitsPerPixel < recordB->format.bitsPerPixel) {
        result = 0xFFFFFFFF;
    } else {
        result = 1;
    }
    return result;
}

/*
 * Inserts texture format record into sorted linked list.
 */
// FUNCTION: FF7 0x00677b11
void __cdecl InsertTextureFormatRecord(GfxTextureFormatRecord *formatRecord, GfxEngineContext *context)
{
    if (context->textureFormatList == 0) {
        context->textureFormatList = (int)CreateList(FreeTextureFormatRecord);
    }
    ListInsertSortedByCompare((ListCompareFn)CompareTextureFormatRecords, (int)formatRecord, (List *)(context->textureFormatList));
}

/*
 * Callback that records enumerated Direct3D texture pixel formats.
 */
// FUNCTION: FF7 0x00677b53
int __stdcall D3DEnumTextureFormatsCallback(GfxTextureSurfaceDesc *desc, int data)
{
    struct {
        int allocated;
        GfxTextureFormatRecord *record;
        int context;
    } f; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    if (data != 0) {
        f.context = GetEngineContextFromCallbackParam(data);
        if (f.context != 0) {
            f.allocated = AllocTextureFormatRecord();
            f.record = (GfxTextureFormatRecord *)f.allocated;
            if (f.record != 0) {
                f.record->surfaceDesc = GameHeapMemDup(desc->size, desc);
                PixelFormatFromDDPixelFormat((GfxDdPixelFormat *)&desc->pixelFormatSize, &f.record->format);
                InsertTextureFormatRecord(f.record, (GfxEngineContext *)f.context);
            }
            f.record = 0;
        }
    }
    return 1;
}

/*
 * Logs diagnostic information for texture pixel format.
 */
// FUNCTION: FF7 0x00677bd8
int __cdecl LogTextureFormatRecord(GfxTextureFormatRecord *record)
{
    struct {
        char text[200];
        int result;
    } f;
    f.result = 1;
    if (record != 0) {
        sprintf(f.text,
                DirectXLit_PaletteBitsRgba(), record->format.palettized, record->format.bitsPerPixel, record->format.redBits, record->format.greenBits, record->format.blueBits, record->format.alphaBits);
        Gfx_DebugPrint(f.text);
    }
    return f.result;
}

/*
 * Checks whether requested Z-buffer bit depth is supported.
 */
// FUNCTION: FF7 0x00677c42
int __cdecl ZBufferDepthSupported(int bitDepth, int zCaps)
{
    int supported;

    supported = 0;
    /* Numeric colour depth in bits per pixel. */
    switch (bitDepth) {
    case GFX_BPP_8:
        if ((zCaps & DDBD_8) != 0) {
            supported = 1;
        }
        break;
    case GFX_BPP_16:
        if ((zCaps & DDBD_16) != 0) {
            supported = 1;
        }
        break;
    case GFX_BPP_24:
        if ((zCaps & DDBD_24) != 0) {
            supported = 1;
        }
        break;
    case GFX_BPP_32:
        if ((zCaps & DDBD_32) != 0) {
            supported = 1;
        }
    }
    return supported;
}

/*
 * Selects best supported Z-buffer bit depth from surface caps.
 */
// FUNCTION: FF7 0x00677cff
int __cdecl PickZBufferDepth(int desc)
{
    struct {
        unsigned index;
        unsigned depth;
    } f; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    f.index = 0;
    do {
        f.depth = g_GfxBitDepths[f.index];
        if (ZBufferDepthSupported(f.depth, desc)) {
            break;
        }
        f.index++;
    } while (f.depth > 0);
    return f.depth;
}

/*
 * Initializes Direct3D device description structure size.
 */
// FUNCTION: FF7 0x00677d45
void __cdecl D3DDeviceDescInit(GfxD3DDeviceDesc *desc)
{
    memset((void *)desc, 0, 0xCC);
    desc->size = 204;
    desc->triCapsSize = 56;
    desc->lineCapsSize = 56;
    desc->transformCapsSize = 8;
    desc->lightingCapsSize = 16;
}

/*
 * Initializes DirectDraw surface description structure size.
 */
// FUNCTION: FF7 0x00677d89
void __cdecl DDSurfaceDescInit(GfxTextureSurfaceDesc *desc)
{
    memset(desc, 0, 0x6C);
    desc->size = 108;
    desc->pixelFormatSize = 32;
}

/*
 * Stub callback for graphics driver initialization.
 */
// FUNCTION: FF7 0x00677daf
int __cdecl GfxDriverInitStub(void)
{
    return 1;
}

/*
 * Stub callback for graphics driver cleanup.
 */
// FUNCTION: FF7 0x00677db9
void __cdecl GfxDriverCleanupStub(void)
{
    /* The original is empty. Its whole body is
       `55 8b ec 5d c3` -- 5 bytes at 0x00677db9,
       push/mov/pop/ret plus alignment padding.
       The C body is empty, as in retail. */
}

/*
 * Initializes graphics rendering resources, viewports, and materials.
 */
// FUNCTION: FF7 0x00677dbe
int __cdecl GfxInitRenderResources(struct GfxEngineContext *context)
{
    int idx;
    MatrixStack *matrixStackPtr;
    int result;
    int blockCount;
    int bucketCount;
    int depthRange;
    int entIndex;

    result = 0;
    if (context != 0) {
        context->polygonSetList = (int)CreateList((ListFreeValueFn)D3DListNoopCallback);
        context->presetPolygonSets = Gfx_CreatePresetPolygonSetTable(context);
        Gfx_BuildPresetHundreds(context);
        D3DSetupDevicePolygonSets(context);
        context->statsRecord = (GfxStatsRecord *)Gfx_StatsCreateRecord();
        context->frameStatsRecord = Gfx_StatsCreateRecord();
        ZeroFillMemory32(252, (void *)context->frameStatsRecord);
        context->fileRegistry = FileRegistryCreate((int)FileFreeRecordCallback);
        Gfx_DebugPrint(DirectXLit_MatrixInitialize());
        if (context->matrixStackSize > 0) {
            matrixStackPtr = (MatrixStack *)(MatrixStack_Create(context->matrixStackSize));
            if (matrixStackPtr != 0) {
                context->matrixStack = (int)matrixStackPtr;
                for (idx = 0; idx < matrixStackPtr->capacity; idx++) {
                    ((int *)(matrixStackPtr->entries))[idx] = Gfx_AllocIdentityMatrix4x4();
                }
            }
            matrixStackPtr = (MatrixStack *)(MatrixStack_Create(context->matrixStackSize));
            if (matrixStackPtr != 0) {
                context->matrixStack2 = (int)matrixStackPtr;
                for (idx = 0; idx < matrixStackPtr->capacity; idx++) {
                    ((int *)(matrixStackPtr->entries))[idx] = Gfx_AllocIdentityMatrix4x4();
                }
            }
        }
        context->cameraMatrix = Gfx_AllocIdentityMatrix4x4();
        blockCount = 2048;
        depthRange = 0x10000;
        bucketCount = 512;
        context->depthSortQueue = Gfx_CreateSortedDrawQueue(blockCount, depthRange, bucketCount);
        context->drawPool = Gfx_CreateDrawPool(512);
        context->renderObjectBank = Gfx_CreatePrimitiveMeshBank(50, 256, 50, 256, (int)context);
        context->renderResourceTable = MatrixStack_Create(20);
        if (context->renderResourceTable != 0) {
            for (entIndex = 0; entIndex < ((MatrixStack *)(context->renderResourceTable))->capacity; entIndex++) {

                ((int *)(((MatrixStack *)(context->renderResourceTable))->entries))[entIndex] = (int)GameHeapAlloc(1, 30, DirectXLit_SourcePath_24(), 1440);
                if (((int *)(((MatrixStack *)(context->renderResourceTable))->entries))[entIndex] != 0) {
                    SetIdentityPsxMatrix((PsxMatrix *)((((int *)(((MatrixStack *)(context->renderResourceTable))->entries))[entIndex])));
                }
            }
        }
        ReadTimestampCounter(&context->secondStart);
        context->nodeList = CreateBlockHeapNodeList(100);
        result = 1;
    }
    return result;
}

/*
 * Brings up the graphics driver the context's driverType selects and leaves a cleared screen.
 * Returns nonzero on success; on 0 App_InitSubsystems skips the rest of the game's setup and
 * CreateGameWindow fails.
 *
 * 1. Binds the driver ops table: Direct3D (GfxBindDriverOpsD3D, setupFlags DirectDraw and
 *    Direct3D), software (GfxBindDriverOpsDDrawBlit, setupFlags DirectDraw only, no 3D
 *    surfaces), a driver DLL (its procedure) or OpenGL (Gl_BindDriverOps). The last two set no
 *    setupFlags here and start with status 1 (the DLL only when it has a procedure). No ops
 *    table, or an unknown type, returns 0.
 * 2. DirectDraw (GFX_SETUP_DIRECTDRAW): with modeActive 0 (the registry picks a non-primary display
 *    device) it forces full screen, uses the GUID of the first enumerated secondary driver and
 *    also switches the primary display to the requested mode. It creates the DirectDraw object,
 *    logs the HAL/HEL caps and free video memory, queries IDirectDraw2, enumerates display modes
 *    and Direct3D devices, and takes exclusive full-screen access and the displayWidth x
 *    displayHeight x colorDepth mode (failure to set the mode returns 0), or normal access in a
 *    window. Without DirectDraw hardware, or with modeTransition set, the primary surface is in
 *    system memory instead of video memory. It gets bufferCount (clamped to 1..3) buffers as a
 *    flip chain in full screen; in a window it gets a clipper and bufferCount - 1 separate
 *    off-screen back surfaces.
 * 3. Direct3D (GFX_SETUP_DIRECT3D): picks a device (D3DPickDeviceCallback), creates a Z buffer at the
 *    display size with the requested depth or one the device supports (PickZBufferDepth), in
 *    system memory for the software device description (modeSetupDone set) or video memory for
 *    the hardware one, then the device, its caps and texture formats, the Direct3D 5 device when
 *    useDirect3D5 is set, both viewports and the material.
 * 4. A lock/unlock test of the back surface, the colour ramp tables in rampBlock
 *    (Blit_BuildColorRampTables), the driver's init slot, a full-screen viewport, a black
 *    background, clear, present, clear, and GfxInitRenderResources (pools, queues, matrix stacks,
 *    the render-object bank).
 *
 * The status is set to 1 only inside the back-buffer loops, so with bufferCount 1 the Direct3D and
 * software drivers skip steps 3 and 4 and the function returns 0. A failed exclusive cooperative
 * level is logged and ignored: the display mode is then not set and initialisation goes on.
 */
// FUNCTION: FF7 0x0067806e
int __cdecl InitGraphicsDevice(GfxEngineContext *context)
{
    GfxClearColorBgra bgColor;
    GfxD3DViewport viewport2Data;
    GfxD3DScaledViewport viewportData;
    GfxTextureSurfaceDesc primaryDesc;
    GfxTextureSurfaceDesc zSurfaceDesc;
    GfxDriverOps *driverObject;
    int attachCaps;
    int bufferIndex;
    int initStatus;
    int ok;

    Gfx_DebugPrint(
                               DirectXLit_InitializeDdD3dStart());
    initStatus = 0;
    if (context != 0) {
        /* PORT: the 3DS has one driver, the Citro3D one that gfx_com.cpp / gfx_c3d.cpp implement beneath the
         * decomp's Direct3D 5 path. It is bound whatever driverType the config asked for, and DirectDraw,
         * Direct3D, OpenGL and driver DLLs are never created. */
        context->driverType = GFX_DRIVER_DIRECTX;
        context->useDirect3D5 = 1;
        context->use3DDevice = 1;
        context->fullScreen = 1;
        context->modeActive = 1;
        context->modeSetupDone = 1;
        context->fallbackFlag = 0; /* the texture-cache fallback path is not used */
        if (context->bufferCount < 2) {
            context->bufferCount = 2;
        }
        if (context->bufferCount > 3) {
            context->bufferCount = 3;
        }
        if (!gfxn_init()) {
            plat_log("gfx: the Citro3D driver failed to initialise");
            return 0;
        }
        context->driverObject = GfxBindDriverOpsD3D(context);
        context->setupFlags = GFX_SETUP_DIRECTDRAW | GFX_SETUP_DIRECT3D;
        if (context->driverObject == 0) {
            return 0;
        }
        context->ddObject = (int)Gfx3dsCreateDirectDraw();
        context->ddObject2 = context->ddObject;
        ((ComUnknown *)(context->ddObject2))->AddRef();

        /* The primary surface, its back buffer(s) and a stand-in Z buffer. */
        DDSurfaceDescInit(&primaryDesc);
        primaryDesc.flags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
        primaryDesc.width = context->displayWidth;
        primaryDesc.height = context->displayHeight;
        primaryDesc.caps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_COMPLEX | DDSCAPS_FLIP | DDSCAPS_3DDEVICE;
        primaryDesc.backBufferCount = context->bufferCount - 1;
        ok = CheckDirectDrawResult(((ComDirectDraw *)(context->ddObject))->CreateSurface(&primaryDesc, &context->primarySurface, (int)(0)), "C:\\lib\\src\\graphics\\directx.cpp", 1826);
        if (ok == 0) {
            return 0;
        }
        DDSurfaceDescInit(&context->surfaceDescs[0]);
        CheckDirectDrawResult(((ComDirectDrawSurface *)(context->primarySurface))->GetSurfaceDesc(&context->surfaceDescs[0]), "C:\\lib\\src\\graphics\\directx.cpp", 1843);
        initStatus = 1;
        for (bufferIndex = 1; bufferIndex < context->bufferCount; bufferIndex++) {
            attachCaps = DDSCAPS_BACKBUFFER;
            if (CheckDirectDrawResult(((ComDirectDrawSurface *)(context->primarySurface))->GetAttachedSurface(&attachCaps, &context->surfaces[bufferIndex]), "C:\\lib\\src\\graphics\\directx.cpp", 1860) != 0) {
                DDSurfaceSetSrcColorKey(context->ddSurface, context->surfaces[bufferIndex]);
                DDSurfaceDescInit(&context->surfaceDescs[bufferIndex]);
                CheckDirectDrawResult(((ComDirectDrawSurface *)(context->surfaces[bufferIndex]))->GetSurfaceDesc(&context->surfaceDescs[bufferIndex]), "C:\\lib\\src\\graphics\\directx.cpp", 1870);
            } else {
                initStatus = 0;
                break;
            }
        }
        if (initStatus != 0 && context->zBufferEnabled != 0) {
            DDSurfaceDescInit(&zSurfaceDesc);
            zSurfaceDesc.flags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_ZBUFFERBITDEPTH;
            zSurfaceDesc.width = context->displayWidth;
            zSurfaceDesc.height = context->displayHeight;
            zSurfaceDesc.zBufferBitDepth = 16;
            zSurfaceDesc.caps = DDSCAPS_ZBUFFER;
            if (CheckDirectDrawResult(((ComDirectDraw *)(context->ddObject))->CreateSurface(&zSurfaceDesc, &context->zBufferSurface, (int)(0)), "C:\\lib\\src\\graphics\\directx.cpp", 2070) != 0) {
                CheckDirectDrawResult(((ComDirectDrawSurface *)(GfxGetSurfaceByIndex(1)))->AddAttachedSurface((int)(context->zBufferSurface)), "C:\\lib\\src\\graphics\\directx.cpp", 2072);
            }
        }
        if (initStatus != 0) {
            /* The Direct3D devices, viewports and texture formats. The decomp's Direct3D 5 code talks to these
             * through the COM-shaped objects of gfx_com.cpp, which draw with Citro3D. */
            context->direct3D = (int)Gfx3dsCreateDirect3D();
            ((ComUnknown *)(context->direct3D))->AddRef();
            context->direct3D2 = (int)Gfx3dsDirect3D2Of((void *)context->direct3D);
            context->d3dDevice = (int)Gfx3dsCreateDevice1();
            D3DDeviceDescInit(&context->hwDeviceDesc);
            D3DDeviceDescInit(&context->swDeviceDesc);
            /* PORT: the retail code filled these from D3DEnumDevices. The Citro3D back end blends with every
             * D3DBLEND factor (dpcTriCaps.dwSrcBlendCaps/dwDestBlendCaps at +0x74/+0x78 of the desc) and shades
             * alpha both flat and Gouraud; without them Gfx_FindBlendModeRecordD3D finds no record for any mode
             * ("BLEND MODE NOT FOUND"). */
            context->triAlphaShadeCaps = 1 | 4;
            *(int *)((char *)&context->hwDeviceDesc + 0x74) = 0x1FFF;
            *(int *)((char *)&context->hwDeviceDesc + 0x78) = 0x1FFF;
            *(int *)((char *)&context->swDeviceDesc + 0x74) = 0x1FFF;
            *(int *)((char *)&context->swDeviceDesc + 0x78) = 0x1FFF;
            initStatus = GfxCreateD3DDevice2(0, context);
            if (initStatus != 0) {
                Gfx3dsEnumTextureFormats((int (*)(void *, int))D3DEnumTextureFormatsCallback, EngineContextToCallbackParam(context));
                Gfx_DebugPrint(
                                       "TEXTURE FORMATS: \n");
                ForEachListEntry((ListVisitFn)LogTextureFormatRecord, (int)(0), (List *)(context->textureFormatList));
            }
        }
        if (initStatus != 0) {
            Gfx_DebugPrint(
                                   "VIEWPORT INITIALIZE \n");
            D3DCreateAndAttachViewport(context);
            BuildFullscreenD3DViewportData(&viewportData, context);
            SetD3DViewportData((int)(&viewportData), context);
            context->backgroundMaterial = D3DCreateMaterial(context);
            Gfx_DebugPrint(
                                   "VIEWPORT 2 INITIALIZE \n");
            D3DCreateAndAttachViewport2(context);
            BuildFullscreenD3DViewport2(&viewport2Data, context);
            SetD3DViewport2Data((int)(&viewport2Data), context);
            if (D3D5SetRenderTargetAndViewport((int)(1), (int)(1), (int)(GfxGetSurfaceByIndex(1)), (int)(context->viewport2), context) != 0) {
                initStatus = 1;
            } else {
                initStatus = 0;
            }
        }
        if (initStatus != 0) {
            context->flags |= 1; /* the driver shades alpha */
        }
        context->deviceReady = initStatus;
        if (initStatus != 0) {
            Gfx_DebugPrint(
                                   "LOCK UNLOCK TEST \n");
            if (GfxLockSurfaceCall((int)(4)) != 0) {
                GfxUnlockSurfaceCall((int)(1));
            }
        }
        if (initStatus != 0) {
            Blit_BuildColorRampTables((unsigned int *)(context->rampBlock + 0x9000), (unsigned int *)(context->rampBlock + 0x9410), (unsigned int *)(context->rampBlock + 0x9820), &context->targetFormat);
            context->rampTableR = context->rampBlock + 0x9008;
            context->rampTableG = context->rampBlock + 0x9418;
            context->rampTableB = context->rampBlock + 0x9828;
            driverObject = GetGraphicsDriverObject(context);
            initStatus = driverObject->init(context);
        }
        if (initStatus != 0) {
            bgColor.r = 0;
            bgColor.g = 0;
            bgColor.b = 0;
            bgColor.a = FLOAT_ONE_BITS;
            GfxSetViewportRect((int)(0), (int)(0), (int)(context->displayWidth), (int)(context->displayHeight), context);
            GfxSetBackgroundColorCall(&bgColor, context);
            GfxClearAllCall(context);
            PresentFrame(context);
            GfxClearAllCall(context);
        }
        if (initStatus != 0) {
            initStatus = GfxInitRenderResources(context);
        }
        Gfx_DebugPrint(
                               "INITIALIZE DD/D3D END \n");
    }
    return initStatus;
}

/*
 * Shuts down graphics rendering resources and releases buffers.
 */
// FUNCTION: FF7 0x00679633
void __cdecl GfxShutdownRenderResources(struct GfxEngineContext *context)
{
    int idx;
    MatrixStack *matrixStack;
    int j;

    DestroyBlockHeapNodeList(context->nodeList);
    Gfx_DestroySortedDrawQueue((struct GfxSortedDrawQueue *)(context->depthSortQueue));
    Gfx_FreePresetHundreds(context);
    Gfx_DestroyPresetStateTable(context->presetPolygonSets, (int)context);
    context->presetPolygonSets = 0;
    D3DReleaseDevicePolygonSets(context);
    Gfx_StatsFreeRecord(context->frameStatsRecord);
    context->frameStatsRecord = 0;
    Gfx_StatsFreeRecord((int)context->statsRecord);
    context->statsRecord = 0;
    if (context->renderResourceTable != 0) {
        for (idx = 0; idx < ((MatrixStack *)(context->renderResourceTable))->capacity; idx++) {

            // STRING: FF7 0x0090dc20
            GameHeapFree((void *)((int *)((MatrixStack *)(context->renderResourceTable))->entries)[idx], "C:\\lib\\src\\graphics\\directx.cpp", 2332);
        }
        MatrixStack_Destroy((MatrixStack *)(context->renderResourceTable));
    }
    matrixStack = (MatrixStack *)(context->matrixStack2);
    if (matrixStack != 0) {
        for (j = 0; j < matrixStack->capacity; j++) {
            Gfx_FreeMatrix4x4((void *)((int *)(matrixStack->entries))[j]);
        }
        MatrixStack_Destroy(matrixStack);
    }
    matrixStack = (MatrixStack *)(context->matrixStack);
    if (matrixStack != 0) {
        for (j = 0; j < matrixStack->capacity; j++) {
            Gfx_FreeMatrix4x4((void *)((int *)(matrixStack->entries))[j]);
        }
        MatrixStack_Destroy(matrixStack);
    }
    Gfx_FreeMatrix4x4((void *)context->cameraMatrix);
    Gfx_DestroyDrawPool(context->drawPool);
    context->drawPool = 0;
    Gfx_DestroyPrimitiveMeshBank((struct GfxPrimitiveMeshBank *)(context->renderObjectBank));
    context->renderObjectBank = 0;
    FileRegistryDestroy(context->fileRegistry);
    context->fileRegistry = 0;
    DestroyListAndNull((List **)&context->polygonSetList);
}

/*
 * Tears down what InitGraphicsDevice built, at game exit (App_Shutdown) and from the chocobo and
 * condor device wrappers. It clears the screen to black, presents, clears again, frees the render
 * resources (GfxShutdownRenderResources) and runs the driver's shutdown slot (+0x04). In full
 * screen with modeActive set it flips back to the GDI surface. It then releases the Direct3D
 * objects (context interfaces, background material, viewport, IDirect3DDevice, IDirect3D), the
 * Z buffer and the surface at +0x1D0; in full screen the primary surface (its attached back
 * buffers go with it), in a window every buffer from the last to the first; then IDirectDraw2.
 * The main DirectDraw object (when init read its full-screen display mode) and the primary-display
 * object of the modeActive 0 path get normal cooperative level and their display mode restored
 * before release. Last it destroys the DirectDraw driver, Direct3D device and texture-format
 * lists, unloads an installed driver DLL, frees the driver name and the ops table, and clears
 * initParam.
 */
// FUNCTION: FF7 0x00679864
void __cdecl ShutdownGraphicsDevice(struct GfxEngineContext *context)
{
    struct {
        int index;
        GfxDriverOps *driver;
        GfxClearColorBgra color;
    } f; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    Gfx_DebugPrint(
                           // STRING: FF7 0x0090dc40
                           "UNINITIALIZE DD \n");
    if (context != 0) {
        f.color.r = 0;
        f.color.g = 0;
        f.color.b = 0;
        f.color.a = FLOAT_ONE_BITS;
        GfxSetBackgroundColorCall(&f.color, context);
        GfxClearAllCall(context);
        PresentFrame(context);
        GfxClearAllCall(context);
        GfxShutdownRenderResources(context);
        f.driver = GetGraphicsDriverObject(context);
        f.driver->cleanup(context);
        if (context->modeActive != 0 && context->fullScreen != 0 && context->ddObject != 0)
            ((ComDirectDraw *)(context->ddObject))->FlipToGDISurface();
        D3DReleaseContextInterfaces(context);
        D3DReleaseComSlotAndClear((struct IUnknown **)&context->backgroundMaterial);
        D3DDetachViewport(context);
        if (context->d3dDevice != 0) {
            ((ComUnknown *)(context->d3dDevice))->Release();
            context->d3dDevice = 0;
        }
        if (context->direct3D != 0) {
            ((ComUnknown *)(context->direct3D))->Release();
            context->direct3D = 0;
        }
        if (context->zBufferSurface != 0) {
            ((ComUnknown *)(context->zBufferSurface))->Release();
            context->zBufferSurface = 0;
        }
        if (context->unusedComSurface != 0) {
            CheckDirectDrawResult(((ComUnknown *)(context->unusedComSurface))->Release(),
                                  // STRING: FF7 0x0090dc54
                                  "C:\\lib\\src\\graphics\\directx.cpp", 2477);
            context->unusedComSurface = 0;
        }
        if (context->fullScreen != 0) {
            if (context->primarySurface != 0) {
                CheckDirectDrawResult(((ComUnknown *)(context->primarySurface))->Release(),
                                      // STRING: FF7 0x0090dc74
                                      "C:\\lib\\src\\graphics\\directx.cpp", 2493);
                context->primarySurface = 0;
            }
        } else {
            for (f.index = context->bufferCount - 1; f.index >= 0; f.index--) {
                if (context->surfaces[f.index] != 0) {
                    CheckDirectDrawResult(((ComUnknown *)context->surfaces[f.index])->Release(),
                                          // STRING: FF7 0x0090dc94
                                          "C:\\lib\\src\\graphics\\directx.cpp", 2508);
                    context->surfaces[f.index] = 0;
                }
            }
        }
        if (context->ddObject2 != 0) {
            CheckDirectDrawResult(((ComUnknown *)(context->ddObject2))->Release(),
                                  // STRING: FF7 0x0090dcb4
                                  "C:\\lib\\src\\graphics\\directx.cpp", 2523);
            context->ddObject2 = 0;
        }
        if (context->displayModeSaved != 0 && context->ddObject != 0) {
            CheckDirectDrawResult(((ComDirectDraw *)(context->ddObject))->SetCooperativeLevel(context->hwnd, DDSCL_NORMAL),
                                  // STRING: FF7 0x0090dcd4
                                  "C:\\lib\\src\\graphics\\directx.cpp", 2536);
            CheckDirectDrawResult(((ComDirectDraw *)(context->ddObject))->RestoreDisplayMode(),
                                  // STRING: FF7 0x0090dcf4
                                  "C:\\lib\\src\\graphics\\directx.cpp", 2545);
            context->displayModeSaved = 0;
        }
        if (context->ddObject != 0) {
            ((ComUnknown *)(context->ddObject))->Release();
            context->ddObject = 0;
        }
        if (context->displayDdObject != 0) {
            if (context->displayDdModeSaved != 0) {
                CheckDirectDrawResult(((ComDirectDraw *)(context->displayDdObject))->SetCooperativeLevel(context->hwnd, DDSCL_NORMAL),
                                      // STRING: FF7 0x0090dd14
                                      "C:\\lib\\src\\graphics\\directx.cpp", 2567);
                CheckDirectDrawResult(((ComDirectDraw *)(context->displayDdObject))->RestoreDisplayMode(),
                                      // STRING: FF7 0x0090dd34
                                      "C:\\lib\\src\\graphics\\directx.cpp", 2576);
                context->displayDdModeSaved = 0;
            }
            CheckDirectDrawResult(((ComUnknown *)(context->displayDdObject))->Release(),
                                  // STRING: FF7 0x0090dd54
                                  "C:\\lib\\src\\graphics\\directx.cpp", 2589);
            context->displayDdObject = 0;
        }
        DestroyListAndNull((List **)&context->ddDriverList);
        DestroyListAndNull((List **)&context->textureFormatList);
        DestroyListAndNull((List **)&context->d3dDeviceList);
        /* PORT: no driver DLL is ever loaded (FreeLibrary is gone). */
        GameHeapFree((void *)context->driverName,
                     // STRING: FF7 0x0090dd74
                     "C:\\lib\\src\\graphics\\directx.cpp", 2616);
        GfxFreeDriverOps(context->driverObject);
        context->deviceReady = 0;
        Gfx_DebugPrint(
                               // STRING: FF7 0x0090dd94
                               "END UNINITIALIZE DD \n");
    }
}

/*
 * Locks specified DirectDraw surface for direct CPU pixel access.
 */
// FUNCTION: FF7 0x00679d12
int __cdecl GfxLockSurface(int index)
{
    struct {
        int errors;
        int rect[4];
        int flags;
        GfxSurfaceLockDesc *descriptor;
        GfxEngineContext *context;
        int special;
    } f; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    f.special = 0;
    if (index == 4) {
        index = 1;
        f.special = 1;
    }
    f.descriptor = 0;
    f.context = GetEngineContext();
    if (f.context != 0) {
        if (f.context->surfaces[index] != 0) {
            f.errors = 1;
            f.flags = 0;
            if (f.context->fullScreen != 0) {
                f.rect[0] = 0;
                f.rect[1] = 0;
                f.rect[2] = f.context->displayWidth - 1;
                f.rect[3] = f.context->displayHeight - 1;
            } else {
                f.rect[0] = 0;
                f.rect[1] = 0;
                f.rect[2] = f.context->clientWidth - 1;
                f.rect[3] = f.context->clientHeight - 1;
            }
            f.context->surfaceDescs[index].size = 108;
            f.context->surfaceDescs[index].pixelFormatSize = 32;
            f.errors = 0;
            if (f.context->fullScreen != 0) {
                if (((ComDirectDrawSurface *)f.context->primarySurface)->IsLost() == DDERR_SURFACELOST) {
                    f.errors |= CheckDirectDrawResult(((ComDirectDrawSurface *)f.context->primarySurface)->Restore(),
                                                      // STRING: FF7 0x0090ddac
                                                      "C:\\lib\\src\\graphics\\directx.cpp", 2678);
                }
            } else {
                if (((ComDirectDrawSurface *)f.context->surfaces[index])->IsLost() == DDERR_SURFACELOST) {
                    f.errors |= CheckDirectDrawResult(((ComDirectDrawSurface *)f.context->surfaces[index])->Restore(),
                                                      // STRING: FF7 0x0090ddcc
                                                      "C:\\lib\\src\\graphics\\directx.cpp", 2685);
                }
            }
            if (f.errors == 0) {
                if (CheckDirectDrawResult(((ComDirectDrawSurface *)f.context->surfaces[index])->Lock(f.rect, &f.context->surfaceDescs[index], 1, f.flags),
                                          // STRING: FF7 0x0090ddec
                                          "C:\\lib\\src\\graphics\\directx.cpp", 2698)) {
                    f.descriptor = (GfxSurfaceLockDesc *)&f.context->surfaceDescs[index];
                    f.context->targetFormat.width = f.descriptor->width;
                    f.context->targetFormat.height = f.descriptor->height;
                    f.context->targetFormat.pitch = f.descriptor->pitch;
                    f.context->targetFormat.pixels = f.descriptor->pixels;
                    if (f.special != 0)
                        PixelFormatFromDDPixelFormat((GfxDdPixelFormat *)((char *)f.descriptor + 0x48), &f.context->targetFormat);
                }
            }
        }
    }
    return (int)f.descriptor;
}

/*
 * Unlocks specified DirectDraw surface after pixel access.
 */
// FUNCTION: FF7 0x00679f6e
int __cdecl GfxUnlockSurface(int index)
{
    struct {
        GfxEngineContext *context;
        int success;
    } f; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    f.success = 0;
    f.context = GetEngineContext();
    if (f.context != 0) {
        if (f.context->surfaces[index] != 0) {
            if (CheckDirectDrawResult(((ComDirectDrawSurface *)f.context->surfaces[index])->Unlock(*(int *)((char *)&f.context->surfaceDescs[index] + 0x24)),
                                      // STRING: FF7 0x0090de0c
                                      "C:\\lib\\src\\graphics\\directx.cpp", 2731))
                f.success = 1;
        }
    }
    return f.success;
}

/*
 * Sets source color key on DirectDraw surface.
 */
// FUNCTION: FF7 0x00679fe9
int __cdecl DDSurfaceSetSrcColorKey(int value, int surface)
{
    struct {
        int key[2];
        int success;
        int flags;
    } f;
    f.success = 0;
    if (surface != 0) {
        f.flags = 0;
        f.flags |= 8;
        f.key[0] = value;
        f.key[1] = value;
        if (CheckDirectDrawResult(((ComDirectDrawSurface *)surface)->SetColorKey(f.flags, f.key),
                                  // STRING: FF7 0x0090de2c
                                  "C:\\lib\\src\\graphics\\directx.cpp", 2761)) {
            f.success = 1;
        }
    }
    return f.success;
}
} /* extern "C" */
