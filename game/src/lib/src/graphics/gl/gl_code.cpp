// src/lib/src/graphics/gl/gl_code.cpp
// Original: C:\lib\src\graphics\gl\gl_code.cpp
// Contents: Thin wrappers over the OpenGL and Win32 calls: error checks, implementation info
//   logging, display-list handling, face culling, and the texture environment, depth, blend and
//   polygon-mode setters.
/* C++ TU (retail .cpp); extern "C" keeps C symbol linkage. */
#include "lib/types/graphics.h"
#include <windows.h>
#include <GL/gl.h>
#include <stdio.h>
#include "lib/codegen.h"
#include "lib/api/graphics.h"
#include "lib/api/mem.h"
#include "lib/enums/graphics.h"
#include "lib/crt.h"
extern "C" {

__declspec(dllimport) const unsigned char *__stdcall glGetString(unsigned int name);
__declspec(dllimport) void __stdcall glEndList(void);
__declspec(dllimport) void __stdcall glCallList(unsigned int list);
__declspec(dllimport) void __stdcall glCullFace(unsigned int mode);
__declspec(dllimport) unsigned int __stdcall glGenLists(int range);
__declspec(dllimport) void __stdcall glNewList(unsigned int list, unsigned int mode);
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glTexEnvi(unsigned int target, unsigned int pname, int param);
__declspec(dllimport) void __stdcall glDeleteLists(unsigned int list, int range);
__declspec(dllimport) void __stdcall glGetBooleanv(unsigned int pname, unsigned char *value);

/*
 * Reads GetLastError; for a nonzero code, asks FormatMessageA for an allocated
 * message, logs ERROR:, apiName and the message through Gfx_DebugPrint, frees
 * the message with LocalFree and clears the last-error code.
 */
// FUNCTION: FF7 0x006a68f0
void __cdecl Gl_LogWin32Error(const char *apiName)
{
    char *message;
    DWORD errorCode;
    errorCode = GetLastError();
    if (errorCode != 0) {
        FormatMessageA(0x1100, 0, errorCode, 0x400, (char *)&message, 0, 0);
        // STRING: FF7 0x00917214
        Gfx_DebugPrint("ERROR: ");
        Gfx_DebugPrint(apiName);
        // STRING: FF7 0x0091721c
        Gfx_DebugPrint("\n  ");
        Gfx_DebugPrint(message);
        LocalFree(message);
        SetLastError(0);
    }
}

/*
 * Consumes glGetError; for a nonzero result, logs message followed by a newline and
 * the numeric GL error through Gfx_DebugPrint. Returns silently when no GL
 * error is pending.
 */
// FUNCTION: FF7 0x006a696b
void __cdecl Gl_CheckError(const char *message)
{
    unsigned int errorCode;
    char buffer[200];
    errorCode = glGetError();
    if (errorCode == 0) {
        return;
    }
    Gfx_DebugPrint(message);
    // STRING: FF7 0x00917220
    Gfx_DebugPrint("\n");
    // STRING: FF7 0x00917224
    sprintf(buffer, "GL ERROR: %d \n", errorCode);
    Gfx_DebugPrint(buffer);
}

/*
 * Consumes glGetError; for a nonzero result, logs message followed by a newline and
 * the numeric GL error together with value through Gfx_DebugPrint. Returns
 * silently when no GL error is pending.
 */
// FUNCTION: FF7 0x006a69c9
void __cdecl Gl_CheckErrorWithValue(const char *message, int value)
{
    unsigned int errorCode;
    char buffer[200];
    errorCode = glGetError();
    if (errorCode == 0) {
        return;
    }
    Gfx_DebugPrint(message);
    // STRING: FF7 0x00917234
    Gfx_DebugPrint("\n");
    // STRING: FF7 0x00917238
    sprintf(buffer, "GL ERROR: %d %d \n", errorCode, value);
    Gfx_DebugPrint(buffer);
}

/*
 * Returns glGetString(name) directly.
 */
// FUNCTION: FF7 0x006a6a2b
const unsigned char *__cdecl Gl_GetString(unsigned int name)
{
    return glGetString(name);
}

/*
 * Logs the GL vendor, renderer, version and extension strings, each followed by a newline.
 */
// FUNCTION: FF7 0x006a6a3a
void __cdecl Gl_LogImplementationInfo(void)
{
    const unsigned char *rec;
    rec = Gl_GetString(GL_VENDOR);
    Gfx_DebugPrint((const char *)rec);
    // STRING: FF7 0x0091724c
    Gfx_DebugPrint("\n");
    rec = Gl_GetString(GL_RENDERER);
    Gfx_DebugPrint((const char *)rec);
    // STRING: FF7 0x00917250
    Gfx_DebugPrint("\n");
    rec = Gl_GetString(GL_VERSION);
    Gfx_DebugPrint((const char *)rec);
    // STRING: FF7 0x00917254
    Gfx_DebugPrint("\n");
    rec = Gl_GetString(GL_EXTENSIONS);
    Gfx_DebugPrint((const char *)rec);
    // STRING: FF7 0x00917258
    Gfx_DebugPrint("\n");
}

/*
 * Clears the twelve-byte caller buffer and enables its first two int fields.
 */
// FUNCTION: FF7 0x006a6ae6
void __cdecl Gl_InitConfigDefaults(GlConfig *config)
{
    ZeroFillMemory32(12, config);
    config->frontFaceClockwise = 1;
    config->doubleBuffered = 1;
}

/*
 * Deletes one OpenGL display list.
 */
// FUNCTION: FF7 0x006a6b0c
void __cdecl Gl_DeleteDisplayList(unsigned int list)
{
    int count;

    count = 1;
    glDeleteLists(list, count);
}

/*
 * Allocates one OpenGL display-list identifier with glGenLists, begins compiling
 * it with glNewList(list, GL_COMPILE), and returns the identifier without checking
 * allocation failure.
 */
// FUNCTION: FF7 0x006a6b29
unsigned int __cdecl Gl_BeginDisplayList(void)
{
    int range;
    unsigned int list;

    range = 1;
    list = glGenLists(range);
    glNewList(list, GL_COMPILE);
    return list;
}

/*
 * Ends the current OpenGL display list with glEndList.
 */
// FUNCTION: FF7 0x006a6b59
void __cdecl Gl_EndDisplayList(void)
{
    glEndList();
}

/*
 * Executes the OpenGL display list identified by listId with glCallList.
 */
// FUNCTION: FF7 0x006a6b64
void __cdecl Gl_CallDisplayList(unsigned int listId)
{
    glCallList(listId);
}

/*
 * Queries and returns the low byte of OpenGL's double-buffered state.
 */
// FUNCTION: FF7 0x006a6b73
int __cdecl Gl_IsDoubleBuffered(void)
{
    int enabled;

    glGetBooleanv(GL_DOUBLEBUFFER, (unsigned char *)&enabled);
    return enabled & 0xFF;
}

/*
 * Enables OpenGL face culling and selects back faces with glCullFace(GL_BACK).
 */
// FUNCTION: FF7 0x006a6b92
void __cdecl Gl_CullBackFaces(void)
{
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}

/*
 * Enables OpenGL face culling and selects front faces with glCullFace(GL_FRONT).
 */
// FUNCTION: FF7 0x006a6bad
void __cdecl Gl_CullFrontFaces(void)
{
    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
}

/*
 * Disables OpenGL face culling with glDisable(GL_CULL_FACE).
 */
// FUNCTION: FF7 0x006a6bc8
void __cdecl Gl_DisableCulling(void)
{
    glDisable(GL_CULL_FACE);
}

/*
 * Sets the OpenGL texture environment mode to mode with glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,
 * mode).
 */
// FUNCTION: FF7 0x006a6bd8
void __cdecl Gl_SetTexEnvMode(int mode)
{
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, mode);
}

typedef void(__stdcall *GlColorTableProc)(unsigned int, unsigned int, int, unsigned int, unsigned int, const void *);
typedef void(__stdcall *GlGetColorTableParameterivProc)(unsigned int, unsigned int, int *);
// GLOBAL: FF7 0x00db2d20
GlColorTableProc g_GlColorTableProc = 0;
// GLOBAL: FF7 0x00db2d24
GlGetColorTableParameterivProc g_GlGetColorTableParameterivProc = 0;

void __cdecl Gl_ClearBuffers(float red, float green, float blue, float alpha, int clearColor, int clearDepth);

/*
 * Allocates and initializes the OpenGL state structure.
 */
// FUNCTION: FF7 0x006a6bf1
GlContext *__cdecl Gl_AllocState(void)
{
    GlContext *context;
    int i;

    // STRING: FF7 0x0091725c
    context = (GlContext *)GameHeapAlloc(1, 1104, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 243);
    if (context != 0) {
        for (i = 0; i < 256; i++) {
            context->colorTable[i].value = i / 255.0f;
        }
    }
    return context;
}

