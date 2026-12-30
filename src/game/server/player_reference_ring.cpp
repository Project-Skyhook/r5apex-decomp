#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerReferences
{
struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;
    u8 pad[0x6d7c - 12];
    u32 m_hRef6d7c;
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity;     // +0x00
    s32 m_SerialNumber;         // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct EdictTable
{
    u8 pad00[0x3c040];
    CBaseEntity* m_ents[16384];     // +0x3c040
};

struct CGlobalVarsBase
{
    u8 pad00[0x34];
    s32 m_nMaxClients;          // +0x34
    u8 pad38[0x04];
    s32 m_nGameState;           // +0x3c
    s32 m_nTickCount;           // +0x40
    u8 pad44[0x34];
    EdictTable* m_pEdicts;      // +0x78
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern CEntInfo48 g_EntList_14241F1A8[];
    extern CBaseEntity* g_RefRing_169582F00[];
    extern s32 g_nRefRingIdx_14D4ECC64;
}
static __forceinline CBaseEntity* ResolveHandle(const u32& h)
{
    if (h != 0xffffffffu)
    {
        const s64 index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(h & 0xffff));
        CEntInfo48* info = &g_EntList_14241F1A8[index];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

using IsPlayer = bool (*)(void*);

// @decomp va=0x140dd5e00 size=242 symbol=SetUniquePlayerRef_140DD5E00 status=cleaned name=sub_140dd5e00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetUniquePlayerRef_140DD5E00(CBaseEntity* self, CBaseEntity* target)
{
    for (s32 i = 1; i <= gpGlobals_14D4EC368->m_nMaxClients; ++i)
    {
        s16 sidx = static_cast<s16>(i);
        if (sidx == -1)
            continue;
        CBaseEntity* other = gpGlobals_14D4EC368->m_pEdicts->m_ents[sidx];
        if (!other)
            continue;
        if (reinterpret_cast<IsPlayer>(other->vftable[0x2e8 / 8])(other) && other != self && ResolveHandle(other->m_hRef6d7c) == target)
            return;
    }
    self->m_hRef6d7c = target ? target->m_hEnt : 0xffffffffu;
    g_RefRing_169582F00[g_nRefRingIdx_14D4ECC64++ & 31] = self;
}
}
