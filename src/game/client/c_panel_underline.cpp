#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* reserved[240];
        void (*Position)(Panel*, int&, int&);
        void* reserved2[54];
        u32* (*Color)(Panel*, u32*);
    }* methods;
};
struct Layout
{
    struct Methods
    {
        void* reserved[12];
        void (*Size)(Layout*, void*, int&, int&);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[13];
        void (*SetColor)(Surface*, u32);
        void* reserved70[6];
        void (*DrawLine)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Layout* g_Layout_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void PaintBase_1404ABBC0(Panel*);
}

// @decomp va=0x140925a50 symbol=DrawPanelUnderline_140925A50 status=cleaned name=DrawPanelUnderline subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawPanelUnderline_140925A50(Panel* self)
{
    PaintBase_1404ABBC0(self);
    int width, height, left, top;
    Layout* layout = g_Layout_14D40B358;
    auto* layoutMethods = layout->methods;
    void* handle = self->methods->Handle(self);
    layoutMethods->Size(layout, handle, width, height);
    self->methods->Position(self, left, top);
    int x = left;
    int y = height - 4;
    Surface* surface = g_Surface_14D40B3B0;
    auto* methods = surface->methods;
    u32 color;
    u32* value = self->methods->Color(self, &color);
    methods->SetColor(surface, *value);
    surface = g_Surface_14D40B3B0;
    surface->methods->DrawLine(surface, 0, y, x, y);
}
