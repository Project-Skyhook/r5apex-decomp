#include "tier0/platform.h"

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

using namespace Win32SurfaceImpl;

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

