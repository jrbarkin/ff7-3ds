// src/lib/src/graphics/graphics_app_entry_point.cpp
// Original: unknown (no retail __FILE__ path names this TU)
// Contents: The Windows entry point: it bootstraps the application, creates the engine context and
//   game window, and runs the message loop.

/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/types/graphics.h"
#include "lib/codegen.h"
/* Retail WinMain entry point dispatches into App_Bootstrap and App_Shutdown. */
#include "ff7/api/main.h"
#include "lib/api/graphics.h"
#include "lib/api/mem.h"
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "platform.h"
#include "textentry_swkbd.h"
#include "exe_data.h"
extern "C" {

#pragma optimize("p", on)
// The optimize("p") pairs in this file set /Op per function, as the retail build did (lib/codegen.h, "/Op pairs").
#pragma optimize("p", off)

/*
 * The process entry point: runs the whole game from start to exit. It calls App_Bootstrap, which
 * builds the engine context and installs the game's callbacks; only when no context is active
 * does it create a default one (CreateEngineContext). It makes the context active, hands it the
 * 0xAC30-byte stack buffer `scratch` (InstallScratchArena zeroes it and points rampBlock, where
 * InitGraphicsDevice later builds the colour ramp tables, at its first 4 KB boundary) and seeds
 * rand() from the context's randomSeed, or from time() when that is 0.
 *
 * When CreateGameWindow succeeds (it also runs the init and enter callbacks), it sets
 * SPI_SCREENSAVERRUNNING (which on Windows 9x disables Ctrl+Alt+Del
 * and Alt+Tab) and loops until the context's quitFlag is set (WM_CLOSE):
 * - a waiting window message is translated and dispatched to GameWindowProc;
 * - otherwise, while a quit request is pending (pendingWindowEvent, set by Ctrl+Q in
 *   GameWindowProc), it runs the quitConfirmRun callback (the menu's quit dialog) once the window
 *   is not minimised and RestoreLostSurfaces succeeds, then clears the request;
 * - otherwise it runs one frame: frameCount += 1, ServiceModuleSwitch, the active module's frame
 *   callback (only when not minimised and RestoreLostSurfaces succeeds; tickCount counts these
 *   runs, and UpdateFrameTiming turns it into frames per second), PresentFrame unless minimised,
 *   and the frame's timestamp-counter delta into the stats record's timeF.
 * While paused or minimised it blocks in WaitMessage after each pass.
 *
 * On quit it runs the exit callback, releases every texture-cache surface, runs the shutdown
 * callback (App_Shutdown, which shuts the graphics device down), clears SPI_SCREENSAVERRUNNING,
 * destroys the window and returns the context's result as the exit code. DestroyEngineContext
 * runs in every case; the return value is 0 when the window could not be created.
 */
// FUNCTION: FF7 0x0067db30
/* PORT(shell): was `int __stdcall WinMain(...)`. The 3DS entry point runs the same sequence without
 * a window or message pump: the graphics and sound services come up first, the game loop runs while
 * the OS allows it, and the exit/shutdown callbacks run as before. */
int main(int argc, char **argv)
{
    // Names preserve VC5's stack-slot order: scratch arena, context, MSG, exit code,
    // bootstrap arguments, random seed, system-parameter output, end/start timestamps.
    int result;
    GfxEngineContext *ctx;
    /* PORT(shell): static, not a stack buffer: 0xAC30 bytes would overrun the 3DS main thread's stack. */
    static char scratch[0xAC30];
    int bootBits;
    int selBootArg;
    time_t seed;
    Timestamp64 startTime;
    Timestamp64 closingStamp;

    plat_exe_data_load(); /* PORT(data): first: the data tables are zero until it returns */
    shell_boot();
    plat_gfx_init();
    plat_ui_init();
    plat_sound_init();
    bootBits = 0;
    selBootArg = 0;
    App_Bootstrap(bootBits, selBootArg);
    result = 0;
    ctx = GetEngineContext();
    if (ctx == 0) {
        ctx = (GfxEngineContext *)CreateEngineContext();
    }
    SetEngineContext((int)ctx);
    /* PORT(shell): InstallScratchArena lives in the software rasterizer (sw.cpp), which the 3DS build
     * excludes, so its body (zero the arena, rampBlock = next 4 KB boundary) is done here. */
    memset(scratch, 0, sizeof(scratch));
    ctx->rampBlock = ((int)scratch + 0x1000) & 0xFFFFF000;
    if (ctx->randomSeed != 0) {
        srand(ctx->randomSeed);
    } else {
        time(&seed);
        srand((unsigned int)seed);
    }
    if (ctx != 0) {
        ctx->hInstance = 0;
    }
    if (ctx != 0 && CreateGameWindow(0, ctx) != 0) {
        while (ctx->quitFlag == 0 && shell_apt_running() && !plat_should_quit()) {
            if (ctx->pendingWindowEvent != 0) {
                if (ctx->minimized == 0 && RestoreLostSurfaces(ctx) != 0) {
                    if (ctx->quitConfirmRun != 0) {
                        ctx->quitConfirmRun((int)ctx);
                    }
                    ctx->pendingWindowEvent = 0;
                }
                /* PORT(shell): WaitMessage() while paused/minimised: a 3DS has no window to wait on, so
                 * the pass just yields for a frame (aptMainLoop above also blocks while the app is
                 * suspended, e.g. in the HOME menu). */
                if (ctx->paused != 0 || ctx->minimized != 0) {
                    shell_yield_frame();
                }
            } else {
                ReadTimestampCounter(&startTime);
                /* PORT(perf): per-frame timing hooks (port/3ds/perf.c); no-ops under -DPERF_OFF. */
                plat_perf_frame_begin();
                ctx->frameCount = ctx->frameCount + 1.0;
                /* PORT(textentry): the 3DS keyboard applet runs here, outside any Citro3D frame. */
                plat_textentry_service();
                plat_perf_phase_begin(PLAT_PERF_INPUT);
                plat_input_poll();
                plat_perf_phase_end(PLAT_PERF_INPUT);
                plat_perf_phase_begin(PLAT_PERF_GAME);
                ServiceModuleSwitch(ctx);
                if (ctx->minimized == 0 && RestoreLostSurfaces(ctx) != 0 && ctx->activeModule.frame != 0) {
                    ctx->activeModule.frame(ctx);
                    ctx->framesThisSecond = ctx->framesThisSecond + 1.0;
                }
                plat_perf_phase_end(PLAT_PERF_GAME);
                if (ctx->minimized == 0) {
                    PresentFrame(ctx);
                }
                plat_perf_phase_begin(PLAT_PERF_SOUND);
                plat_sound_update();
                plat_perf_phase_end(PLAT_PERF_SOUND);
#ifdef FF7_3DS_MEMDEBUG
                memdebug_check_all();
#endif
                if (ctx->paused != 0 || ctx->minimized != 0) {
                    shell_yield_frame();
                }
                ReadTimestampCounter(&closingStamp);
                if (ctx->statsRecord != 0) {
                    Sub64(&closingStamp, &startTime, &ctx->statsRecord->timeF);
                }
            }
        }
        plat_set_shutting_down(); /* PORT(shell): from here on nothing may wait on the GPU: after HOME then Close the app no longer owns it, and a wait never returns (the console froze on hardware) */
        plat_perf_shutdown(); /* final flush: the HOME-close and quit path ends here */
        if (ctx->activeModule.exit != 0) {
            ctx->activeModule.exit(ctx);
        }
        Gfx_TextureCacheReleaseAllSurfaces();
        if (ctx->activeModule.shutdown != 0) {
            ctx->activeModule.shutdown(ctx);
        }
        result = ctx->result;
    }
    DestroyEngineContext();
    plat_sound_shutdown();
    plat_ui_shutdown();
    plat_gfx_shutdown();
    plat_log("shutdown: complete");
    return result;
}
} /* extern "C" */
