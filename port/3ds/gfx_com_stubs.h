/* Generated from game/include/lib/com_abi.h by the gfx area: every COM slot of the decomp's own interface
 * declarations gets a default body (returns 0) so gfx_com.cpp only overrides what the port implements.
 * Do not edit; regenerate when com_abi.h changes. */
#pragma once
#include "lib/com_abi.h"

struct StubComDirectDraw : ComDirectDraw {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int Compact() override { return 0; }
    int CreateClipper(int dwFlags, void *lplpDDClipper, int pUnkOuter) override { return 0; }
    int CreatePalette(int dwFlags, void *lpColorTable, void *lplpDDPalette, int pUnkOuter) override { return 0; }
    int CreateSurface(void *lpDDSurfaceDesc, void *lplpDDSurface, int pUnkOuter) override { return 0; }
    int DuplicateSurface() override { return 0; }
    int EnumDisplayModes(int dwFlags, int lpDDSurfaceDesc, int lpContext, int lpEnumModesCallback) override { return 0; }
    int EnumSurfaces() override { return 0; }
    int FlipToGDISurface() override { return 0; }
    int GetCaps(void *lpDDDriverCaps, void *lpDDHELCaps) override { return 0; }
    int GetDisplayMode(void *lpDDSurfaceDesc) override { return 0; }
    int GetFourCCCodes() override { return 0; }
    int GetGDISurface() override { return 0; }
    int GetMonitorFrequency() override { return 0; }
    int GetScanLine() override { return 0; }
    int GetVerticalBlankStatus() override { return 0; }
    int Initialize() override { return 0; }
    int RestoreDisplayMode() override { return 0; }
    int SetCooperativeLevel(int hWnd, int dwFlags) override { return 0; }
    int SetDisplayMode(int dwWidth, int dwHeight, int dwBPP) override { return 0; }
    int WaitForVerticalBlank() override { return 0; }
    int GetAvailableVidMem(void *lpDDSCaps, void *lpdwTotal, void *lpdwFree) override { return 0; }
};

struct StubComDirectDrawSurface : ComDirectDrawSurface {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int AddAttachedSurface(int lpDDSAttachedSurface) override { return 0; }
    int AddOverlayDirtyRect() override { return 0; }
    int Blt(void *lpDestRect, int lpDDSrcSurface, void *lpSrcRect, int dwFlags, void *lpDDBltFx) override { return 0; }
    int BltBatch() override { return 0; }
    int BltFast(int dwX, int dwY, int lpDDSrcSurface, int lpSrcRect, int dwTrans) override { return 0; }
    int DeleteAttachedSurface() override { return 0; }
    int EnumAttachedSurfaces() override { return 0; }
    int EnumOverlayZOrders() override { return 0; }
    int Flip(int lpDDSurfaceTargetOverride, int dwFlags) override { return 0; }
    int GetAttachedSurface(void *lpDDSCaps, void *lplpDDAttachedSurface) override { return 0; }
    int GetBltStatus() override { return 0; }
    int GetCaps(void *lpDDSCaps) override { return 0; }
    int GetClipper() override { return 0; }
    int GetColorKey() override { return 0; }
    int GetDC(void *lphDC) override { return 0; }
    int GetFlipStatus() override { return 0; }
    int GetOverlayPosition() override { return 0; }
    int GetPalette() override { return 0; }
    int GetPixelFormat() override { return 0; }
    int GetSurfaceDesc(void *lpDDSurfaceDesc) override { return 0; }
    int Initialize() override { return 0; }
    int IsLost() override { return 0; }
    int Lock(void *lpDestRect, void *lpDDSurfaceDesc, int dwFlags, int hEvent) override { return 0; }
    int ReleaseDC(void *hDC) override { return 0; }
    int Restore() override { return 0; }
    int SetClipper(int lpDDClipper) override { return 0; }
    int SetColorKey(int dwFlags, void *lpDDColorKey) override { return 0; }
    int SetOverlayPosition() override { return 0; }
    int SetPalette(int lpDDPalette) override { return 0; }
    int Unlock(int lpSurfaceData) override { return 0; }
};

struct StubComDirectDrawPalette : ComDirectDrawPalette {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int GetCaps() override { return 0; }
    int GetEntries() override { return 0; }
    int Initialize() override { return 0; }
    int SetEntries(int dwFlags, int dwStartingEntry, int dwCount, int lpEntries) override { return 0; }
};

struct StubComDirectDrawClipper : ComDirectDrawClipper {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int GetClipList() override { return 0; }
    int GetHWnd() override { return 0; }
    int Initialize() override { return 0; }
    int IsClipListChanged() override { return 0; }
    int SetClipList() override { return 0; }
    int SetHWnd(int dwFlags, int hWnd) override { return 0; }
};

struct StubComDirect3D : ComDirect3D {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int Initialize() override { return 0; }
    int EnumDevices(int lpEnumDevicesCallback, int lpUserArg) override { return 0; }
    int CreateLight() override { return 0; }
    int CreateMaterial(void *lplpD3DMaterial, int pUnkOuter) override { return 0; }
    int CreateViewport(void *lplpD3DViewport, int pUnkOuter) override { return 0; }
};

