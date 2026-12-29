// Straight-line and low-branch CWin32Surface, CMatSystemSurface, and drag-drop helpers.

#include <stdint.h>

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