/*
 * Destroys OpenGL context and releases associated device context resources.
 */
// FUNCTION: FF7 0x006a6c50
void __cdecl Gl_DestroyContext(GlContext *glState)
{
    if (glState != 0) {
        if (glState->renderContext != 0) {
            wglMakeCurrent(0, 0);
            wglDeleteContext(glState->renderContext);
            glState->renderContext = 0;
        }
        // STRING: FF7 0x00917280
        GameHeapFree(glState, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 269);
    }
}

/*
 * Creates the OpenGL rendering context for the engine window: picks and sets a pixel format
 * for its device context, makes the context current, looks up the colour-table extension and
 * sets the default GL state. Returns the context, or null (after destroying it) on failure.
 */
// FUNCTION: FF7 0x006a6c9b
GlContext *__cdecl Gl_CreateContext(GlContextConfig *config, GfxEngineContext *display)
{
    GlContext *ctx;
    int ready;
    PIXELFORMATDESCRIPTOR descriptor;
    HDC deviceContext;
    DWORD bits;
    int format;

    // STRING: FF7 0x009172a4
    Gfx_DebugPrint("GL INIT: 10 \n");
    ctx = Gl_AllocState();
    if (ctx != 0) {
        ready = 1;
        // STRING: FF7 0x009172b4
        Gfx_DebugPrint("GL INIT: 20 \n");
        ready = 0;
        // VC5 folds this condition while retaining its register-selection effect.
        if (REG_ALLOC_HINT) {
        }
        deviceContext = GetDC((HWND)display->hwnd);
        if (deviceContext != 0) {
            // STRING: FF7 0x009172c4
            Gfx_DebugPrint("GL INIT: 30 \n");
            bits = 0x24;
            if (config->doubleBuffered != 0) {
                bits |= 1;
            }
            ZeroFillMemory32(40, &descriptor);
            descriptor.nSize = 40;
            descriptor.nVersion = 1;
            descriptor.dwFlags = bits;
            descriptor.iPixelType = 0;
            descriptor.cColorBits = (char)display->colorDepth;
            descriptor.cDepthBits = 0x10;
            descriptor.iLayerType = 0;
            // STRING: FF7 0x009172d4
            Gfx_DebugPrint("GL INIT: 35 \n");
            format = ChoosePixelFormat(deviceContext, (const PIXELFORMATDESCRIPTOR *)&descriptor);
            if (format != 0) {
                // STRING: FF7 0x009172e4
                Gfx_DebugPrint("GL INIT: 40 \n");
                if (SetPixelFormat(deviceContext, format, (const PIXELFORMATDESCRIPTOR *)&descriptor) != 0) {
                    // STRING: FF7 0x009172f4
                    Gfx_DebugPrint("GL INIT: 50 \n");
                    format = GetPixelFormat(deviceContext);
                    if (format != 0) {
                        // STRING: FF7 0x00917304
                        Gfx_DebugPrint("GL INIT: 60 \n");
                        if (DescribePixelFormat(deviceContext, format, 0x28, (PIXELFORMATDESCRIPTOR *)&ctx->pixelFormat) != 0) {
                            // STRING: FF7 0x00917314
                            Gfx_DebugPrint("GL INIT: 70 \n");
                        } else {
                            // STRING: FF7 0x00917324
                            Gl_LogWin32Error("DescribePixelFormat");
                        }
                    } else {
                        // STRING: FF7 0x00917338
                        Gl_LogWin32Error("GetPixelFormat");
                    }
                    ctx->renderContext = wglCreateContext(deviceContext);
                    if (ctx->renderContext != 0) {
                        // STRING: FF7 0x00917348
                        Gfx_DebugPrint("GL INIT: 80 \n");
                        if (wglMakeCurrent(deviceContext, ctx->renderContext) != 0) {
                            // STRING: FF7 0x00917358
                            Gfx_DebugPrint("GL INIT: 90 \n");
                            ready = 1;
                        }
                    } else {
                        // STRING: FF7 0x00917368
                        Gl_LogWin32Error("wglCreateContext");
                    }
                } else {
                    // STRING: FF7 0x0091737c
                    Gl_LogWin32Error("SetPixelFormat");
                }
            } else {
                // STRING: FF7 0x0091738c
                Gl_LogWin32Error("ChoosePixelFormat");
            }
            ReleaseDC((HWND)display->hwnd, deviceContext);
            // STRING: FF7 0x009173a0
            Gfx_DebugPrint("GL INIT: 100 \n");
        } else {
            // STRING: FF7 0x009173b0
            Gl_LogWin32Error("GetDC");
        }
        if (ready != 0) {
            // STRING: FF7 0x009173b8
            g_GlColorTableProc = (GlColorTableProc)wglGetProcAddress((const char *)"glColorTableEXT");
            if (g_GlColorTableProc != 0) {
                ctx->hasColorTableExt = 1;
            } else {
                // STRING: FF7 0x009173c8
                Gl_LogWin32Error("wglGetProcAddress of glColorTableEXT");
            }
            // STRING: FF7 0x009173f0
            g_GlGetColorTableParameterivProc = (GlGetColorTableParameterivProc)wglGetProcAddress((const char *)"glGetColorTableParameterivEXT");
            if (g_GlGetColorTableParameterivProc != 0) { /* empty first arm: lib/codegen.h */
            } else {
                // STRING: FF7 0x00917410
                Gl_LogWin32Error("wglGetProcAddress of glGetColorTableParameterivEXT");
            }
        }
        // STRING: FF7 0x00917444
        Gfx_DebugPrint("GL INIT: 105 \n");
        if (ready != 0) {
            // STRING: FF7 0x00917454
            Gfx_DebugPrint("GL INIT: 110 \n");
            Gl_LogImplementationInfo();
            // STRING: FF7 0x00917464
            Gfx_DebugPrint("GL INIT: 120 \n");
            glRenderMode(GL_RENDER);
            if (config->frontFaceClockwise != 0) {
                glFrontFace(GL_CW);
            } else {
                glFrontFace(GL_CCW);
            }
            glDisable(GL_LIGHTING);
            glDisable(GL_FOG);
            glPointSize(1.0f);
            glDisable(GL_POINT_SMOOTH);
            glLineWidth(1.0f);
            glDisable(GL_LINE_SMOOTH);
            glDisable(GL_LINE_STIPPLE);
            glDisable(GL_POLYGON_STIPPLE);
            glDepthFunc(GL_LEQUAL);
            glDepthRange(0.0, 1.0);
            glDepthMask(1);
            glEnable(GL_DEPTH_TEST);
            glDisable(GL_ALPHA_TEST);
            glDisable(GL_STENCIL_TEST);
            glDisable(GL_INDEX_LOGIC_OP);
            glColorMask(1, 1, 1, 1);
            glIndexMask(-1);
            if (Gl_IsDoubleBuffered() != 0) {
                if (config->doubleBuffered != 0) {
                    // STRING: FF7 0x00917474
                    Gfx_DebugPrint("GL DOUBLE BUFFER \n");
                    ctx->initFlag = 1;
                }
            } else {
                // STRING: FF7 0x00917488
                Gfx_DebugPrint("GL NO DOUBLE BUFFER \n");
            }
            if (ctx->initFlag != 0) {
                glDrawBuffer(GL_BACK);
            } else {
                glDrawBuffer(GL_FRONT);
            }
            Gl_CullBackFaces();
            Gl_SetPolygonModeFill();
            glGetIntegerv(GL_MAX_PIXEL_MAP_TABLE, &ctx->glQueryResult);
            Gl_SetTexture2DEnable(0);
            Gl_SetTexEnvMode(GL_MODULATE);
            glDisableClientState(GL_VERTEX_ARRAY);
            glDisableClientState(GL_COLOR_ARRAY);
            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
            glDisableClientState(GL_NORMAL_ARRAY);
            glDisableClientState(GL_INDEX_ARRAY);
            glDisableClientState(GL_EDGE_FLAG_ARRAY);
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            // STRING: FF7 0x009174a0
            Gfx_DebugPrint("GL INIT: 130 \n");
        } else {
            Gl_DestroyContext(ctx);
            ctx = 0;
        }
    }
    return ctx;
}

/*
 * Presents current frame to display surface via swap buffers or bit blit.
 */
