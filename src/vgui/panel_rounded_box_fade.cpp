#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace FadeRun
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

static FORCEINLINE void Fade(int x0, int y0, int x1, int y1, u32 a, u32 b, bool horizontal)
{
    Call<0x490, void>(Surface_14D40B3B0, x0, y0, x1, y1, a, b, horizontal);
}
static FORCEINLINE void Texture(int index)
{
    Call<0x158, void>(Surface_14D40B3B0, index);
}
static FORCEINLINE void Textured(int x0, int y0, int x1, int y1)
{
    Call<0x168, void>(Surface_14D40B3B0, x0, y0, x1, y1);
}

// @decomp va=0x1404cfa40 symbol=FadeFrame_1404CFA40 status=cleaned name=Panel::DrawRoundedBoxFade subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FadeFrame_1404CFA40(Frame* self, int x, u32 y, int w, int h,
    u32 color, float alpha, u32 start, u32 end, bool horizontal, bool hollow)
{
    if (self->topLeft == -1 || self->topRight == -1 ||
        self->bottomRight == -1 || self->bottomLeft == -1)
        return;
    if (Call<0x448, float>(Surface_14D40B3B0) == 0.f)
        return;
    int opacity = int(reinterpret_cast<byte*>(&color)[3] * alpha);
    reinterpret_cast<byte*>(&color)[3] = byte(opacity);
    int dx, dy;
    Call<0x5a8, void>(self, &dx, &dy);
    auto surface = static_cast<Object* volatile&>(Surface_14D40B3B0);
    auto tint = static_cast<const volatile u32&>(color);
    bool direction = static_cast<const volatile bool&>(horizontal);

    Call<0x68, void>(surface, tint);
    if (!direction)
    {
        Fade(x + dx, y, x + w - dx, y + dy, start, start, direction);
        if (!hollow)
            Fade(x, y + dy, x + w, y + h - dy, start, end, direction);
        else
        {
            Fade(x, y + dy, x + dx, y + h - dy, start, end, direction);
            Fade(x + w - dx, y + dy, x + w, y + h - dy, start, end, direction);
        }
        Fade(x + dx, y + h - dy, x + w - dx, y + h, end, end, direction);
    }
    else
    {
        Fade(x, y + dy, x + dx, y + h - dy, start, start, direction);
        if (!hollow)
            Fade(x + dx, y, x + w - dx, y + h, start, end, horizontal);
        Fade(x + w - dx, y + dy, x + w, y + h - dy, end, end, horizontal);
    }

    int startAlpha = int((start / 255.f) * byte(opacity));
    int endAlpha = int((end / 255.f) * byte(opacity));
    reinterpret_cast<byte*>(&color)[3] = byte(startAlpha);
    Call<0x68, void>(Surface_14D40B3B0, color);
    self = reinterpret_cast<Frame*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(self))));
    Texture(self->topLeft);
    Textured(x, y, x + dx, y + dy);
    if (!horizontal)
    {
        Texture(self->topRight);
        Textured(x + w - dx, y, x + w, y + dy);
        reinterpret_cast<byte*>(&color)[3] = byte(endAlpha);
        Call<0x68, void>(Surface_14D40B3B0, color);
        Texture(self->bottomRight);
        Textured(x + w - dx, y + h - dy, x + w, y + h);
        Texture(self->bottomLeft);
        Textured(x, y + h - dy, x + dx, y + h);
    }
    else
    {
        Texture(self->bottomLeft);
        Textured(x, y + h - dy, x + dx, y + h);
        reinterpret_cast<byte*>(&color)[3] = byte(endAlpha);
        Call<0x68, void>(Surface_14D40B3B0, color);
        Texture(self->topRight);
        Textured(x + w - dx, y, x + w, y + dy);
        Texture(self->bottomRight);
        Textured(x + w - dx, y + h - dy, x + w, y + h);
    }
}

}
