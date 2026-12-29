// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <wchar.h>

// --- Merged from ui2_icon_paint.cpp ---
namespace src_u0 {
// Source Engine vguimatsurface: CIconImage::Paint implementation.

namespace
{
struct DrawingContext
{
    void* reserved;
    void* device;
};

struct ContextSource
{
    struct Methods
    {
        void* reserved[2];
        DrawingContext* (*GetContext)(ContextSource*);
    }* methods;
};

struct IconImage
{
    void* methods;
    void* icon;
    int x;
    int y;
    int width;
    int height;
};
}

extern "C" ContextSource* g_ContextSource_1641E5598;
extern "C" __declspec(dllimport) int DrawIconEx(void*, int, int, void*, int, int, unsigned, void*, unsigned);

// @decomp va=0x140518d40 symbol=PaintIconImage_140518D40 status=cleaned name=CIconImage::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintIconImage_140518D40(IconImage* image)
{
    if (image->icon && image->width && image->height)
    {
        void* device = g_ContextSource_1641E5598->methods->GetContext(g_ContextSource_1641E5598)->device;
        DrawIconEx(device, image->x, image->y, image->icon, image->width, image->height, 0, nullptr, 3);
    }
}
} // namespace src_u0

// --- Merged from ui2_surface_draw_text.cpp ---
namespace src_u1 {
// Source Engine vguimatsurface: CWin32Surface::vfunc_30 (DrawSurfaceText) implementation.


namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[35];
        void (*DrawCharacter)(Surface*, wchar_t);
    }* methods;
};
}

// @decomp va=0x140515a70 symbol=DrawSurfaceText_140515A70 status=cleaned name=CWin32Surface::vfunc_30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawSurfaceText_140515A70(Surface* surface, const wchar_t* text, intp length)
{
    if (text)
    {
        if (length >= 1)
            for (intp index = 0; index < length; ++index)
                surface->methods->DrawCharacter(surface, text[index]);
    }
}
} // namespace src_u1

// --- Merged from ui2_surface_helpers.cpp ---
namespace src_u2 {
// Source Engine vguimatsurface: CSurfaceDragDropTarget::QueryInterface and CWin32Surface::vfunc_34 (DrawNullTerminatedText) implementations.

namespace
{
struct InterfaceId
{
    u64 first;
    u64 second;
};
extern "C" const InterfaceId IID_IDropTarget;

struct Surface
{
    struct Methods
    {
        void* reserved[30];
        void (*DrawText)(Surface*, const wchar_t*, size_t);
    }* methods;
};
}

// @decomp va=0x1405130f0 symbol=QueryDropTarget_1405130F0 status=cleaned name=CSurfaceDragDropTarget::QueryInterface subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int QueryDropTarget_1405130F0(void* self, const volatile InterfaceId& iid, void** out)
{
    if (iid.first != IID_IDropTarget.first || iid.second != IID_IDropTarget.second)
        return 0x80004002;
    *out = self;
    return 0;
}

// @decomp va=0x140515ae0 symbol=DrawNullTerminatedText_140515AE0 status=cleaned name=CWin32Surface::vfunc_34 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawNullTerminatedText_140515AE0(Surface* surface, int, const wchar_t* text)
{
    surface->methods->DrawText(surface, text, wcslen(text));
}
} // namespace src_u2

// --- Merged from ui2_surface_kerning.cpp ---
namespace src_u3 {
// Source Engine vguimatsurface: CMatSystemSurface::vfunc_183 (GetSurfaceKerning) implementation.

namespace
{
struct FontManager
{
    void* entries;
};
}

extern "C" FontManager g_FontManager_1641E62C0;
extern "C" void MeasureGlyph_1405332D0(FontManager*, int, wchar_t, wchar_t, wchar_t, float*, float*, float*);

// @decomp va=0x1405435f0 symbol=GetSurfaceKerning_1405435F0 status=cleaned name=CMatSystemSurface::vfunc_183 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetSurfaceKerning_1405435F0(
    void*, int font, wchar_t ch, wchar_t previous, wchar_t next, float* width, float* left, float* right)
{
    *width = 0.0f;
    *left = 0.0f;
    if (font)
        MeasureGlyph_1405332D0(&g_FontManager_1641E62C0, font, ch, previous, next, width, left, right);
}
} // namespace src_u3