// FUNCTION: FF7 0x006a7157
void __cdecl Gl_PresentFrame(GlContext *ctx)
{
    HDC hdc;
    glFlush();
    if (ctx->initFlag != 0) {
        hdc = GetDC((HWND)GetEngineContext()->hwnd);
        if (hdc != 0) {
            if (SwapBuffers(hdc) != 0) { /* empty first arm: lib/codegen.h */
            } else {
                // STRING: FF7 0x009174b0
                Gl_LogWin32Error("SwapBuffers");
            }
            ReleaseDC((HWND)GetEngineContext()->hwnd, hdc);
        }
    }
}

/*
 * Sets polygon rasterization mode to wireframe line rendering.
 */
// FUNCTION: FF7 0x006a71b5
void __cdecl Gl_SetPolygonModeLine(void)
{
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
}

/*
 * Sets polygon rasterization mode to filled solid rendering.
 */
// FUNCTION: FF7 0x006a71ca
void __cdecl Gl_SetPolygonModeFill(void)
{
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

/*
 * Configures flat shading for polygon rendering.
 */
// FUNCTION: FF7 0x006a71df
void __cdecl Gl_SetShadeModelFlat(void)
{
    glShadeModel(GL_FLAT);
}

/*
 * Configures smooth Gouraud shading for polygon rendering.
 */
// FUNCTION: FF7 0x006a71ef
void __cdecl Gl_SetShadeModelSmooth(void)
{
    glShadeModel(GL_SMOOTH);
}

/*
 * Clears the specified color, depth, and stencil buffers.
 */
// FUNCTION: FF7 0x006a71ff
void __cdecl Gl_ClearBuffers(float red, float green, float blue, float alpha, int clearColor, int clearDepth)
{
    int clearMask;
    clearMask = 0;
    if (clearDepth != 0) {
        glDepthMask(1);
        glClearDepth(1.0);
        clearMask |= 0x100;
    }
    if (clearColor != 0) {
        glClearColor(red, green, blue, alpha);
        clearMask |= 0x4000;
    }
    if (clearMask != 0)
        glClear(clearMask);
}

/*
 * Enables or disables color dithering.
 */
// FUNCTION: FF7 0x006a7267
void __cdecl Gl_SetDither(int enable)
{
    if (enable != 0) {
        glEnable(GL_DITHER);
    } else {
        glDisable(GL_DITHER);
    }
}

/*
 * Enables or disables depth testing.
 */
// FUNCTION: FF7 0x006a728a
void __cdecl Gl_SetDepthTest(int enable)
{
    if (enable != 0) {
        glEnable(GL_DEPTH_TEST);
    } else {
        glDisable(GL_DEPTH_TEST);
    }
}

/*
 * Enables or disables depth buffer writes.
 */
// FUNCTION: FF7 0x006a72ad
void __cdecl Gl_SetDepthMask(int enable)
{
    glDepthMask((char)enable);
}

/*
 * Stub for blend depth mask setting.
 */
// FUNCTION: FF7 0x006a72bc
void __cdecl Gl_SetBlendDepthMaskStub(int unused)
{
}

/*
 * Configures average semi-transparent blend mode.
 */
// FUNCTION: FF7 0x006a72c1
void __cdecl Gl_SetBlendModeAverage(void)
{
    glEnable(GL_BLEND);
    Gl_SetBlendDepthMaskStub(1);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_ALPHA_TEST);
}

/*
 * Configures additive blend mode.
 */
// FUNCTION: FF7 0x006a72f6
void __cdecl Gl_SetBlendModeAdditive(void)
{
    glEnable(GL_BLEND);
    Gl_SetBlendDepthMaskStub(1);
    glBlendFunc(GL_ONE, GL_ONE);
    glDisable(GL_ALPHA_TEST);
}

/*
 * Configures subtractive blend mode.
 */
// FUNCTION: FF7 0x006a7325
void __cdecl Gl_SetBlendModeSubtractive(GlContext *ctx)
{
    glEnable(GL_BLEND);
    if (ctx->skipSubtractiveBlend != 0) {
        Gl_SetBlendDepthMaskStub(0);
    } else {
        Gl_SetBlendDepthMaskStub(1);
        glBlendFunc(GL_ONE, GL_ONE);
    }
    glDisable(GL_ALPHA_TEST);
}

/*
 * Configures quarter-intensity additive blend mode.
 */
// FUNCTION: FF7 0x006a736c
void __cdecl Gl_SetBlendModeQuarterAdd(void)
{
    glEnable(GL_BLEND);
    Gl_SetBlendDepthMaskStub(1);
    glBlendFunc(GL_ONE, GL_ONE);
    glDisable(GL_ALPHA_TEST);
}

/*
 * Configures alpha-tested blend mode.
 */
// FUNCTION: FF7 0x006a739b
void __cdecl Gl_SetBlendModeAlphaTest(void)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.0f);
}

/*
 * Enables or disables 2D texture mapping.
 */
// FUNCTION: FF7 0x006a73d3
void __cdecl Gl_SetTexture2DEnable(int enable)
{
    if (enable != 0) {
        glEnable(GL_TEXTURE_2D);
    } else {
        glDisable(GL_TEXTURE_2D);
    }
}

/*
 * Sets texture minification and magnification filters.
 */
// FUNCTION: FF7 0x006a73f6
void __cdecl Gl_SetTextureFilter(int bilinear)
{
    if (bilinear != 0) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    } else {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }
}

/*
 * Sets perspective correction hint mode.
 */
// FUNCTION: FF7 0x006a7457
void __cdecl Gl_SetPerspectiveCorrection(int correct)
{
    if (correct != 0) {
        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    } else {
        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_FASTEST);
    }
}

/*
 * Sets horizontal texture wrap mode.
 */
