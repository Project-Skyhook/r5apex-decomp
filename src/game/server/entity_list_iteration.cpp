#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CEntInfo48
{
    u8* m_pEntity;
    u32 serial;
    u32 reserved;
    CEntInfo48* previous;
    CEntInfo48* m_pNext;
    u8 tail[0x10];
};
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" CEntInfo48* g_pFirstEnt_14271F1A8;
}

// @decomp va=0x140d37120 size=74 symbol=Ent_GetNextEntity_140D37120 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Ent_GetNextEntity_140D37120(u8* self, u8* startEnt)
{
    CEntInfo48* info;
    if (!startEnt)
    {
        info = g_pFirstEnt_14271F1A8;
        if (info)
            return info->m_pEntity;
    }
    else
    {
        u32 h = *reinterpret_cast<u32*>(startEnt + 8);
        int idx = h == ~0u ? 65535 : int(h & 65535);
        // Form the slot address before testing the current link.
        u64 address;
        _addcarry_u64(0, sizeof(CEntInfo48) * idx, reinterpret_cast<u64>(g_EntList_14241F1A8), &address);
        auto* cur = reinterpret_cast<CEntInfo48*>(address);
        if (cur)
        {
            info = cur->m_pNext;
            if (info)
                return info->m_pEntity;
        }
    }
    return nullptr;
}
