#include "game/server/entity_handle_lookup.h"
#include <intrin.h>

namespace
{
static FORCEINLINE u8* ResolveHandle(u32 h)
{
    if (h != ~0u)
    {
        if (ServerHandles::g_EntInfoList_14241F1A8[u16(h)].serial == (h >> 16))
            return ServerHandles::g_EntInfoList_14241F1A8[u16(h)].entity;
    }
    return nullptr;
}

struct Globals
{
    u8 reserved[0x78];
    u8* edicts;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void DevWarning_8ddb70(const char*, ...);

static FORCEINLINE void MarkDirty(u8* ent)
{
    s16 index = *reinterpret_cast<s16*>(ent + 0x58);
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<short*>(gpGlobals_14D4EC368->edicts + 0x40) + index, 0x200);
}
}

// @decomp va=0x140ddd7e0 size=213 symbol=Player_SetAttachment_140DDD7E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetAttachment_140DDD7E0(u8* self, u8* ent, int index)
{
    if (!ent && index > 0)
    {
        DevWarning_8ddb70("No entity given");
        return;
    }
    if (index < 0)
    {
        DevWarning_8ddb70("Invalid attachment index given");
        return;
    }

    u32& handle = *reinterpret_cast<u32*>(self + 0x6864);
    if (ResolveHandle(handle) != ent)
    {
        MarkDirty(self);
        if (ent)
            handle = *reinterpret_cast<u32*>(ent + 8);
        else
            handle = ~0u;
    }
    int& attachment = *reinterpret_cast<int*>(self + 0x6868);
    if (attachment != index)
    {
        MarkDirty(self);
        attachment = index;
    }
}
