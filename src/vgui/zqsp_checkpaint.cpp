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
struct Button
{
    void** methods;
    byte pad[0x484 - 8];
    int disabled, background;
};
struct Check
{
    void** methods;
    byte pad[0x3c0 - 8];
    int light, dark, foreground, background;
    int style;
    Button* button;
};

static FORCEINLINE void Color(int& color)
{
    Call<0x68, void>(Surface_14D40B3B0, color);
    Call<0xc0, void>(Surface_14D40B3B0, color);
}
static FORCEINLINE void Rect(int left, int top, int right, int bottom)
{
    Call<0x80, void>(Surface_14D40B3B0, left, top, right, bottom);
}
}

// @decomp va=0x14049a340 symbol=CheckPaint_14049A340 status=cleaned name=CheckImage::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CheckPaint_14049A340(Check* self)
{
    auto** methods = self->methods;
    using SetFont = void (*)(Check*, int);
    reinterpret_cast<SetFont>(methods[0xb8 / 8])(self, Call<0x138, int>(self));
    if (!self->style)
    {
        if (Call<0x1f8, bool>(self->button) && Call<0xa18, bool>(self->button))
            Call<0xd0, void>(self, self->background);
        else
            Call<0xd0, void>(self, self->button->background);
        Call<0xf0, void>(self, 0, 1, 0x67);
        Call<0xd0, void>(self, self->light);
        Call<0xf0, void>(self, 0, 1, 0x65);
        Call<0xd0, void>(self, self->dark);
        Call<0xf0, void>(self, 0, 1, 0x66);
    }
    else
    {
        int x, y, w, h;
        Call<0x60, void>(self, &x, &y);
        Call<0x10, void>(self, &w, &h);
        ++x;
        w -= 2;
        ++y;
        h -= 2;
        if (Call<0x1f8, bool>(self->button) && Call<0xa18, bool>(self->button))
            Color(self->background);
        else
        {
            Call<0x68, void>(Surface_14D40B3B0, self->button->background);
            Call<0xc0, void>(Surface_14D40B3B0, self->button->background);
        }
        Rect(x + 1, y + 1, x + w - 1, y + h - 1);
        Color(self->light);
        Rect(x + 1, y, x + w - 1, y + 1);
        Rect(x, y + 1, x + 1, y + h - 1);
        Color(self->dark);
        Rect(x + 1, y + h - 1, x + w - 1, y + h);
        Rect(x + w - 1, y + 1, x + w, y + h - 1);
    }
    if (Call<0x8f8, bool>(self->button))
    {
        if (!Call<0x1f8, bool>(self->button))
            Call<0xd0, void>(self, self->button->disabled);
        else
        {
            using SetColor = void (*)(Check*, int);
            auto** table = static_cast<volatile Check*>(self)->methods;
            reinterpret_cast<SetColor>(table[0xd0 / 8])(self, self->foreground);
        }
        Call<0xf0, void>(self, 0, 2, 0x62);
    }
}
