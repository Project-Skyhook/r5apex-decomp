// @decomp-flags /fp:precise
#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

using Query = bool (*)(u8*, bool);
extern "C" bool CheckWeapon_140A5C6F0(u8*);
extern "C" bool CheckParentState_1407D4D00(u8*, bool);

// @decomp va=0x1407e8380 symbol=CheckChildState_1407E8380 status=cleaned name=CheckChildState subsys=animation
extern "C" DECOMP_NOINLINE bool CheckChildState_1407E8380(u8* self, bool option)
{
    u8 flags = u8(*reinterpret_cast<u32*>(self + 0x3ec) >> 11);
    if (flags & 1)
        return false;
    u8* weapon = ResolveClientHandle(*reinterpret_cast<u32*>(self + 0x1ac4));
    if (*reinterpret_cast<int*>(self + 0x1b18) >= 0 && weapon && CheckWeapon_140A5C6F0(weapon))
        return false;
    u32 handle;
    _addcarry_u32(0, *reinterpret_cast<const u32*>(self + 0x16d8), 0, &handle);
    u8* child = ResolveClientHandle(handle);
    if (child)
        return (*reinterpret_cast<Query**>(child))[0x6a0 / 8](child, option);
    return CheckParentState_1407D4D00(self, option);
}
