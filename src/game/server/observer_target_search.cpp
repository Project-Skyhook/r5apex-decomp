#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct GlobalVars
{
    u8 pad00[0x10];
    float m_flCurTime;
    u8 pad14[0x20];
    s32 maxClients;
    u8 pad38[0x40];
    u8** pEdicts;
};
extern "C" GlobalVars* gpGlobals_14D4EC368;
extern "C" bool Player_CanObserveTarget_140DBD2B0(u8* self, u8* target, GlobalVars*, bool allowOtherState, bool requireFlag);
}

// @decomp va=0x140dbd3c0 size=204 symbol=FindMatchingPlayer_140DBD3C0 status=cleaned name=FindMatchingPlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* FindMatchingPlayer_140DBD3C0(
    u8* self, bool reverse)
{
    s32 idx = reverse ? gpGlobals_14D4EC368->maxClients : 1;
    s32 step = reverse ? -1 : 1;
    for (s32 count = 0; count < gpGlobals_14D4EC368->maxClients; idx += step, ++count)
    {
        u8* player = nullptr;
        if (idx > 0 && idx <= gpGlobals_14D4EC368->maxClients)
        {
            if (static_cast<s16>(idx) != -1)
                player = gpGlobals_14D4EC368->pEdicts[0x3c040 / 8 + static_cast<s64>(static_cast<s16>(idx))];
            if (!player || *reinterpret_cast<s32*>(player + 0x6300) == 2)
                player = nullptr;
        }
        if (Player_CanObserveTarget_140DBD2B0(self, player, gpGlobals_14D4EC368, false, true))
            return player;
    }
    return nullptr;
}