// FUNCTION: FF7 0x006a7484
void __cdecl Gl_SetTextureWrapU(int repeat)
{
    int wrapMode;

    if (repeat != 0) {
        wrapMode = 0x2901;
    } else {
        wrapMode = 0x2900;
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
}

/*
 * Sets vertical texture wrap mode.
 */
// FUNCTION: FF7 0x006a74b6
void __cdecl Gl_SetTextureWrapV(int repeat)
{
    int wrapMode;

    if (repeat != 0) {
        wrapMode = 0x2901;
    } else {
        wrapMode = 0x2900;
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);
}

/*
 * Deletes an OpenGL texture object.
 */
// FUNCTION: FF7 0x006a74e8
void __cdecl Gl_DeleteTexture(unsigned int textureName)
{
    glDeleteTextures(1, &textureName);
}

/*
 * Binds a 2D texture object to the active texture unit.
 */
// FUNCTION: FF7 0x006a74f9
void __cdecl Gl_BindTexture(int textureName)
{
    Gl_SetTexture2DEnable(1);
    glBindTexture(GL_TEXTURE_2D, textureName);
    // STRING: FF7 0x009174bc
    Gl_CheckErrorWithValue("glBindTexture", textureName);
}

/*
 * Unbinds the active 2D texture object.
 */
// FUNCTION: FF7 0x006a7528
void __cdecl Gl_UnbindTexture(void)
{
    glBindTexture(GL_TEXTURE_2D, 0);
}

/*
 * Creates and initializes a 2D OpenGL texture object.
 */
// FUNCTION: FF7 0x006a753a
int __cdecl Gl_CreateTexture2D(int indexed, int bytesPerPixel, int width, int height, int pixels)
{
    int texName;
    int format;
    int pixelType;
    int storageFormat;
    int border;

    border = 0;
    if (indexed != 0) {
        format = GL_COLOR_INDEX;
        pixelType = GL_UNSIGNED_BYTE;
        if (g_GlColorTableProc != 0) {
            storageFormat = GL_COLOR_INDEX8_EXT;
        } else {
            storageFormat = 1;
        }
    } else {
        /* Numeric pixel stride in bytes (1..4). */
        switch (bytesPerPixel) {
        case GFX_BYTES_PER_PIXEL_2:
            format = GL_RGBA;
            pixelType = GL_UNSIGNED_SHORT;
            storageFormat = GL_RGB5_A1;
            break;
        case GFX_BYTES_PER_PIXEL_3:
            format = GL_RGBA;
            pixelType = GL_UNSIGNED_BYTE;
            storageFormat = 3;
            break;
        case GFX_BYTES_PER_PIXEL_4:
            format = GL_RGBA;
            pixelType = GL_UNSIGNED_BYTE;
            storageFormat = 4;
        }
    }
    glGenTextures(1, (unsigned int *)((int *)&texName));
    Gl_BindTexture(texName);
    if (texName != 0) {
        Gl_SetTextureWrapU(1);
        // STRING: FF7 0x009174cc
        Gl_CheckError("gl_wrap_or_clamp_u");
        Gl_SetTextureWrapV(1);
        // STRING: FF7 0x009174e0
        Gl_CheckError("gl_wrap_or_clamp_v");
        Gl_SetPerspectiveCorrection(1);
        // STRING: FF7 0x009174f4
        Gl_CheckError("gl_perspective_correction");
        Gl_SetTextureFilter(0);
        // STRING: FF7 0x00917510
        Gl_CheckError("gl_bilinear_filter");
        glTexImage2D(GL_TEXTURE_2D, 0, storageFormat, width, height, border, format, pixelType, (void *)pixels);
        // STRING: FF7 0x00917524
        Gl_CheckError("glTexImage2D");
    }
    return texName;
}

/*
 * Frees vertex color array memory allocations.
 */
// FUNCTION: FF7 0x006a768e
void __cdecl Gl_FreeColorArrays(GlColorArrays *colorArrays)
{
    if (colorArrays != 0) {
        // STRING: FF7 0x00917534
        GameHeapFree((void *)colorArrays->colorRecords, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1000);
        // STRING: FF7 0x00917558
        GameHeapFree((void *)colorArrays->cornerColor2, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1002);
        // STRING: FF7 0x0091757c
        GameHeapFree((void *)colorArrays->cornerColor1, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1003);
        // STRING: FF7 0x009175a0
        GameHeapFree((void *)colorArrays->cornerColor0, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1004);
        // STRING: FF7 0x009175c4
        GameHeapFree((void *)colorArrays->cornerColor3, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1005);
        // STRING: FF7 0x009175e8
        GameHeapFree(colorArrays, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1007);
    }
}

/*
 * Allocates vertex color array buffers.
 */
// FUNCTION: FF7 0x006a772f
int __cdecl Gl_AllocColorArrays(int count)
{
    GlColorArrays *arrays;

    // STRING: FF7 0x0091760c
    arrays = (GlColorArrays *)GameHeapAlloc(1, 20, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1015);
    if (arrays != 0) {
        // STRING: FF7 0x00917630
        arrays->cornerColor2 = (int)GameHeapAllocRaw(count << 2, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1018);
        // STRING: FF7 0x00917654
        arrays->cornerColor1 = (int)GameHeapAllocRaw(count << 2, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1019);
        // STRING: FF7 0x00917678
        arrays->cornerColor0 = (int)GameHeapAllocRaw(count << 2, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1020);
        // STRING: FF7 0x0091769c
        arrays->cornerColor3 = (int)GameHeapAllocRaw(count << 2, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1021);
        // STRING: FF7 0x009176c0
        arrays->colorRecords = (int)GameHeapAllocRaw(count << 4, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1023);
    }
    return (int)arrays;
}

/*
 * Builds vertex color array data from input vertices.
 */
// FUNCTION: FF7 0x006a77f7
void __cdecl Gl_BuildColorArrays(int count, int startIndex, GlColorBytes *indices, GlColorArrays *arrays, int palette)
{
    GlColorBytes *cursor;
    int i;
    int dstIndex;

    cursor = indices;
    dstIndex = startIndex;
    for (i = 0; i < count; i++) {
        *(int *)((char *)arrays->cornerColor2 + dstIndex * 4) = ((GlContext *)palette)->colorTable[cursor->colorIndex2].bits;
        *(int *)((char *)arrays->cornerColor1 + dstIndex * 4) = ((GlContext *)palette)->colorTable[cursor->colorIndex1].bits;
        *(int *)((char *)arrays->cornerColor0 + dstIndex * 4) = ((GlContext *)palette)->colorTable[cursor->colorIndex0].bits;
        *(int *)((char *)arrays->cornerColor3 + dstIndex * 4) = ((GlContext *)palette)->colorTable[cursor->colorIndex3].bits;
        ((GlColorRecord *)(arrays->colorRecords))[dstIndex].color2 = ((GlContext *)palette)->colorTable[cursor->colorIndex2].bits;
        ((GlColorRecord *)(arrays->colorRecords))[dstIndex].color1 = ((GlContext *)palette)->colorTable[cursor->colorIndex1].bits;
        ((GlColorRecord *)(arrays->colorRecords))[dstIndex].color0 = ((GlContext *)palette)->colorTable[cursor->colorIndex0].bits;
        ((GlColorRecord *)(arrays->colorRecords))[dstIndex].color3 = ((GlContext *)palette)->colorTable[cursor->colorIndex3].bits;
        dstIndex++;
        cursor++;
    }
}

/*
 * Uploads indexed texture palette using glColorTableEXT.
 */
// FUNCTION: FF7 0x006a7928
void __cdecl Gl_UploadPaletteEXT(int keyed, int keyIndex, int entryCount, int page, int data, int enable, GfxTextureSurface *texture)
{
    int entries, q;
    char saved8;
    int s, t, hasTable, v, lumCount, greenBytes;
    char message[200];
    int intW, entryW, bBitCount, entFormat, redNumber;
    if (enable != 0) {
        entries = entryCount;
        q = page * entryCount;
        if (g_GlColorTableProc != 0) {
            hasTable = 1;
            if (keyed != 0) {
                saved8 = ((GlPaletteEntry *)data)[q + keyIndex].alpha;
                ((GlPaletteEntry *)data)[q + keyIndex].alpha = 0;
            }
            g_GlColorTableProc(GL_TEXTURE_2D, GL_RGBA, entryCount, GL_BGRA_EXT, GL_UNSIGNED_BYTE, (void *)(data + q * 4));
            if (keyed != 0) {
                ((GlPaletteEntry *)data)[q + keyIndex].alpha = saved8;
            }
            if (g_GlGetColorTableParameterivProc != 0) {
                g_GlGetColorTableParameterivProc(GL_TEXTURE_2D, GL_COLOR_TABLE_FORMAT_EXT, &entFormat);
                g_GlGetColorTableParameterivProc(GL_TEXTURE_2D, GL_COLOR_TABLE_WIDTH_EXT, &entryW);
                g_GlGetColorTableParameterivProc(GL_TEXTURE_2D, GL_COLOR_TABLE_RED_SIZE_EXT, &redNumber);
                g_GlGetColorTableParameterivProc(GL_TEXTURE_2D, GL_COLOR_TABLE_GREEN_SIZE_EXT, &greenBytes);
                g_GlGetColorTableParameterivProc(GL_TEXTURE_2D, GL_COLOR_TABLE_BLUE_SIZE_EXT, &bBitCount);
                g_GlGetColorTableParameterivProc(GL_TEXTURE_2D, GL_COLOR_TABLE_LUMINANCE_SIZE_EXT, &lumCount);
                g_GlGetColorTableParameterivProc(GL_TEXTURE_2D, GL_COLOR_TABLE_INTENSITY_SIZE_EXT, &intW);
                if (DEBUG_TRACE) {
                    // STRING: FF7 0x009176e4
                    sprintf(message, "GL PALETTE: 0x%X W%d %d %d %d %d %d | %d %d \n", entFormat, entryW, redNumber, greenBytes, bBitCount, lumCount, intW, page, entryCount);
                    Gfx_DebugPrint(message);
                }
            }
        }
    }
}

/*
 * Frees the texture name lookup table.
 */
// FUNCTION: FF7 0x006a7ac9
void __cdecl Gl_FreeTextureNameTable(GlTextureNameTable *nameTable)
{
    int texName;
    int i;

    if (nameTable != 0) {
        for (i = 0; i < nameTable->count; i++) {
            texName = nameTable->names[i];
            if (texName != 0) {
                Gl_DeleteTexture(texName);
            }
        }
        // STRING: FF7 0x00917714
        GameHeapFree(nameTable->names, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1244);
        // STRING: FF7 0x00917738
        GameHeapFree(nameTable, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1245);
    }
}

/*
 * Allocates the texture name lookup table.
 */
// FUNCTION: FF7 0x006a7b47
int __cdecl Gl_AllocTextureNameTable(int count)
{
    GlTextureNameTable *table;

    // STRING: FF7 0x0091775c
    table = (GlTextureNameTable *)GameHeapAlloc(1, 8, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1253);
    if (table != 0) {
        table->count = count;
        // STRING: FF7 0x00917780
        table->names = (int *)GameHeapAlloc(count, 4, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1257);
    }
    return (int)table;
}

/*
 * Looks up OpenGL texture name by internal index.
 */
// FUNCTION: FF7 0x006a7b97
int __cdecl Gl_GetTextureName(int index, int table)
{
    int name;

    name = 0;
    if (table != 0) {
        if (index < 0) {
            index = 0;
        }
        name = ((GlTextureNameTable *)table)->names[index];
    }
    return name;
}

/*
 * Stores OpenGL texture name at specified index.
 */
// FUNCTION: FF7 0x006a7bcb
void __cdecl Gl_SetTextureName(int name, int index, int table)
{
    if (table != 0) {
        if (index < 0) {
            index = 0;
        }
        ((GlTextureNameTable *)table)->names[index] = name;
    }
}

/*
 * Reads rectangle of pixels from the front or back buffer (bufferMode, a
 * GfxTexturePageFillSource) into buffer.
 */
// FUNCTION: FF7 0x006a7bf2
void __cdecl Gl_ReadFrameBuffer(int left, int top, int width, int height, int surfaceHeight, int scaleX, int scaleY, int bufferMode, int dst)
{
    int sizePerPixel;
    int rowWidth;
    int overRows;
    int tempBuffer;
    int srcLeft;
    int clipH;
    int pixelPtr;
    int colIdx;
    int rowIndex;
    int outPosition;
    int srcPointer;
    int needsScale;
    int bottomRow;
    int rowHeight;
    int pixelW;
    GfxEngineContext *context;
    int clipY;
    int padCount;
    int outBase;
    needsScale = 0;
    sizePerPixel = 4;
    rowWidth = width;
    rowHeight = height;
    if (scaleX > 1) {
        rowWidth = width * scaleX;
        needsScale = 1;
    }
    if (scaleY > 1) {
        rowHeight = height * scaleY;
        needsScale = 1;
    }
    if (needsScale != 0) {
        // STRING: FF7 0x009177a4
        tempBuffer = (int)GameHeapAlloc(1, rowWidth * rowHeight * sizePerPixel, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1324);
    } else {
        tempBuffer = dst;
    }
    if (tempBuffer != 0) {
        bottomRow = surfaceHeight - (top + rowHeight);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glFinish();
        switch (bufferMode) {
        case GFX_FILL_SOURCE_FRONT_BUFFER:
            glReadBuffer(GL_FRONT);
            break;
        case GFX_FILL_SOURCE_BACK_BUFFER:
        case GFX_FILL_SOURCE_PIXELS:
            glReadBuffer(GL_BACK);
            break;
        }
        context = GetEngineContext();
        srcLeft = left;
        clipY = bottomRow;
        pixelW = rowWidth;
        clipH = rowHeight;
        pixelPtr = tempBuffer;
        if (clipY < 0) {
            overRows = 0 - clipY;
            clipY = 0;
            clipH = clipH - overRows;
            pixelPtr = pixelPtr + rowWidth * overRows * 4;
        }
        glReadPixels(srcLeft, clipY, pixelW, clipH, GL_RGBA, GL_UNSIGNED_BYTE, (void *)pixelPtr);
    }
    if (needsScale != 0) {
        padCount = rowWidth * (scaleY - 1);
        outBase = dst;
        srcPointer = tempBuffer;
        outPosition = outBase;
        for (rowIndex = 0; rowIndex < height; rowIndex++) {
            for (colIdx = 0; colIdx < width; colIdx++) {
                *(int *)outPosition = *(int *)srcPointer;
                srcPointer = srcPointer + scaleX * 4;
                outPosition = outPosition + 4;
            }
            srcPointer = srcPointer + padCount * 4;
        }
        // STRING: FF7 0x009177c8
        GameHeapFree((void *)tempBuffer, "C:\\lib\\src\\graphics\\gl\\gl_code.cpp", 1419);
    }
}
// clang-format off
/* PORT(data): g_rawData_00913318 was here; this file is not built (port/exclude), so its data is just removed. */
// clang-format on

/*
 * Draws indexed triangles from 32-byte vertex records using 16-bit indices and
 * immediate-mode OpenGL. Transforms each vertex by matrix, emits only triangles
 * whose three transformed W values are positive, divides XYZ by W, and takes the
 * triangle color from its first vertex (GlTriVertex color).
 */
// FUNCTION: FF7 0x006a7dee
void __cdecl Gl_DrawTrisTransformedFlat(int indexCount, unsigned short *indices, int vertices, int matrix)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        float clipBy;
        struct {
            unsigned char pad[4];
            float value;
        } at72;
        struct { unsigned char pad_to_8[0x8]; float clipBz; };
        struct { unsigned char pad_to_C[0xC]; float clipBw; };
        struct { unsigned char pad_to_10[0x10]; GfxHomogeneousVec4 clipAx; };
        struct { unsigned char pad_to_20[0x20]; GlTriVertex *vertB; };
        struct { unsigned char pad_to_24[0x24]; GlTriVertex *vertA; };
        struct { unsigned char pad_to_28[0x28]; GfxHomogeneousVec4 clipCx; };
        struct { unsigned char pad_to_38[0x38]; int vertColor; };
        struct { unsigned char pad_to_39[0x39]; char colorGreen; };
        struct { unsigned char pad_to_3A[0x3A]; char colorRed; };
        struct { unsigned char pad_to_3B[0x3B]; char colorAlpha; };
        struct { unsigned char pad_to_3C[0x3C]; GlTriVertex *vertC; };
        struct { unsigned char pad_to_40[0x40]; int indexLeft; };
        struct { unsigned char pad_to_44[0x44]; int indexPos; };
        struct { unsigned char pad_to_48[0x48]; int vertBase; };
    } frame;
