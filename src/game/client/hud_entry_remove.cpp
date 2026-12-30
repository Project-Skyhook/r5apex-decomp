#include "tier0/platform.h"

namespace
{
struct Entries
{
    void* items[1024];
    size_t count;

    FORCEINLINE void Remove(void* item)
    {
        void** current = items + count;
        while (current != items)
        {
            if (*--current == item)
            {
                *current = nullptr;
                break;
            }
        }
    }
};

extern "C" Entries g_First_1693BE9E0;
extern "C" Entries g_Second_1693C09E8;
}

// @decomp va=0x1409b50a0 symbol=Hud_RemoveFirstEntry_1409B50A0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_RemoveFirstEntry_1409B50A0(void* item)
{
    g_First_1693BE9E0.Remove(item);
    return 0;
}

// @decomp va=0x1409b50e0 symbol=Hud_RemoveSecondEntry_1409B50E0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_RemoveSecondEntry_1409B50E0(void* item)
{
    g_Second_1693C09E8.Remove(item);
    return 0;
}
