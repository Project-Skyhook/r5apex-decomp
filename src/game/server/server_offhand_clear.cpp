#include <intrin.h>
#include "game/server/entity_handle_lookup.h"

namespace
{
static FORCEINLINE u8* ResolveHandle(u32 h)
{
    if (h != ~0u)
    {
        const auto& info = ServerHandles::g_EntInfoList_14241F1A8[u16(h)];
        if (info.serial == h >> 16)
            return info.entity;
    }
    return nullptr;
}
}

extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void ClearOffhand_140CDA9F0(u8*, int);

// @decomp va=0x140cdaad0 size=93 symbol=Entity_ClearOffhand_140CDAAD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ClearOffhand_140CDAAD0(u8* self, int index)
{
    if (unsigned(index) <= 5)
    {
        _ReadBarrier();
        if (u64(index) < 6 && ResolveHandle(*reinterpret_cast<u32*>(self + 0x16b4 + s64(index) * 4)))
            ClearOffhand_140CDA9F0(self, index);
    }
    else
        DevWarning_8ddb70("Invalid offhand index [%d].  Range is [0, %d]", index, 5);
}