#pragma pack(pop)

    frame.vertBase = vertices;
    if (DEAD_IN_RETAIL != 0) {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0x20, (const void *)frame.vertBase);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 0x20, (const void *)(frame.vertBase + 0x10));
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, (const void *)indices);
    } else {
        glBegin(GL_TRIANGLES);
        frame.indexPos = 0;
        for (frame.indexLeft = indexCount; frame.indexLeft > 0; frame.indexLeft -= 3) {
            frame.vertA = (GlTriVertex *)(frame.vertBase + (indices[frame.indexPos] << 5));
            frame.vertB = (GlTriVertex *)(frame.vertBase + (indices[frame.indexPos + 1] << 5));
            frame.vertC = (GlTriVertex *)(frame.vertBase + (indices[frame.indexPos + 2] << 5));
            TransformPointByMatrix4x4((void *)matrix, frame.vertA, &frame.clipAx.x);
            if (frame.clipAx.w > 0.0f) {
                TransformPointByMatrix4x4((void *)matrix, frame.vertB, &frame.clipBy);
                if (frame.clipBw > 0.0f) {
                    TransformPointByMatrix4x4((void *)matrix, frame.vertC, &frame.clipCx.x);
                    if (frame.clipCx.w > 0.0f) {
                        frame.vertColor = frame.vertA->color;
                        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.vertColor, (char)frame.colorAlpha);
                        glVertex3f(frame.clipAx.x / frame.clipAx.w, frame.clipAx.y / frame.clipAx.w, frame.clipAx.z / frame.clipAx.w);
                        frame.vertColor = frame.vertB->color;
                        glVertex3f(frame.clipBy / frame.clipBw, frame.at72.value / frame.clipBw, frame.clipBz / frame.clipBw);
                        frame.vertColor = frame.vertC->color;
                        glVertex3f(frame.clipCx.x / frame.clipCx.w, frame.clipCx.y / frame.clipCx.w, frame.clipCx.z / frame.clipCx.w);
                    }
                }
            }
            frame.indexPos += 3;
        }
        glEnd();
    }
}

/*
 * Draws indexed triangles from 32-byte vertex records using 16-bit indices and
 * immediate-mode OpenGL. Transforms each vertex by matrix, emits only triangles
 * whose three transformed W values are positive, divides XYZ by W, and sets each
 * vertex color from its packed color member.
 */
