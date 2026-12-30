#include <intrin.h>
#include "game/server/entity_handle_lookup.h"

namespace
{
using namespace ServerHandles;
struct EHandle
{
    u32 index;
    FORCEINLINE u8* Get() const;
};
FORCEINLINE u8* EHandle::Get() const
{
    if (index != 0xFFFFFFFFu)
    {
        Entry* e = &g_EntInfoList_14241F1A8[static_cast<u16>(index)];
        if (e->serial == (index >> 16))
            return e->entity;
    }
    return nullptr;
}
}

// @decomp va=0x140bde620 symbol=Player_GetActiveTargetFlag_140BDE620 status=cleaned name=Player_GetActiveTargetFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 Player_GetActiveTargetFlag_140BDE620(u8* player)
{
    if (reinterpret_cast<EHandle*>(player + 0x6878)->Get())
        return player[0x6884];
    u32 h = *reinterpret_cast<u32*>(player + 0x6890);
    u32 key;
    _addcarry_u32(0, 0, h, &key);
    if (h != 0xFFFFFFFFu)
    {
        Entry& e = g_EntInfoList_14241F1A8[static_cast<u16>(key)];
        if (e.serial == (h >> 16) && e.entity)
            return player[0x68a0];
    }
    return 0;
}
