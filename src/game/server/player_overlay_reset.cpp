#include "tier0/platform.h"
#include "game/server/entity_handle_lookup.h"

extern "C" void Player_ClearLinkedEntity_140BF5750(u8* self, bool bFlag);
extern "C" void EntSetModelState_140B55190(u8* self, bool bFlag);
extern "C" void CleanupSubEntA_140B468C0(u8* sub);
extern "C" void Server_ClearVal4C4AndTail_140F937B0(u8* sub);

namespace
{
using namespace ServerHandles;

struct Globals
{
    u8 pad[0x78];
    u8* entries;
};
extern "C" Globals* globals_14D4EC368;
static FORCEINLINE void MarkEdictChanged(u8* entity)
{
    s16 index = *reinterpret_cast<s16*>(entity + 0x58);
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<short*>(globals_14D4EC368->entries) + index + 32, 0x200);
}

static FORCEINLINE u8* ResolveHandle(unsigned handle)
{
    if (!IsAssigned(handle))
        return nullptr;
    Entry& slot = g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}
}

// @decomp va=0x140ddc2f0 size=216 symbol=Player_ResetOverlayState_140DDC2F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_ResetOverlayState_140DDC2F0(u8* self, bool bFlag)
{
    Player_ClearLinkedEntity_140BF5750(self, bFlag);
    if (!bFlag)
    {
        if (*reinterpret_cast<s32*>(self + 0x1704) != 0)
        {
            MarkEdictChanged(self);
            *reinterpret_cast<s32*>(self + 0x1704) = 0;
            EntSetModelState_140B55190(self, true);
        }
        u8* sub = ResolveHandle(*reinterpret_cast<u32*>(self + 0x633c));
        if (sub)
        {
            CleanupSubEntA_140B468C0(sub);
            Server_ClearVal4C4AndTail_140F937B0(sub);
        }
    }
    MarkEdictChanged(self);
    *reinterpret_cast<s32*>(self + 0x6914) = 0;
}
