#include "tier0/platform.h"

namespace
{
struct PlayerList
{
    struct Methods
    {
        void* slots[269];
        bool (*SelectRow)(PlayerList*, u16, int, bool, bool, bool);
    }* methods;
    byte reserved[0x2e0];
    void** rows;
    byte reserved2[0x10];
    int count;
};
}

// @decomp va=0x140942110 symbol=PlayerList_SelectPanel_140942110 status=matched name=CPlayerList::vfunc_270 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool PlayerList_SelectPanel_140942110(PlayerList* list, void* panel)
{
    for (int i = 0; i < list->count; ++i)
    {
        if (panel == list->rows[i])
            return list->methods->SelectRow(list, static_cast<u16>(i), 1, true, true, false);
    }
    return false;
}
