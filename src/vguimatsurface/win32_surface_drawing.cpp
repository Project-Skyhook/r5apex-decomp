// Win32 surface drawing primitives, font metrics, workspace bounds, and input context helpers.

#include <stdint.h>
#include "tier0/platform.h"

// Straight-line and low-branch CWin32Surface, CMatSystemSurface, and drag-drop helpers.


struct ColorS
{
    uint8_t r, g, b, a;
};

struct IntRectS
{
    int32_t x0, y0, x1, y1;
};

struct SurfaceDCInfo
{
    void* pad00;
    void* hdc;
};

struct SurfaceDCWrapper
{
    void** vtable;
    SurfaceDCInfo* GetDCInfo()
    {
        typedef SurfaceDCInfo* (*Fn)(SurfaceDCWrapper*);
        return (*(Fn*)((uint8_t*)vtable + 0x10))(this);
    }
};

struct CWin32SurfaceG
{
    void** vtable;
    uint8_t pad008[0x50];
    SurfaceDCWrapper* m_pDC; // +0x58
};

struct IMatRenderCtxS
{
    void** vtable;
    void Release()
    {
        typedef void (*Fn)(IMatRenderCtxS*);
        (*(Fn*)((uint8_t*)vtable + 0x08))(this);
    }
    void Bind(void* mat, void* proxy)
    {
        typedef void (*Fn)(IMatRenderCtxS*, void*, void*);
        (*(Fn*)((uint8_t*)vtable + 0x98))(this, mat, proxy);
    }
};

struct IMaterialSystemS
{
    void** vtable;
    IMatRenderCtxS* GetRenderContext()
    {
        typedef IMatRenderCtxS* (*Fn)(IMaterialSystemS*);
        return (*(Fn*)((uint8_t*)vtable + 0x3f0))(this);
    }
};

struct IInputCursorS
{
    void** vtable;
    void SetCursorLocked(void* vp, bool locked)
    {
        typedef void (*Fn)(IInputCursorS*, void*, bool);
        (*(Fn*)((uint8_t*)vtable + 0x50))(this, vp, locked);
    }
};

struct FontEntryS
{
    struct FontObjS
    {
        uint64_t pad00;
        void** m_pFont; // +0x08
    }* m_pObj;            // +0x00
    uint8_t pad08[0x10];
    int32_t m_bCustom;    // +0x18
    uint8_t pad1c[0x08];
    int32_t m_nDefault;   // +0x24
    uint8_t pad28[0x08];
};

extern "C" IMaterialSystemS* g_pMatSysS;
extern "C" IInputCursorS* g_pInputCursorS;
extern "C" FontEntryS* g_pFontTableS;
extern "C" uint8_t g_IID_IDropTarget[16];

extern "C" __declspec(dllimport) uint32_t __stdcall SetTextColor(void* hdc, uint32_t col);
extern "C" __declspec(dllimport) uint32_t __stdcall SetBkColor(void* hdc, uint32_t col);
extern "C" __declspec(dllimport) void* __stdcall CreateDIBSection(void* hdc, const void* pbmi, uint32_t usage, void** ppvBits, void* hSection, uint32_t offset);

extern "C" void Win32Surface_UpdateColor(CWin32SurfaceG* self, ColorS col);
extern "C" void MatSurface_GetFontCharSize(FontEntryS** table, int font, uint16_t ch, int* outW, int* outH);
extern "C" void Engine_Error(const char* msg);

// @decomp va=0x140515560 symbol=Win32Surface_DrawSetColorPacked status=cleaned name=CWin32Surface::DrawSetColor subsys=vgui_and_input
extern "C" void Win32Surface_DrawSetColorPacked(CWin32SurfaceG* self, uint32_t col)
{
    typedef void (*Fn)(CWin32SurfaceG*, int, int, int, int);
    (*(Fn*)((uint8_t*)self->vtable + 0x70))(
        self,
        (uint8_t)col,
        (uint8_t)(col >> 8),
        (uint8_t)(col >> 16),
        col >> 24);
}

