#include "game/server/entity_handle_lookup.h"

using namespace ServerHandles;

extern "C" void DevWarning_8ddb70(const char*, ...);

// @decomp va=0x140d64ea0 size=111 symbol=Entity_IsDescendantOf_140D64EA0 status=cleaned name=sub_140d64ea0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_IsDescendantOf_140D64EA0(u8* self, u8* ent)
{
    u64 steps = 0;
    while (ent)
    {
        if (ent == self)
            return true;
        u32 h = *reinterpret_cast<u32*>(ent + 0x310);
        if (IsAssigned(h))
        {
            auto* info = &g_EntInfoList_14241F1A8[static_cast<u16>(h)];
            ent = (static_cast<u32>(info->serial) == (h >> 16)) ? info->entity : nullptr;
        }
        else
        {
            ent = nullptr;
        }
        if (++steps > 1000)
        {
            DevWarning_8ddb70("Unreasonably long parenting chain.");
            return true;
        }
    }
    return false;
}
