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
struct Bar
{
    byte pad[0x280];
    int direction, unused, gap, thickness;
    byte padding[0x14];
    int capColor;
};

static FORCEINLINE void Color(int color)
{
    Call<0x68, void>(Surface_14D40B3B0, color);
}

static FORCEINLINE void Rect(int x0, int y0, int x1, int y1)
{
    Call<0x80, void>(Surface_14D40B3B0, x0, y0, x1, y1);
}

static FORCEINLINE void Vertical(Bar* self, int& x, int& y, int height, int color, bool caps)
{
    if (caps)
    {
        Color(self->capColor);
        Rect(x, y, x + self->thickness, y + 4);
        Rect(x, height - y - 4, x + self->thickness, height - y);
    }
    Color(color);
    Rect(x, y + 6, x + self->thickness, height - y - 6);
}

static FORCEINLINE void Horizontal(Bar* self, int& x, int& y, int width, int color, bool caps)
{
    if (caps)
    {
        Color(self->capColor);
        Rect(x, y, x + 4, y + self->thickness);
        Rect(width - x - 4, y, width - x, y + self->thickness);
    }
    Color(color);
    Rect(x + 6, y, width - x - 6, y + self->thickness);
}
}

// @decomp va=0x140483260 symbol=PaintBar_140483260 status=cleaned name=PaintBarSegment subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintBar_140483260(Bar* self, int& x, int& y, int height, int width, int color, bool caps)
{
    switch (self->direction)
    {
    case 0:
        x += self->gap;
        Vertical(self, x, y, height, color, caps);
        x += self->thickness;
        break;
    case 1:
        x -= self->gap + self->thickness;
        Vertical(self, x, y, height, color, caps);
        break;
    case 2:
        y -= self->gap + self->thickness;
        Horizontal(self, x, y, width, color, caps);
        break;
    case 3:
        y += self->gap;
        Horizontal(self, x, y, width, color, caps);
        y += self->thickness;
        break;
    }
}
