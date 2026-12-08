/* Blocking GPU calls must not run once the main loop has ended (plat_set_shutting_down). After HOME then Close the app no
 * longer owns the GPU, so C3D_FrameBegin (SYNCDRAW), C3D_FrameEnd, C3D_FrameSync and C3D_RenderTargetDelete wait for
 * events that never come: the console froze on hardware with the HOME Menu stuck on our banner. Azahar never hangs
 * here, so these macros make every such call report itself instead: at shutdown it is skipped and logged once per call
 * site as "gfx: ASSERT FAILED GPU call during shutdown: ...", which tools/exit_check.py fails on (quit_title.json).
 * Planned shutdown paths skip their GPU calls with plat_shutting_down() and log nothing.
 * Include this after <citro3d.h> in every port file that calls these; `tools/exit_check.py --static` checks that. */
#ifndef FF7_3DS_GPU_GUARD_H
#define FF7_3DS_GPU_GUARD_H
#include <citro3d.h>

#ifdef __cplusplus
extern "C" {
#endif
int plat_gpu_call_at_shutdown(const char *where);
#ifdef __cplusplus
}
#endif

#define GPU_GUARD_WHERE(fn) fn " (" __FILE__ ")"
#define C3D_FrameBegin(flags) (plat_gpu_call_at_shutdown(GPU_GUARD_WHERE("C3D_FrameBegin")) ? false : C3D_FrameBegin(flags))
#define C3D_FrameEnd(flags) \
    do { if (!plat_gpu_call_at_shutdown(GPU_GUARD_WHERE("C3D_FrameEnd"))) C3D_FrameEnd(flags); } while (0)
#define C3D_FrameSync() \
    do { if (!plat_gpu_call_at_shutdown(GPU_GUARD_WHERE("C3D_FrameSync"))) C3D_FrameSync(); } while (0)
#define C3D_RenderTargetDelete(target) \
    do { if (!plat_gpu_call_at_shutdown(GPU_GUARD_WHERE("C3D_RenderTargetDelete"))) C3D_RenderTargetDelete(target); } while (0)

#endif
