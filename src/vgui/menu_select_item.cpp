#include "tier1/utlvector.h"

namespace
{
struct Panel
{
    void** methods;
};

template<int Slot, class Result, class... Args>
FORCEINLINE Result Call(Panel* panel, Args... args)
{
    using Method = Result (*)(Panel*, Args...);
    return reinterpret_cast<Method>(panel->methods[Slot / 8])(panel, args...);
}

struct Menu : Panel
{
    struct Slot
    {
        Panel* item;
        int prev, next;
    };

    byte base[0x284];
    int page;
    Panel* scrollbar;
    Slot* slots;
    unsigned capacity;
    byte state[12];
    int head, tail, freeHead, count, reserved, last;
    byte gap[0x28];
    CUtlVector<int> order;
    byte flags[0x48];
    int active;
    byte settings[0x24];
    wchar_t search[256];
    int length;
    double lastTime;

    FORCEINLINE bool IsValid(int index) const
    {
        return unsigned(index) < capacity && index <= last &&
            (slots[index].prev != index || slots[index].next == index);
    }
};

extern "C" void CloseOtherMenus_140510D30(Menu*);
}

// @decomp va=0x140510df0 symbol=SelectItem_140510DF0 status=cleaned name=Menu::SelectItemByID subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SelectItem_140510DF0(Menu* self, int id)
{
    [self, id]()
    {
        CloseOtherMenus_140510D30(self);
        auto* order = &self->order;
        int index = -1;
        for (int i = 0; i < order->Count(); ++i)
        {
            if ((*order)[i] == id)
            {
                index = i;
                break;
            }
        }
        if (index == -1)
            return;
        if (Call<0x138, bool>(self->scrollbar))
        {
            int value = Call<0x780, int>(self->scrollbar);
            if (index > value + (self->page - 1) || index < Call<0x780, int>(self->scrollbar))
            {
                if (!Call<0x138, bool>(self->scrollbar))
                    return;
                Call<0x778, void>(self->scrollbar, index);
            }
        }

        int active = self->active;
        if (self->IsValid(active) && !Call<0x8D0, bool>(self->slots[self->active].item))
            Call<0xA08, void>(self->slots[self->active].item);
    }();
}