// @decomp va=0x140515990 symbol=Win32Surface_DrawSetTextColorPacked status=cleaned name=CWin32Surface::DrawSetTextColor subsys=vgui_and_input
extern "C" void Win32Surface_DrawSetTextColorPacked(CWin32SurfaceG* self, ColorS col)
{
    Win32Surface_UpdateColor(self, col);
    typedef void (*Fn)(CWin32SurfaceG*, int, int, int, int);
    (*(Fn*)((uint8_t*)self->vtable + 0xc8))(self, col.r, col.g, col.b, col.a);
}

// @decomp va=0x1405156f0 symbol=Win32Surface_DrawFilledRectArray status=cleaned name=CWin32Surface::DrawFilledRectArray subsys=vgui_and_input
extern "C" void Win32Surface_DrawFilledRectArray(CWin32SurfaceG* self, const IntRectS* rects, int count)
{
    for (int i = 0; i < count; ++i)
    {
        typedef void (*Fn)(CWin32SurfaceG*, int, int, int, int);
        (*(Fn*)((uint8_t*)self->vtable + 0x80))(self, rects[i].x0, rects[i].y0, rects[i].x1, rects[i].y1);
    }
}

// @decomp va=0x140518640 symbol=Win32Surface_GetFontTall status=cleaned name=CWin32Surface::GetFontTall subsys=vgui_and_input
extern "C" int Win32Surface_GetFontTall(void* self, int font)
{
    FontEntryS* e = &g_pFontTableS[font];
    if (!e->m_bCustom)
        return e->m_nDefault;
    void** p = e->m_pObj->m_pFont;
    return (*(int (**)(void**))((uint8_t*)(*p) + 0x38))(p);
}

// @decomp va=0x140518670 symbol=Win32Surface_GetFontAscent status=cleaned name=CWin32Surface::GetFontAscent subsys=vgui_and_input
extern "C" int Win32Surface_GetFontAscent(void* self, int font)
{
    FontEntryS* e = &g_pFontTableS[font];
    if (!e->m_bCustom)
        return e->m_nDefault;
    void** p = e->m_pObj->m_pFont;
    return (*(int (**)(void**))((uint8_t*)(*p) + 0x40))(p);
}

// @decomp va=0x14053e5a0 symbol=MatSurface_SetEmbeddedPanel status=cleaned name=CMatSystemSurface::SetEmbeddedPanel subsys=vgui_and_input
extern "C" void MatSurface_SetEmbeddedPanel(uint8_t* self, void* panel)
{
    *(void**)(self + 0x118) = panel;
    if (panel)
    {
        bool bFlag = (self[0x10140] >> 5) & 1;
        g_pInputCursorS->SetCursorLocked(panel, bFlag);
    }
}

// ---------------------------------------------------------------------------

// Surface, font, and embedded panel straight-line helpers.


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

// ---------------------------------------------------------------------------

// Small CInputWin32, Bitmap, CMatSystemSurface, and CWin32Surface helpers.


struct InputCtxTM
{
    uint8_t pad000[0x559];
    uint8_t m_b559; // +0x559
    uint8_t pad55a[0x86];
};

struct CInputWin32TM
{
    uint8_t pad000[0x368];
    uint8_t m_DefaultCtx[0x559]; // +0x368
    uint8_t m_bDefault559;       // +0x8c1
    uint8_t pad8c2[0x7e];
    int32_t m_hContext;          // +0x940
    uint32_t pad944;
    InputCtxTM* m_pContexts;     // +0x948
};

// @decomp va=0x140521de0 symbol=CInputWin32_GetContextFlag559 status=cleaned name=CInputWin32::vfunc_72 subsys=vgui_and_input
extern "C" uint8_t CInputWin32_GetContextFlag559(CInputWin32TM* self)
{
    int idx = self->m_hContext;
    InputCtxTM* ctx = (idx == -1) ? (InputCtxTM*)&self->m_DefaultCtx : &self->m_pContexts[idx];
    return ctx->m_b559;
}

