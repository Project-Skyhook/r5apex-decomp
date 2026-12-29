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
struct Frame
{
    void** methods;
    byte pad[0x214 - 8];
    int topLeft, gap1, topRight, gap2, bottomRight, gap3, bottomLeft;
    byte mask;
};
struct Color { byte r, g, b, a; };

static FORCEINLINE void Rect(int x0, int y0, int x1, int y1)
{
    Call<0x80, void>(Surface_14D40B3B0, x0, y0, x1, y1);
}
static FORCEINLINE void Texture(int index)
{
    Call<0x158, void>(Surface_14D40B3B0, index);
}
static FORCEINLINE void Textured(int x0, int y0, int x1, int y1)
{
    Call<0x168, void>(Surface_14D40B3B0, x0, y0, x1, y1);
}
}

// @decomp va=0x1404cf6a0 symbol=RoundFrame_1404CF6A0 status=cleaned name=Panel::DrawRoundedBox subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RoundFrame_1404CF6A0(Frame* self, int x, int y, int w, int h,
    Color color, float alpha, bool hollow, bool rounded)
{
    if (rounded && (self->topLeft == -1 || self->topRight == -1 ||
        self->bottomRight == -1 || self->bottomLeft == -1))
        return;
    color.a = byte(int(color.a * alpha));
    int dx, dy;
    if (rounded)
        Call<0x5a8, void>(self, &dx, &dy);
    else
        dy = dx = 0;
    Call<0x68, void>(Surface_14D40B3B0, color);
    Rect(x + dx, y, x + w - dx, y + dy);
    if (!hollow)
        Rect(x, y + dy, x + w, y + h - dy);
    else
    {
        Rect(x, y + dy, x + dx, y + h - dy);
        Rect(x + w - dx, y + dy, x + w, y + h - dy);
    }
    Rect(x + dx, y + h - dy, x + w - dx, y + h);

    if (rounded && (self->mask & 1))
    {
        Texture(self->topLeft);
        Textured(x, y, x + dx, y + dy);
    }
    else
        Rect(x, y, x + dx, y + dy);

    if (rounded && (self->mask & 2))
    {
        Texture(self->topRight);
        Textured(x + w - dx, y, x + w, y + dy);
    }
    else
        Rect(x + w - dx, y, x + w, y + dy);

    if (rounded && (self->mask & 4))
    {
        Texture(self->bottomLeft);
        Textured(x, y + h - dy, x + dx, y + h);
    }
    else
        Rect(x, y + h - dy, x + dx, y + h);

    if (rounded && (self->mask & 8))
    {
        Texture(self->bottomRight);
        Textured(x + w - dx, y + h - dy, x + w, y + h);
    }
    else
        Rect(x + w - dx, y + h - dy, x + w, y + h);
}
