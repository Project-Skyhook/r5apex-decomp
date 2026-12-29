// @decomp-flags /fp:precise
#include <intrin.h>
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
template<class T> struct Vector
{
    T* items;
    s64 capacity, growth;
    int count, spare;
};
struct Text
{
    void** methods;
    byte pad[0x20 - 8];
    const wchar_t* text;
    byte data[12];
    int width;
    byte spare[0x50 - 0x38];
    byte flags;
    byte gap[7];
    Vector<const wchar_t*> breaks;
    Vector<int> offsets;
};
extern "C" wchar_t Upper_1411C33E8(wchar_t);
extern "C" int Append_140490020(Vector<int>*);
extern "C" void Grow_1401E9C50(Vector<int>*, s64);
}

// @decomp va=0x1405015c0 symbol=CenterLines_1405015C0 status=cleaned name=TextImage::RecalculateCenterWrapIndents subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CenterLines_1405015C0(Text* self)
{
    self->offsets.count = 0;
    _ReadWriteBarrier();
    if (!(self->flags & 4) || !self->text || !Call<0x138, int>(self))
        return;
    int font = Call<0x138, int>(self);
    int width, height;
    Call<0x60, void>(self, &width, &height);
    float line = 0.f;
    int next = 0;
    for (const wchar_t* p = self->text; *p; ++p)
    {
        wchar_t ch = *p;
        if (self->flags & 0x20)
            ch = Upper_1411C33E8(ch);
        if (ch == L'\r')
            continue;
        if (ch == L'\n')
        {
            int i = Append_140490020(&self->offsets);
            self->offsets.items[i] = int((self->width - line) * 0.5);
            line = 0.f;
            continue;
        }
        if (ch == L'&' && !(self->flags & 0x40))
        {
            if (p[1] != ch)
                continue;
            ++p;
        }
        if (next != self->breaks.count && p == self->breaks.items[next])
        {
            int i = Append_140490020(&self->offsets);
            self->offsets.items[i] = int((self->width - line) * 0.5);
            line = 0.f;
            ++next;
        }
        line += Call<0x2e0, int>(Surface_14D40B3B0, font, int(ch));
    }

    Vector<int>& offsets = self->offsets;
    int i = offsets.count;
    s64 grow = s64(i + 1) - offsets.capacity;
    if (grow > 0)
        Grow_1401E9C50(&offsets, grow);
    ++offsets.count;
    offsets.items[i] = int((self->width - line) * 0.5);
}
