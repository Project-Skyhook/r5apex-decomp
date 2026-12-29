// Surface, font, and embedded panel straight-line helpers.

#include <stdint.h>

struct Vec2
{
    float x, y;
};

struct ColorU32
{
    uint32_t rgba;
};

struct FontVertex
{
    float x, y, z;
    uint32_t col;
    float u, v;
};

struct RectW
{
    int32_t left, top, right, bottom;
};

struct IMatRenderCtxEnd
{
    void** vtable;
    void Release()
    {
        typedef void (*Fn)(IMatRenderCtxEnd*);
        (*(Fn*)((uint8_t*)vtable + 0x08))(this);
    }
    void PopMatrix(int mode)
    {
        typedef void (*Fn)(IMatRenderCtxEnd*, int);
        (*(Fn*)((uint8_t*)vtable + 0x1c8))(this, mode);
    }
    void GetViewport(int& x, int& y, int& w, int& h)
    {
        typedef void (*Fn)(IMatRenderCtxEnd*, int&, int&, int&, int&);
        (*(Fn*)((uint8_t*)vtable + 0x1f8))(this, x, y, w, h);
    }
};

struct IMaterialSystemEnd
{
    void** vtable;
    IMatRenderCtxEnd* GetRenderContext()
    {
        typedef IMatRenderCtxEnd* (*Fn)(IMaterialSystemEnd*);
        return (*(Fn*)((uint8_t*)vtable + 0x3f0))(this);
    }
};

struct IVPanelSurf
{
    void** vtable;
    void SetPos(uintptr_t vp, int x, int y)
    {
        typedef void (*Fn)(IVPanelSurf*, uintptr_t, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x10))(this, vp, x, y);
    }
    void SetSize(uintptr_t vp, int w, int h)
    {
        typedef void (*Fn)(IVPanelSurf*, uintptr_t, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x58))(this, vp, w, h);
    }
};

struct CMatEmbeddedPanel
{
    void** vtable;
    uintptr_t GetVPanel()
    {
        typedef uintptr_t (*Fn)(CMatEmbeddedPanel*);
        return (*(Fn*)((uint8_t*)vtable + 0x00))(this);
    }
    void InvalidateLayout()
    {
        typedef void (*Fn)(CMatEmbeddedPanel*);
        (*(Fn*)((uint8_t*)vtable + 0x28))(this);
    }
};

struct FontPageEntry
{
    void* pad00;
    uint8_t* glyphMap;
    uint8_t* glyphMetrics;
    void* pad18;
};

struct CBitmapFont
{
    void** vtable;
    uint8_t pad008[0xc48];
    int32_t m_nFontPage;   // +0xc50
    float m_flScale;       // +0xc54
};

extern "C" IMaterialSystemEnd* g_pMatSysEnd;
extern "C" IVPanelSurf* g_pIVPanelSurf;
extern "C" uint8_t g_bSurfaceOrthoDirtyEnd;
extern "C" uint8_t g_bInSurfaceDrawingEnd;
extern "C" FontPageEntry* g_pFontPages;

extern "C" __declspec(dllimport) int __stdcall SystemParametersInfoA(uint32_t uiAction, uint32_t uiParam, void* pvParam, uint32_t fWinIni);
extern "C" __declspec(dllimport) int __stdcall EnumDisplayMonitors(void* hdc, const RectW* lprcClip, void* lpfnEnum, intptr_t dwData);
extern "C" int __stdcall Surface_MonitorEnumProc(void* hMon, void* hdc, RectW* rc, intptr_t data);

// @decomp va=0x140518a20 symbol=Win32Surface_GetWorkspaceBounds status=cleaned name=CWin32Surface::GetWorkspaceBounds subsys=vgui_and_input
extern "C" void Win32Surface_GetWorkspaceBounds(void* self, int& x, int& y, int& wide, int& tall)
{
    RectW rc;
    SystemParametersInfoA(0x30, 0, &rc, 0);
    x = rc.left;
    y = rc.top;
    wide = rc.right - x;
    tall = rc.bottom - y;
}

// @decomp va=0x140518a80 symbol=Win32Surface_GetScreenBounds status=cleaned name=CWin32Surface::GetScreenBounds subsys=vgui_and_input
extern "C" void Win32Surface_GetScreenBounds(void* self, int& x, int& y, int& wide, int& tall)
{
    RectW rc;
    *(uint64_t*)&rc.left = 0;
    *(uint64_t*)&rc.right = 0;
    EnumDisplayMonitors(nullptr, nullptr, (void*)&Surface_MonitorEnumProc, (intptr_t)&rc);
    x = rc.left;
    y = rc.top;
    wide = rc.right - x;
    tall = rc.bottom - y;
}