// FUNCTION: FF7 0x006a8002
void __cdecl Gl_DrawTrisTransformedGouraud(int indexCount, unsigned short *indices, int vertices, int matrix)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        GfxHomogeneousVec4 clipBx;
        struct { unsigned char pad_to_10[0x10]; GfxHomogeneousVec4 clipAx; };
        struct { unsigned char pad_to_20[0x20]; GlTriVertex *vertB; };
        struct { unsigned char pad_to_24[0x24]; GlTriVertex *vertA; };
        struct { unsigned char pad_to_28[0x28]; GfxHomogeneousVec4 clipCx; };
        struct { unsigned char pad_to_38[0x38]; int packedColor; };
        struct { unsigned char pad_to_39[0x39]; char colorGreen; };
        struct { unsigned char pad_to_3A[0x3A]; char colorRed; };
        struct { unsigned char pad_to_3B[0x3B]; char colorAlpha; };
        struct { unsigned char pad_to_3C[0x3C]; GlTriVertex *vertC; };
        struct { unsigned char pad_to_40[0x40]; int indexRemaining; };
        struct { unsigned char pad_to_44[0x44]; int indexPos; };
        struct { unsigned char pad_to_48[0x48]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = vertices;
    if (DEAD_IN_RETAIL != 0) {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0x20, (const void *)frame.vertexBase);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 0x20, (const void *)(frame.vertexBase + 0x10));
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, (const void *)indices);
    } else {
        glBegin(GL_TRIANGLES);
        frame.indexPos = 0;
        for (frame.indexRemaining = indexCount; frame.indexRemaining > 0; frame.indexRemaining -= 3) {
            frame.vertA = (GlTriVertex *)(frame.vertexBase + (indices[frame.indexPos] << 5));
            frame.vertB = (GlTriVertex *)(frame.vertexBase + (indices[frame.indexPos + 1] << 5));
            frame.vertC = (GlTriVertex *)(frame.vertexBase + (indices[frame.indexPos + 2] << 5));
            TransformPointByMatrix4x4((void *)matrix, frame.vertA, &frame.clipAx.x);
            if (frame.clipAx.w > 0.0f) {
                TransformPointByMatrix4x4((void *)matrix, frame.vertB, &frame.clipBx.x);
                if (frame.clipBx.w > 0.0f) {
                    TransformPointByMatrix4x4((void *)matrix, frame.vertC, &frame.clipCx.x);
                    if (frame.clipCx.w > 0.0f) {
                        frame.packedColor = frame.vertA->color;
                        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
                        glVertex3f(frame.clipAx.x / frame.clipAx.w, frame.clipAx.y / frame.clipAx.w, frame.clipAx.z / frame.clipAx.w);
                        frame.packedColor = frame.vertB->color;
                        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
                        glVertex3f(frame.clipBx.x / frame.clipBx.w, frame.clipBx.y / frame.clipBx.w, frame.clipBx.z / frame.clipBx.w);
                        frame.packedColor = frame.vertC->color;
                        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
                        glVertex3f(frame.clipCx.x / frame.clipCx.w, frame.clipCx.y / frame.clipCx.w, frame.clipCx.z / frame.clipCx.w);
                    }
                }
            }
            frame.indexPos += 3;
        }
        glEnd();
    }
}

/*
 * Emits indexCount indices in groups of three as immediate-mode OpenGL triangles from
 * the 32-byte records at vertexBase. Uses 16-bit indices at indices, takes each triangle
 * color from its first vertex (GlTriVertex color), and emits XYZ directly.
 */
// FUNCTION: FF7 0x006a8242
void __cdecl Gl_DrawTrisFlat(int indexCount, unsigned short *indices, int vertexBase)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[28];
        GfxHomogeneousPoint *vertB;
        struct { unsigned char pad_to_4[0x4]; GlTriVertex *vertA; };
        struct { unsigned char pad_to_8[0x8]; int packedColor; };
        struct { unsigned char pad_to_9[0x9]; char colorGreen; };
        struct { unsigned char pad_to_A[0xA]; char colorRed; };
        struct { unsigned char pad_to_B[0xB]; char colorAlpha; };
        struct { unsigned char pad_to_C[0xC]; GfxHomogeneousPoint *vertC; };
        struct { unsigned char pad_to_10[0x10]; int indexRemaining; };
        struct { unsigned char pad_to_14[0x14]; int indexPos; };
        struct { unsigned char pad_to_18[0x18]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = vertexBase;
    if (DEAD_IN_RETAIL != 0) {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(4, GL_FLOAT, 0x20, (const void *)frame.vertexBase);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 0x20, (const void *)(frame.vertexBase + 0x10));
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, (const void *)indices);
    } else {
        glBegin(GL_TRIANGLES);
        frame.indexPos = 0;
        for (frame.indexRemaining = indexCount; frame.indexRemaining > 0; frame.indexRemaining -= 3) {
            frame.vertA = (GlTriVertex *)(frame.vertexBase + (indices[frame.indexPos] << 5));
            frame.vertB = (GfxHomogeneousPoint *)(frame.vertexBase + (indices[frame.indexPos + 1] << 5));
            frame.vertC = (GfxHomogeneousPoint *)(frame.vertexBase + (indices[frame.indexPos + 2] << 5));
            frame.packedColor = frame.vertA->color;
            glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
            glVertex3f(frame.vertA->x, frame.vertA->y, frame.vertA->z);
            glVertex3f(frame.vertB->x, frame.vertB->y, frame.vertB->z);
            glVertex3f(frame.vertC->x, frame.vertC->y, frame.vertC->z);
            frame.indexPos += 3;
        }
        glEnd();
    }
}

/*
 * Emits indexCount indices in groups of three as immediate-mode OpenGL triangles from
 * the 32-byte records at vertexBase. Uses 16-bit indices at indices, sets the packed color
 * member before each vertex and emits XYZ directly.
 */
// FUNCTION: FF7 0x006a83ae
void __cdecl Gl_DrawTrisGouraud(int indexCount, unsigned short *indices, int vertexBase)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[28];
        GlTriVertex *vertB;
        struct { unsigned char pad_to_4[0x4]; GlTriVertex *vertA; };
        struct { unsigned char pad_to_8[0x8]; int packedColor; };
        struct { unsigned char pad_to_9[0x9]; char colorGreen; };
        struct { unsigned char pad_to_A[0xA]; char colorRed; };
        struct { unsigned char pad_to_B[0xB]; char colorAlpha; };
        struct { unsigned char pad_to_C[0xC]; GlTriVertex *vertC; };
        struct { unsigned char pad_to_10[0x10]; int indexRemaining; };
        struct { unsigned char pad_to_14[0x14]; int indexPos; };
        struct { unsigned char pad_to_18[0x18]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = vertexBase;
    if (DEAD_IN_RETAIL != 0) {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(4, GL_FLOAT, 0x20, (const void *)frame.vertexBase);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 0x20, (const void *)(frame.vertexBase + 0x10));
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, (const void *)indices);
    } else {
        glBegin(GL_TRIANGLES);
        frame.indexPos = 0;
        for (frame.indexRemaining = indexCount; frame.indexRemaining > 0; frame.indexRemaining -= 3) {
            frame.vertA = (GlTriVertex *)(frame.vertexBase + (indices[frame.indexPos] << 5));
            frame.vertB = (GlTriVertex *)(frame.vertexBase + (indices[frame.indexPos + 1] << 5));
            frame.vertC = (GlTriVertex *)(frame.vertexBase + (indices[frame.indexPos + 2] << 5));
            frame.packedColor = frame.vertA->color;
            glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
            glVertex3f(frame.vertA->x, frame.vertA->y, frame.vertA->z);
            frame.packedColor = frame.vertB->color;
            glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
            glVertex3f(frame.vertB->x, frame.vertB->y, frame.vertB->z);
            frame.packedColor = frame.vertC->color;
            glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
            glVertex3f(frame.vertC->x, frame.vertC->y, frame.vertC->z);
            frame.indexPos += 3;
        }
        glEnd();
    }
}

/*
 * Emits textured indexed triangles through immediate-mode OpenGL, using 32-byte
 * vertex records and 16-bit indices. Transforms all three vertices by matrix,
 * rejects a triangle when any W is nonpositive, divides XYZ by W, uses the first
 * vertex color and each vertex texture coordinates.
 */
// FUNCTION: FF7 0x006a8558
void __cdecl Gl_DrawTrisTransformedTexFlat(int indexCount, unsigned short *indices, int vertexBase, int matrix)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        GfxHomogeneousVec4 clipBx;
        struct { unsigned char pad_to_10[0x10]; GfxHomogeneousVec4 clipAx; };
        struct { unsigned char pad_to_20[0x20]; GfxVertexTextured *vertB; };
        struct { unsigned char pad_to_24[0x24]; GlTexVertexA *vertA; };
        struct { unsigned char pad_to_28[0x28]; GfxHomogeneousVec4 clipCx; };
        struct { unsigned char pad_to_38[0x38]; int packedColor; };
        struct { unsigned char pad_to_39[0x39]; char colorGreen; };
        struct { unsigned char pad_to_3A[0x3A]; char colorRed; };
        struct { unsigned char pad_to_3B[0x3B]; char colorAlpha; };
        struct { unsigned char pad_to_3C[0x3C]; GfxVertexTextured *vertC; };
        struct { unsigned char pad_to_40[0x40]; int indexRemaining; };
        struct { unsigned char pad_to_44[0x44]; int indexPos; };
        struct { unsigned char pad_to_48[0x48]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = vertexBase;
    if (DEAD_IN_RETAIL != 0) {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0x20, (const void *)frame.vertexBase);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 0x20, (const void *)(frame.vertexBase + 0x10));
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glTexCoordPointer(2, GL_FLOAT, 0x20, (const void *)(frame.vertexBase + 0x18));
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, (const void *)indices);
    } else {
        glBegin(GL_TRIANGLES);
        frame.indexPos = 0;
        for (frame.indexRemaining = indexCount; frame.indexRemaining > 0; frame.indexRemaining -= 3) {
            frame.vertA = (GlTexVertexA *)(frame.vertexBase + (indices[frame.indexPos] << 5));
            frame.vertB = (GfxVertexTextured *)(frame.vertexBase + (indices[frame.indexPos + 1] << 5));
            frame.vertC = (GfxVertexTextured *)(frame.vertexBase + (indices[frame.indexPos + 2] << 5));
            TransformPointByMatrix4x4((void *)matrix, frame.vertA, &frame.clipAx.x);
            if (frame.clipAx.w > 0.0f) {
                TransformPointByMatrix4x4((void *)matrix, frame.vertB, &frame.clipBx.x);
                if (frame.clipBx.w > 0.0f) {
                    TransformPointByMatrix4x4((void *)matrix, frame.vertC, &frame.clipCx.x);
                    if (frame.clipCx.w > 0.0f) {
                        frame.packedColor = frame.vertA->color;
                        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
                        glTexCoord2f(frame.vertA->u, frame.vertA->v);
                        glVertex3f(frame.clipAx.x / frame.clipAx.w, frame.clipAx.y / frame.clipAx.w, frame.clipAx.z / frame.clipAx.w);
                        glTexCoord2f(frame.vertB->texU, frame.vertB->texV);
                        glVertex3f(frame.clipBx.x / frame.clipBx.w, frame.clipBx.y / frame.clipBx.w, frame.clipBx.z / frame.clipBx.w);
                        glTexCoord2f(frame.vertC->texU, frame.vertC->texV);
                        glVertex3f(frame.clipCx.x / frame.clipCx.w, frame.clipCx.y / frame.clipCx.w, frame.clipCx.z / frame.clipCx.w);
                    }
                }
            }
            frame.indexPos += 3;
        }
        glEnd();
    }
}

