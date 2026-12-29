#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D40B3B0;
extern "C" Object Engine_141741310;
extern "C" void (*Prepare_14C1DF330)();
extern "C" Object* Overlay_14B37C3C0;
extern "C" Object* Manager_14D40B358;

struct Layer { byte data[24]; };
struct Layers
{
    Layer* items;
    byte pad[16];
    int count;
};
extern "C" void Begin_140283D70(Layers*, Layer*);
extern "C" void End_140283D90(Layers*, Layer*);
extern "C" void Paint_140283DB0(Layers*, Layer*);
}

// @decomp va=0x140283e10 symbol=PaintLayers_140283E10 status=cleaned name=PaintPanelLayers subsys=engine_core
extern "C" DECOMP_NOINLINE void PaintLayers_140283E10(Layers* self, void* panel, int flags)
{
    if (Call<0x20, bool>(&Engine_141741310))
        Prepare_14C1DF330();
    if (flags & 1)
    {
        for (int i = 0; i < self->count; ++i)
            Begin_140283D70(self, &self->items[i]);
        Call<0x468, void>(Surface_14D40B3B0, panel, true);
        for (int i = 0; i < self->count; ++i)
            End_140283D90(self, &self->items[i]);
        if (Overlay_14B37C3C0)
            Call<0x2f0, void>(Overlay_14B37C3C0);
    }
    if (flags & 2)
    {
        bool visible = Call<0xf8, bool>(Manager_14D40B358, panel);
        Call<0xf0, void>(Manager_14D40B358, panel, false);
        for (int i = 0; i < self->count; ++i)
            Paint_140283DB0(self, &self->items[i]);
        Call<0xf0, void>(Manager_14D40B358, panel, visible);
        for (int i = 0; i < self->count; ++i)
            Begin_140283D70(self, &self->items[i]);
        Call<0x470, void>(Surface_14D40B3B0, panel);
        for (int i = 0; i < self->count; ++i)
            End_140283D90(self, &self->items[i]);
    }
}
