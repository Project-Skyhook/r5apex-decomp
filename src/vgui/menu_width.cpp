// @decomp-flags /d2ssa-sdsu-trees- /d2ssa-pre-
#include "tier0/platform.h"

namespace MenuLayout
{
struct Object { void** methods; };
struct Slot { Object* item; int prev, next; };
template<typename T> struct List
{
    T* items;
    s64 capacity, growth;
    int count;
};
struct Menu : Object
{
    byte base[0x278];
    int itemHeight, width, minimum;
    Object* scroll;
    Slot* slots;
    unsigned capacity;
    byte state[12];
    int head, tail;
    int freeHead, count, reserved, last;
    byte gap[8];
    List<int> visible;
    List<int> order;
    List<int> separators;
    List<Object*> bars;
    byte flags;
    int calculated;
};
template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}
}
using namespace MenuLayout;

// @decomp va=0x14050e610 symbol=Menu_CalculateWidth status=matched name=sub_14050e610 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Menu_CalculateWidth(Menu* self)
{
    if (!(self->flags & 4))
        return;
    self->calculated = 0;
    if (!self->width && self->head != -1)
    {
        int i = self->head;
        Slot* slots = self->slots;
        do
        {
            int width, height;
            Call<241, void>(slots[i].item, &width, &height);
            if (width > self->calculated - 8)
                self->calculated = width + 8;
            slots = self->slots;
            i = slots[i].next;
        } while (i != -1);
    }
    if (self->calculated < self->minimum)
        self->calculated = self->minimum;
    self->flags &= ~4;
}
