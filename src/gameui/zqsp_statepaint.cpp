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
extern "C" Object* Manager_14D40B358;
struct Setting
{
    byte pad[0x6c];
    int value;
};
struct Panel
{
    void** methods;
    byte pad[0x485 - 8];
    bool painted;
    byte gap[0x494 - 0x486];
    int type;
    byte extra[0x4bc - 0x498];
    int width;
    byte data[12];
    unsigned color;
    byte rest[0x4f8 - 0x4d0];
    int thickness, reserved;
    int normal, selected, size;
    byte other[4];
    byte pixels[1];
};
extern "C" Setting* Enabled_1423325A8;
extern "C" void Update_1409495A0(Panel*);
extern "C" int State_140944F10(Panel*);
}

// @decomp va=0x140946120 symbol=StatePaint_140946120 status=cleaned name=StatePaint subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void StatePaint_140946120(Panel* self)
{
    self->painted = false;
    if (self->type == 7)
    {
        if (!Enabled_1423325A8->value)
            return;
    }
    else if (self->type == 3)
        Update_1409495A0(self);

    struct Color { byte r, g, b, a; };
    int w, h;
    auto* manager = Manager_14D40B358;
    auto** getSize = manager->methods + 0x60 / 8;
    using GetSize = void (*)(Object*, void*, int*, int*);
    reinterpret_cast<GetSize>(*getSize)(manager, Call<0, void*>(self), &w, &h);
    int x = 0;
    if ((self->type == 5 || self->type == 6) && State_140944F10(self) == 4 && self->width)
        w = self->width;
    if (self->type == 10)
        x = h;
    bool draw = false;
    int state = State_140944F10(self);
    switch (state)
    {
    case 0: case 1: case 3:
        draw = false;
        break;
    case 2: case 4:
        draw = true;
        break;
    }
    if (self->type == 10)
    {
        Color white = {255, 255, 255, 255};
        Call<0x68, void>(Surface_14D40B3B0, white);
        if (state == 2)
        {
            Call<0x588, void>(Surface_14D40B3B0, self->selected, self->size, self->pixels);
            Call<0x158, void>(Surface_14D40B3B0, self->selected);
        }
        else
            Call<0x158, void>(Surface_14D40B3B0, self->normal);
        Call<0x168, void>(Surface_14D40B3B0, 0, 0, w, h);
    }
    else if (draw)
    {
        Call<0x68, void>(Surface_14D40B3B0, self->color);
        int top = (h - self->thickness) / 2;
        Call<0x80, void>(Surface_14D40B3B0, x, top, x + w, top + self->thickness);
    }
}
