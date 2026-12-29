#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" void* g_Input_14D40B3B8;
static FORCEINLINE bool Down(int key)
{
    return Call<0x90, bool>(g_Input_14D40B3B8, key);
}

struct Items
{
    int* data;
    s64 capacity, grow;
    int count;
    FORCEINLINE int Find(int item)
    {
        for (int i = 0; i < count; ++i)
            if (data[i] == item)
                return i;
        return -1;
    }
};
struct ListPanel
{
    byte reserved[0x330];
    Items rows;
    byte pad[0x30];
    int column;
    byte flags;
    byte pad2[11];
    Items selected;
    int anchor;
};
static_assert(sizeof(Items) == 32, "");
extern "C" void Toggle_1404B3780(ListPanel*, int);
}

// @decomp va=0x1404b3940 symbol=SelectRow_1404B3940 status=cleaned name=vgui__ListPanel__SelectRow subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SelectRow_1404B3940(ListPanel* self, int button, int, int, int row, int column)
{
    if (row < 0 || row >= self->rows.count)
    {
        Call<0x8F0>(self);
        return;
    }
    int item = self->rows.data[row];
    if (button == 109 && self->selected.Find(item) >= 0)
        return;
    if (self->flags & 8)
    {
        if (Down(83) || Down(84))
        {
            if (self->anchor == item && self->column == column && self->selected.count == 1)
                Call<0x8F0>(self);
            else
                Call<0x928>(self, item, column);
            return;
        }
        Call<0x928>(self, item, column);
        return;
    }
    if (!(self->flags & 16))
    {
        Call<0x910>(self, item);
        return;
    }
    else
    {
        if (Down(79) || Down(80))
        {
            int previous;
            if (self->anchor != -1)
                previous = self->rows.Find(self->anchor);
            else
                previous = row;
            _ReadWriteBarrier();
            int first, last;
            if (row < previous)
            {
                first = row;
                last = previous;
            }
            else
            {
                first = previous;
                last = row;
            }
            if (!Down(83) && !Down(84))
                Call<0x8F0>(self);
            for (int i = first; i <= last; ++i)
            {
                int id = self->rows.data[i];
                if (self->selected.Find(id) < 0)
                    Call<0x908>(self, id);
            }
            return;
        }
        if (Down(83) || Down(84))
        {
            Toggle_1404B3780(self, item);
            return;
        }
        Call<0x910>(self, item);
    }
}
