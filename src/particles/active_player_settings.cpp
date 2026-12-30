#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalVarsPlayer
{
    u8 pad_00[0x34];
    s32 maxClients;         // +0x34
    u8 pad_38[0x40];
    u8* edictBase;          // +0x78
};
}

extern "C" GlobalVarsPlayer* g_pGlobals_14d4ec368;
extern "C" void* GetTargetFrom418_140fb3590(void* p418);
extern "C" void ApplyPlayerSettingsAsset_140DD6D40(u8* player, void* target, void* sub);
extern "C" s32 g_activeClientIdx_14d4ecbf4;

// @decomp va=0x140bf7340 symbol=Ent_ApplyToActivePlayer_140BF7340 status=cleaned name=sub_140bf7340 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_ApplyToActivePlayer_140BF7340(u8* self)
{
    s32 idx = g_activeClientIdx_14d4ecbf4 + 1;
    if (idx <= 0)
        return;
    GlobalVarsPlayer* g = g_pGlobals_14d4ec368;
    u8* player = nullptr;
    if (idx <= g->maxClients)
    {
        if (static_cast<s16>(idx) == -1)
            return;
        player = *reinterpret_cast<u8**>(g->edictBase + static_cast<s64>(static_cast<s16>(idx)) * 8 + 0x3c040);
        if (!player || *reinterpret_cast<s32*>(player + 0x6300) == 2)
            return;
    }
    _ReadWriteBarrier();
    if (!player)
        return;
    if (*reinterpret_cast<s32*>(self + 4) < 2)
        return;
    void* target = GetTargetFrom418_140fb3590(*reinterpret_cast<void**>(self + 0x418));
    if (target)
        ApplyPlayerSettingsAsset_140DD6D40(player, target, nullptr);
}