struct StubComDirect3D2 : ComDirect3D2 {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int EnumDevices() override { return 0; }
    int CreateLight() override { return 0; }
    int CreateMaterial() override { return 0; }
    int CreateViewport(void *lplpD3DViewport2, int pUnkOuter) override { return 0; }
    int FindDevice() override { return 0; }
    int CreateDevice(const void *rclsid, int lpDDS, void *lplpD3DDevice2) override { return 0; }
};

struct StubComDirect3DDevice : ComDirect3DDevice {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int Initialize() override { return 0; }
    int GetCaps(void *lpD3DHWDevDesc, void *lpD3DHELDevDesc) override { return 0; }
    int SwapTextureHandles() override { return 0; }
    int CreateExecuteBuffer(void *lpDesc, void *lplpDirect3DExecuteBuffer, int pUnkOuter) override { return 0; }
    int GetStats() override { return 0; }
    int Execute(int lpDirect3DExecuteBuffer, int lpDirect3DViewport, int dwFlags) override { return 0; }
    int AddViewport(int lpDirect3DViewport) override { return 0; }
    int DeleteViewport(int lpDirect3DViewport) override { return 0; }
    int NextViewport() override { return 0; }
    int Pick() override { return 0; }
    int GetPickRecords() override { return 0; }
    int EnumTextureFormats(int lpd3dEnumTextureProc, int lpArg) override { return 0; }
    int CreateMatrix(void *lpd3dMatrixHandle) override { return 0; }
    int SetMatrix(int d3dMatrixHandle, int lpD3DMatrix) override { return 0; }
    int GetMatrix(int d3dMatrixHandle, int lpD3DMatrix) override { return 0; }
    int DeleteMatrix(int d3dMatrixHandle) override { return 0; }
    int BeginScene() override { return 0; }
    int EndScene() override { return 0; }
};

struct StubComDirect3DDevice2 : ComDirect3DDevice2 {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int GetCaps() override { return 0; }
    int SwapTextureHandles() override { return 0; }
    int GetStats() override { return 0; }
    int AddViewport(int lpDirect3DViewport2) override { return 0; }
    int DeleteViewport(int lpDirect3DViewport2) override { return 0; }
    int NextViewport() override { return 0; }
    int EnumTextureFormats() override { return 0; }
    int BeginScene() override { return 0; }
    int EndScene() override { return 0; }
    int GetDirect3D() override { return 0; }
    int SetCurrentViewport(int lpd3dViewport2) override { return 0; }
    int GetCurrentViewport() override { return 0; }
    int SetRenderTarget(int lpNewRenderTarget, int dwFlags) override { return 0; }
    int GetRenderTarget() override { return 0; }
    int Begin() override { return 0; }
    int BeginIndexed() override { return 0; }
    int Vertex() override { return 0; }
    int Index() override { return 0; }
    int End() override { return 0; }
    int GetRenderState() override { return 0; }
    int SetRenderState(int dwRenderStateType, int dwRenderState) override { return 0; }
    int GetLightState() override { return 0; }
    int SetLightState(int dwLightStateType, int dwLightState) override { return 0; }
    int SetTransform(int dtstTransformStateType, int lpD3DMatrix) override { return 0; }
    int GetTransform() override { return 0; }
    int MultiplyTransform() override { return 0; }
    int DrawPrimitive(int dptPrimitiveType, int dvtVertexType, int lpvVertices, int dwVertexCount, int dwFlags) override { return 0; }
    int DrawIndexedPrimitive(int dptPrimitiveType, int dvtVertexType, int lpvVertices, int dwVertexCount, int lpwIndices, int dwIndexCount, int dwFlags) override { return 0; }
};

struct StubComDirect3DViewport : ComDirect3DViewport {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int Initialize() override { return 0; }
    int GetViewport() override { return 0; }
    int SetViewport(int lpData) override { return 0; }
    int TransformVertices() override { return 0; }
    int LightElements() override { return 0; }
    int SetBackground(int hMat) override { return 0; }
    int GetBackground() override { return 0; }
    int SetBackgroundDepth() override { return 0; }
    int GetBackgroundDepth() override { return 0; }
    int Clear(int dwCount, int lpRects, int dwFlags) override { return 0; }
    int AddLight() override { return 0; }
    int DeleteLight() override { return 0; }
    int NextLight() override { return 0; }
    int GetViewport2() override { return 0; }
    int SetViewport2(int lpData) override { return 0; }
};

struct StubComDirect3DMaterial : ComDirect3DMaterial {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int Initialize() override { return 0; }
    int SetMaterial(void *lpMat) override { return 0; }
    int GetMaterial() override { return 0; }
    int GetHandle(int lpDirect3DDevice, void *lphMat) override { return 0; }
};

struct StubComDirect3DTexture2 : ComDirect3DTexture2 {
    int QueryInterface(const void *riid, void *ppvObj) override { return 0; }
    int AddRef() override { return 0; }
    int Release() override { return 0; }
    int GetHandle(int lpDirect3DDevice2, void *lphTex) override { return 0; }
    int PaletteChanged(int dwStart, int dwCount) override { return 0; }
    int Load(int lpD3DTexture2) override { return 0; }
};