/*
 * Emits transformed textured Gouraud triangles through immediate-mode OpenGL from
 * 32-byte vertex records and 16-bit indices. Consumes indices in groups of three
 * while the signed count is positive, transforms vertices sequentially and emits
 * the triangle only when all three W values are positive.
 */
// FUNCTION: FF7 0x006a87ac
void __cdecl Gl_DrawTrisTransformedTexGouraud(int indexCount, unsigned short *indices, int vertexBase, int matrix)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[76];
        GfxHomogeneousVec4 clipBx;
        struct { unsigned char pad_to_10[0x10]; GfxHomogeneousVec4 clipAx; };
        struct { unsigned char pad_to_20[0x20]; GlTexVertexC *vertB; };
        struct { unsigned char pad_to_24[0x24]; GlTexVertexA *vertA; };
        struct { unsigned char pad_to_28[0x28]; GfxHomogeneousVec4 clipCx; };
        struct { unsigned char pad_to_38[0x38]; int packedColor; };
        struct { unsigned char pad_to_39[0x39]; char colorGreen; };
        struct { unsigned char pad_to_3A[0x3A]; char colorRed; };
        struct { unsigned char pad_to_3B[0x3B]; char colorAlpha; };
        struct { unsigned char pad_to_3C[0x3C]; GlTexVertexC *vertC; };
        struct { unsigned char pad_to_40[0x40]; int indexRemaining; };
        struct { unsigned char pad_to_44[0x44]; int indexPos; };
        struct { unsigned char pad_to_48[0x48]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = vertexBase;
    if (DEAD_IN_RETAIL != 0) {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0x20, (const void *)frame.vertexBase);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 0x20, (const void *)(frame.vertexBase + 0x10));
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glTexCoordPointer(2, GL_FLOAT, 0x20, (const void *)(frame.vertexBase + 0x18));
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, (const void *)indices);
    } else {
        glBegin(GL_TRIANGLES);
        frame.indexPos = 0;
        for (frame.indexRemaining = indexCount; frame.indexRemaining > 0; frame.indexRemaining -= 3) {
            frame.vertA = (GlTexVertexA *)(frame.vertexBase + (indices[frame.indexPos] << 5));
            frame.vertB = (GlTexVertexC *)(frame.vertexBase + (indices[frame.indexPos + 1] << 5));
            frame.vertC = (GlTexVertexC *)(frame.vertexBase + (indices[frame.indexPos + 2] << 5));
            TransformPointByMatrix4x4((void *)matrix, frame.vertA, &frame.clipAx.x);
            if (frame.clipAx.w > 0.0f) {
                TransformPointByMatrix4x4((void *)matrix, frame.vertB, &frame.clipBx.x);
                if (frame.clipBx.w > 0.0f) {
                    TransformPointByMatrix4x4((void *)matrix, frame.vertC, &frame.clipCx.x);
                    if (frame.clipCx.w > 0.0f) {
                        frame.packedColor = frame.vertA->color;
                        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
                        glTexCoord2f(frame.vertA->u, frame.vertA->v);
                        glVertex3f(frame.clipAx.x / frame.clipAx.w, frame.clipAx.y / frame.clipAx.w, frame.clipAx.z / frame.clipAx.w);
                        frame.packedColor = frame.vertB->color;
                        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
                        glTexCoord2f(frame.vertB->u, frame.vertB->v);
                        glVertex3f(frame.clipBx.x / frame.clipBx.w, frame.clipBx.y / frame.clipBx.w, frame.clipBx.z / frame.clipBx.w);
                        frame.packedColor = frame.vertC->color;
                        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
                        glTexCoord2f(frame.vertC->u, frame.vertC->v);
                        glVertex3f(frame.clipCx.x / frame.clipCx.w, frame.clipCx.y / frame.clipCx.w, frame.clipCx.z / frame.clipCx.w);
                    }
                }
            }
            frame.indexPos += 3;
        }
        glEnd();
    }
}

// Emits textured indexed triangles in immediate mode, using 32-byte vertex records and 16-bit
// indices. Each triangle takes its color from the first vertex's packed color, so all
// three corners share that color. Each vertex then contributes its own texture coordinates and XYZ
// position. A constant-false glDrawElements branch is kept and never runs.
// FUNCTION: FF7 0x006a8a3e
void __cdecl Gl_DrawTrisTexFlat(int indexCount, unsigned short *indices, int vertexBase)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[28];
        GlTexVertexA *vertB;
        struct { unsigned char pad_to_4[0x4]; GlTexVertex *vertA; };
        struct { unsigned char pad_to_8[0x8]; int packedColor; };
        struct { unsigned char pad_to_9[0x9]; char colorGreen; };
        struct { unsigned char pad_to_A[0xA]; char colorRed; };
        struct { unsigned char pad_to_B[0xB]; char colorAlpha; };
        struct { unsigned char pad_to_C[0xC]; GlTexVertexA *vertC; };
        struct { unsigned char pad_to_10[0x10]; int indexRemaining; };
        struct { unsigned char pad_to_14[0x14]; int indexPos; };
        struct { unsigned char pad_to_18[0x18]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = vertexBase;
    if (DEAD_IN_RETAIL != 0) {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(4, GL_FLOAT, 0x20, (const void *)frame.vertexBase);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 0x20, (const void *)(frame.vertexBase + 0x10));
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glTexCoordPointer(2, GL_FLOAT, 0x20, (const void *)(frame.vertexBase + 0x18));
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, (const void *)indices);
    } else {
        glBegin(GL_TRIANGLES);
        frame.indexPos = 0;
        for (frame.indexRemaining = indexCount; frame.indexRemaining > 0; frame.indexRemaining -= 3) {
            frame.vertA = (GlTexVertex *)(frame.vertexBase + (indices[frame.indexPos] << 5));
            frame.vertB = (GlTexVertexA *)(frame.vertexBase + (indices[frame.indexPos + 1] << 5));
            frame.vertC = (GlTexVertexA *)(frame.vertexBase + (indices[frame.indexPos + 2] << 5));
            frame.packedColor = frame.vertA->color;
            glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
            glTexCoord2f(frame.vertA->texU, frame.vertA->texV);
            glVertex3f(frame.vertA->posX, frame.vertA->posY, frame.vertA->posZ);
            glTexCoord2f(frame.vertB->u, frame.vertB->v);
            glVertex3f(frame.vertB->x, frame.vertB->y, frame.vertB->z);
            glTexCoord2f(frame.vertC->u, frame.vertC->v);
            glVertex3f(frame.vertC->x, frame.vertC->y, frame.vertC->z);
            frame.indexPos += 3;
        }
        glEnd();
    }
}