struct ISurfaceBmpTM
{
    void** vtable;
    void GetTextureSize(int id)
    {
        typedef void (*Fn)(ISurfaceBmpTM*, int);
        (*(Fn*)((uint8_t*)vtable + 0x580))(this, id);
    }
};

extern "C" ISurfaceBmpTM* g_pSurfaceBmpTM;

struct BitmapTM
{
    uint8_t pad00[0x08];
    int32_t m_iTexId; // +0x08
};

struct IMatRenderCtxTM
{
    void** vtable;
    void Release()
    {
        typedef void (*Fn)(IMatRenderCtxTM*);
        (*(Fn*)((uint8_t*)vtable + 0x08))(this);
    }
    void Bind(void* mat, void* proxy)
    {
        typedef void (*Fn)(IMatRenderCtxTM*, void*, void*);
        (*(Fn*)((uint8_t*)vtable + 0x98))(this, mat, proxy);
    }
};

struct IMaterialSystemTM
{
    void** vtable;
    IMatRenderCtxTM* GetRenderContext()
    {
        typedef IMatRenderCtxTM* (*Fn)(IMaterialSystemTM*);
        return (*(Fn*)((uint8_t*)vtable + 0x3f0))(this);
    }
};

extern "C" IMaterialSystemTM* g_pMatSysTM;

struct MatSurfBindTM
{
    uint8_t pad00[0x50];
    void* m_pWhiteMat; // +0x50
};

struct CWin32SurfStrTM
{
    void** vtable;
    void DrawUnicodeString(const wchar_t* text, size_t len)
    {
        typedef void (*Fn)(CWin32SurfStrTM*, const wchar_t*, size_t);
        (*(Fn*)((uint8_t*)vtable + 0xf0))(this, text, len);
    }
};

struct FontMgrTM
{
    uint8_t pad[8];
};

extern "C" FontMgrTM g_FontMgrTM;
extern "C" void FontMgr_GetCharABCwide(FontMgrTM* mgr, int font, uint16_t ch, int* a, int* b);

struct IMemAllocTM
{
    void** vtable;
    void* Realloc(void* p, size_t sz)
    {
        typedef void* (*Fn)(IMemAllocTM*, void*, size_t);
        return (*(Fn*)((uint8_t*)vtable + 0x18))(this, p, sz);
    }
};

extern "C" IMemAllocTM* g_pMemAllocTM;
extern "C" IMemAllocTM* CreateGlobalMemAllocTM();

// ---------------------------------------------------------------------------

// CWin32Surface panel window show/hide helper (SW_SHOWNA / SW_HIDE).


extern "C" __declspec(dllimport) void __stdcall ShowWindow(void* hwnd, int nCmdShow);

struct Win32SurfCtxSC
{
    void* m_hwnd; // +0x00
};

struct Win32SurfPanelSC
{
    void** vtable;
    Win32SurfCtxSC* GetCtx()
    {
        typedef Win32SurfCtxSC* (*Fn)(Win32SurfPanelSC*);
        return (*(Fn*)((uint8_t*)vtable + 0x10))(this);
    }
};

