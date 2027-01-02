// @decomp-flags /d2SSAOptimizerCFG-
// Server entity handle ring buffer push.
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityHandleRing
{
struct CEntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    u32 pad0c;
    u64 pad10[4];
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    u8* m_pEdicts;
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (static_cast<s32>(handle) != -1)
    {
        if (g_EntInfoList_14241F1A8[static_cast<u16>(handle)].m_SerialNumber == static_cast<s32>(handle >> 16))
            return g_EntInfoList_14241F1A8[static_cast<u16>(handle)].m_pEntity;
    }
    return nullptr;
}

static FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}

// @decomp va=0x140c27910 size=329 status=cleaned symbol=Ent_PushHandleRing_140C27910 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_PushHandleRing_140C27910(u8* self, u8* target)
{
    u32* ring = reinterpret_cast<u32*>(self + 0x1558);
    s32* pHead = reinterpret_cast<s32*>(self + 0x1578);
    s32* pCount = reinterpret_cast<s32*>(self + 0x157c);

    if (*pCount > 0)
    {
        s32 last = (*pHead + *pCount - 1) % 8;
        if (ResolveHandle(ring[last]) == target)
            return;
    }

    s32 slot = (*pHead + *pCount) % 8;
    if (*pCount == 8)
    {
        NetworkStateChanged_0200(self);
        *pHead = (*pHead + 1) % 8;
    }
    else
    {
        NetworkStateChanged_0200(self);
        *pCount = *pCount + 1;
    }
    NetworkStateChanged_0200(self);
    u32* dest = &ring[slot];
    if (target)
        *dest = *reinterpret_cast<u32*>(target + 8);
    else
        *dest = 0xffffffffu;
}
} // namespace EntityHandleRing