// Emits textured indexed triangles in immediate mode, using 32-byte vertex records and 16-bit
// indices. Each vertex sets its own color from its packed color, then its own texture
// coordinates and XYZ position. A constant-false glDrawElements branch is kept and never runs.
// FUNCTION: FF7 0x006a8bfc
void __cdecl Gl_DrawTrisTexGouraud(int indexCount, unsigned short *indices, int vertexBase)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[28];
        GlTexVertex *vertB;
        struct { unsigned char pad_to_4[0x4]; GlTexVertex *vertA; };
        struct { unsigned char pad_to_8[0x8]; int packedColor; };
        struct { unsigned char pad_to_9[0x9]; char colorGreen; };
        struct { unsigned char pad_to_A[0xA]; char colorRed; };
        struct { unsigned char pad_to_B[0xB]; char colorAlpha; };
        struct { unsigned char pad_to_C[0xC]; GlTexVertex *vertC; };
        struct { unsigned char pad_to_10[0x10]; int indexRemaining; };
        struct { unsigned char pad_to_14[0x14]; int indexPos; };
        struct { unsigned char pad_to_18[0x18]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = vertexBase;
    if (DEAD_IN_RETAIL != 0) {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(4, GL_FLOAT, 0x20, (const void *)frame.vertexBase);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 0x20, (const void *)(frame.vertexBase + 0x10));
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glTexCoordPointer(2, GL_FLOAT, 0x20, (const void *)(frame.vertexBase + 0x18));
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, (const void *)indices);
    } else {
        glBegin(GL_TRIANGLES);
        frame.indexPos = 0;
        for (frame.indexRemaining = indexCount; frame.indexRemaining > 0; frame.indexRemaining -= 3) {
            frame.vertA = (GlTexVertex *)(frame.vertexBase + (indices[frame.indexPos] << 5));
            frame.vertB = (GlTexVertex *)(frame.vertexBase + (indices[frame.indexPos + 1] << 5));
            frame.vertC = (GlTexVertex *)(frame.vertexBase + (indices[frame.indexPos + 2] << 5));
            frame.packedColor = frame.vertA->color;
            glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
            glTexCoord2f(frame.vertA->texU, frame.vertA->texV);
            glVertex3f(frame.vertA->posX, frame.vertA->posY, frame.vertA->posZ);
            frame.packedColor = frame.vertB->color;
            glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
            glTexCoord2f(frame.vertB->texU, frame.vertB->texV);
            glVertex3f(frame.vertB->posX, frame.vertB->posY, frame.vertB->posZ);
            frame.packedColor = frame.vertC->color;
            glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
            glTexCoord2f(frame.vertC->texU, frame.vertC->texV);
            glVertex3f(frame.vertC->posX, frame.vertC->posY, frame.vertC->posZ);
            frame.indexPos += 3;
        }
        glEnd();
    }
}

/*
 * Draws lineCount immediate-mode OpenGL lines, consuming two 16-bit indices per line
 * from indexPtr into 32-byte records at vertexBase. Uses the first endpoint color
 * for both endpoints and emits their XYZ coordinates directly.
 */
// FUNCTION: FF7 0x006a8df8
void __cdecl Gl_DrawLinesFlat(unsigned short *indexPtr, int lineCount, int vertexBase)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[28];
        GfxHomogeneousPoint *vertB;
        struct { unsigned char pad_to_4[0x4]; GlTriVertex *vertA; };
        struct { unsigned char pad_to_8[0x8]; int indexB; };
        struct { unsigned char pad_to_C[0xC]; int packedColor; };
        struct { unsigned char pad_to_D[0xD]; char colorGreen; };
        struct { unsigned char pad_to_E[0xE]; char colorRed; };
        struct { unsigned char pad_to_F[0xF]; char colorAlpha; };
        struct { unsigned char pad_to_10[0x10]; int indexA; };
        struct { unsigned char pad_to_14[0x14]; int lineRemaining; };
        struct { unsigned char pad_to_18[0x18]; int vertexBase; };
    } frame;
#pragma pack(pop)

    frame.vertexBase = vertexBase;
    glBegin(GL_LINES);
    for (frame.lineRemaining = lineCount; frame.lineRemaining > 0; frame.lineRemaining--) {
        frame.indexA = *indexPtr;
        indexPtr++;
        frame.indexB = *indexPtr;
        indexPtr++;
        frame.vertA = (GlTriVertex *)(frame.vertexBase + (frame.indexA << 5));
        frame.vertB = (GfxHomogeneousPoint *)(frame.vertexBase + (frame.indexB << 5));
        frame.packedColor = frame.vertA->color;
        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.packedColor, (char)frame.colorAlpha);
        glVertex3f(frame.vertA->x, frame.vertA->y, frame.vertA->z);
        glVertex3f(frame.vertB->x, frame.vertB->y, frame.vertB->z);
    }
    glEnd();
}

/*
 * Draws lineCount immediate-mode OpenGL lines, consuming two 16-bit indices per line
 * from indexPtr into 32-byte records at vertexBase. Sets each endpoint color from its packed color and
 * emits its XYZ coordinates directly.
 */
// FUNCTION: FF7 0x006a8ecd
void __cdecl Gl_DrawLinesGouraud(unsigned short *indexPtr, int lineCount, int vertexBase)
{
#pragma pack(push, 1)
    /* Locals by stack slot: see FRAME UNION in lib/codegen.h. */
    union {
        unsigned char storage[28];
        GlTriVertex *secondVertex;
        struct { unsigned char pad_to_4[0x4]; GlTriVertex *firstVertex; };
        struct { unsigned char pad_to_8[0x8]; int secondIndex; };
        struct { unsigned char pad_to_C[0xC]; int vertexColor; };
        struct { unsigned char pad_to_D[0xD]; char colorGreen; };
        struct { unsigned char pad_to_E[0xE]; char colorRed; };
        struct { unsigned char pad_to_F[0xF]; char colorAlpha; };
        struct { unsigned char pad_to_10[0x10]; int firstIndex; };
        struct { unsigned char pad_to_14[0x14]; int linesLeft; };
        struct { unsigned char pad_to_18[0x18]; int recordBase; };
    } frame;
#pragma pack(pop)

    frame.recordBase = vertexBase;
    glBegin(GL_LINES);
    for (frame.linesLeft = lineCount; frame.linesLeft > 0; frame.linesLeft--) {
        frame.firstIndex = *indexPtr;
        indexPtr++;
        frame.secondIndex = *indexPtr;
        indexPtr++;
        frame.firstVertex = (GlTriVertex *)(frame.recordBase + (frame.firstIndex << 5));
        frame.secondVertex = (GlTriVertex *)(frame.recordBase + (frame.secondIndex << 5));
        frame.vertexColor = frame.firstVertex->color;
        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.vertexColor, (char)frame.colorAlpha);
        glVertex3f(frame.firstVertex->x, frame.firstVertex->y, frame.firstVertex->z);
        frame.vertexColor = frame.secondVertex->color;
        glColor4ub((char)frame.colorRed, (char)frame.colorGreen, *(char *)&frame.vertexColor, (char)frame.colorAlpha);
        glVertex3f(frame.secondVertex->x, frame.secondVertex->y, frame.secondVertex->z);
    }
    glEnd();
}

/*
 * Selects the OpenGL model-view matrix and loads mat directly when direct is
 * nonzero; otherwise transposes the supplied 4x4 matrix into a local buffer with
 * TransposeMatrix4x4 before glLoadMatrixf.
 */
// FUNCTION: FF7 0x006a8fc1
void __cdecl Gl_LoadModelViewMatrix(int direct, GfxTransposedMatrix *mat)
{
    struct {
        const float *selected;
        float matrix[16];
    } local; /* Stack frame layout: see FRAME UNION in lib/codegen.h. */
    glMatrixMode(GL_MODELVIEW);
    if (direct != 0) {
        local.selected = (const float *)mat;
    } else {
        TransposeMatrix4x4(mat, (struct GfxTransposedMatrix *)local.matrix);
        local.selected = local.matrix;
    }
    glLoadMatrixf(local.selected);
}

/*
 * Selects the OpenGL projection matrix and loads mat directly when direct is
 * nonzero; otherwise transposes the supplied 4x4 matrix into a local buffer with
 * TransposeMatrix4x4 before glLoadMatrixf.
 */
// FUNCTION: FF7 0x006a9004
void __cdecl Gl_LoadProjectionMatrix(int direct, GfxTransposedMatrix *mat)
{
    struct {
        const float *selected;
        float matrix[16];
    } local;
    glMatrixMode(GL_PROJECTION);
    if (direct != 0) {
        local.selected = (const float *)mat;
    } else {
        TransposeMatrix4x4(mat, (struct GfxTransposedMatrix *)local.matrix);
        local.selected = local.matrix;
    }
    glLoadMatrixf(local.selected);
}

/*
 * Does nothing. The body is empty; the five int locals exist only because the
 * original's prologue reserves those frame slots.
 */
// FUNCTION: FF7 0x006a9047
void __cdecl Gl_NoOp(void)
{
    int padSlot[5]; /* Unreferenced stack padding preserved for VC5 /Od frame size (see lib/codegen.h). */
}
} /* extern "C" */