// @decomp va=0x140517120 symbol=CWin32Surface_SetPanelVisible status=cleaned name=CWin32Surface::SetPanelVisible subsys=vgui_and_input
extern "C" void CWin32Surface_SetPanelVisible(void* self, Win32SurfPanelSC* panel, bool bVisible)
{
    (void)self;
    if (panel->GetCtx())
    {
        // SW_SHOWNA (8) shows without activating; SW_HIDE (0) hides the window.
        if (bVisible)
            ShowWindow(panel->GetCtx()->m_hwnd, 8);
        else
            ShowWindow(panel->GetCtx()->m_hwnd, 0);
    }
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Win32 surface interface query, drawing primitives, and message pump
// ---------------------------------------------------------------------------

namespace Win32SurfaceImpl
{

struct Color32
{
    u8 r, g, b, a;
};

struct RECT
{
    int left, top, right, bottom;
};

struct MSG
{
    u8 data[0x30];
};

struct FontHandleEntry
{
    u8  pad_00[0x0c];
    int m_nX; // +0x0c
    int m_nY; // +0x10
};

struct FontLookupKey
{
    u32 a;
    u32 b;
    u32 c;
};

struct IVGuiSystem
{
    void** vtbl;
    void Stop()
    {
        reinterpret_cast<void(*)(void*)>(vtbl[0x48 / 8])(this);
    }
    bool IsRunning()
    {
        return reinterpret_cast<bool(*)(void*)>(vtbl[0xf8 / 8])(this);
    }
};

struct Win32Plat
{
    void** vtbl;
    struct Context* GetContext()
    {
        return reinterpret_cast<Context*(*)(void*)>(vtbl[0x10 / 8])(this);
    }
};

struct Context
{
    u8    pad_00[0x08];
    void* m_hDC; // +0x08
};

struct CWin32Surface
{
    void**           vtbl;            // +0x00
    u8               pad_08[0x50];
    Win32Plat*       m_pPlat;         // +0x58
    u8               pad_60[0x170];
    u8               m_FontTable[0x08]; // +0x1d0
    FontHandleEntry* m_pFontEntries;  // +0x1d8

    void DrawFilledRect(int x0, int y0, int x1, int y1)
    {
        reinterpret_cast<void(*)(void*, int, int, int, int)>(vtbl[0x80 / 8])(this, x0, y0, x1, y1);
    }
};

} // namespace Win32SurfaceImpl

namespace Win32SurfaceImpl {

extern "C"
{
    extern IVGuiSystem g_VGuiSystem;

    void ws_set_color_helper(CWin32Surface* self, Color32 c);
    __declspec(dllimport) void ws_SetTextColor(void* hdc, u32 colorref);
    __declspec(dllimport) int ws_EnumDisplayMonitors(void* hdc, void* clip, void* callback, RECT* out);
    void ws_monitor_cb();
    u16 ws_font_lookup(void* table, FontLookupKey* key);
    __declspec(dllimport) int ws_PeekMessageW(MSG* msg, void* hWnd, u32 minF, u32 maxF, u32 remove);
    __declspec(dllimport) int ws_GetMessageW(MSG* msg, void* hWnd, u32 minF, u32 maxF);
    __declspec(dllimport) int ws_TranslateMessage(MSG* msg);
    __declspec(dllimport) s64 ws_DispatchMessageW(MSG* msg);
}

static __forceinline int ws_strncmp(const char* s1, const char* s2, int maxLen)
{
    int n = maxLen;
    while (n > 0)
    {
        u8 c1 = static_cast<u8>(*s1);
        u8 c2 = static_cast<u8>(*s2);
        --n;
        if (c1 != c2)
            return c1 < c2 ? -1 : 1;
        if (c1 == 0)
            break;
        ++s1;
        ++s2;
    }
    return 0;
}

// @decomp va=0x140515750 symbol=CWin32Surface_DrawOutlinedRect status=cleaned name=CWin32Surface::DrawOutlinedRect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_DrawOutlinedRect(CWin32Surface* self, int x0, int y0, int x1, int y1)
{
    self->DrawFilledRect(x0, y0, x1, y0 + 1);
    self->DrawFilledRect(x0, y1 - 1, x1, y1);
    self->DrawFilledRect(x0, y0 + 1, x0 + 1, y1 - 1);
    self->DrawFilledRect(x1 - 1, y0 + 1, x1, y1 - 1);
}

// @decomp va=0x140518cc0 symbol=CWin32Surface_GetFontPos status=cleaned name=CWin32Surface::GetFontPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_GetFontPos(CWin32Surface* self, u32 font, int& outX, int& outY)
{
    FontLookupKey key;
    key.a = font;
    key.b = 0;
    key.c = 0;
    u32 idx = ws_font_lookup(self->m_FontTable, &key);
    if (idx == 0xffffu)
    {
        outY = 0;
        outX = 0;
        return;
    }
    FontHandleEntry* entry = &self->m_pFontEntries[idx];
    outX = entry->m_nX;
    outY = entry->m_nY;
}
} // namespace Win32SurfaceImpl