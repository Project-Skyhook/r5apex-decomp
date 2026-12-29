// @decomp-flags /Od
// vgui::TextEntry single text-run rendering helper
#include "tier0/platform.h"
#include <float.h>

namespace TextRendering
{
struct alignas(8) Vec2 { float x, y; };
struct alignas(16) Vec4 { float a, b, c, d; };
struct alignas(16) DrawParams
{
    Vec4 color;
    u8 reserved[48];
    Vec4 clip;
    Vec2 origin;
    float size, maxWidth;
    int pad;
    bool multiline;
    u8 gap;
    u16 font;
    u8 marked;
    u8 gap2[0x17];
};
struct Surface;
struct SurfaceMethods
{
    void* pad[13];
    void (*color)(Surface*, u32);
    void* gap[2];
    void (*fill)(Surface*, int, int, int, int);
    void* gap2[17];
    void (*draw)(Surface*, const char*, const u16*, DrawParams*);
    void* gap3[60];
    void (*measure)(Surface*, u16, const u16*, int, bool, int*, int*);
    void* gap4[62];
    void (*convert)(Surface*, const u16*, u16*, int);
    void* gap5[7];
    Vec4* (*rgba)(Surface*, Vec4*, u32);
};
struct Surface { SurfaceMethods* methods; };
struct Entry;
struct Methods
{
    void* pad[9];
    void (*clip)(Entry*, int*, int*, int*, int*);
};
struct Entry
{
    Methods* methods;
    u8 pad[0x420];
    u8 text[32];
};
}
using namespace TextRendering;
extern "C" const char DrawText_14138E528[];
extern "C" Surface* Surface_1401FD8E0();
extern "C" u16* At_1403A6AE0(void*, int);
extern "C" int Copy_1411C31F0(u16*, size_t, const u16*, size_t);
extern "C" void GetPos_1404C3830(Entry*, int*, int*);
extern "C" void Init_140281A30(DrawParams*);
extern "C" Vec2* Vec_1402292B0(Vec2*, float, float);
extern "C" Vec4* Rect_1401F8F60(Vec4*, float, float, float, float);
extern "C" void* Data_1401F8F80(void*);

// @decomp va=0x1404f2210 symbol=TextEntry_DrawRun status=cleaned name=shared_vfunc_4f2210 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int TextEntry_DrawRun(Entry* self, int x, int y, int start, int end,
    u16 font, int size, u32 color, u32 highlight, bool selected, int marked)
{
    int length = end - start;
    u16 source[2048], buffer[2048];
    Copy_1411C31F0(source, 2048, At_1403A6AE0(self->text, start), length);
    Surface* converter = Surface_1401FD8E0();
    converter->methods->convert(converter, source, buffer, 2048);
    int px, py, width, height;
    GetPos_1404C3830(self, &px, &py);
    Surface* metrics = Surface_1401FD8E0();
    metrics->methods->measure(metrics, font, buffer, size, false, &width, &height);
    int left, top, right, bottom;
    self->methods->clip(self, &left, &top, &right, &bottom);
    if (selected)
    {
        Surface* background = Surface_1401FD8E0();
        background->methods->color(background, color);
        Surface* rect = Surface_1401FD8E0();
        rect->methods->fill(rect, x, y, x + width, y + size);
        Surface* foreground = Surface_1401FD8E0();
        foreground->methods->color(foreground, highlight);
    }
    DrawParams params;
    Init_140281A30(&params);
    params.font = font;
    params.size = float(size);
    u32 tint;
    if (selected)
        tint = highlight;
    else
        tint = color;
    Surface* colors = Surface_1401FD8E0();
    Vec4 rgba, clip;
    Vec2 origin;
    params.color = *colors->methods->rgba(colors, &rgba, tint);
    params.origin = *static_cast<Vec2*>(Data_1401F8F80(Vec_1402292B0(&origin, float(px + x), float(py + y))));
    params.clip = *static_cast<Vec4*>(Data_1401F8F80(Rect_1401F8F60(&clip, float(left), float(top), float(right - left), float(bottom - top))));
    params.maxWidth = FLT_MAX;
    params.multiline = false;
    params.marked = u8(marked);
    Surface* surface = Surface_1401FD8E0();
    surface->methods->draw(surface, DrawText_14138E528, buffer, &params);
    return width;
}
