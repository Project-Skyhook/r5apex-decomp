#include "tier0/pointer_bits.h"
#include "tier1/utlvector.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct CBaseEntity
{
    u8 base[0x58];
    s16 m_nEdict;
    u8 pad[0xc8 - 0x5a];
    u32 m_nFlagsC8;
};
struct Globals { u8 pad[0x40]; unsigned m_nTickCount; u8 gap[0x34]; short* entries; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" CUtlVector<u16> g_ClearFlagVec_165C56230;
extern "C" u32 g_nClearFlagTick_14D4ECAE8;
static FORCEINLINE void MarkEdictOr(short edict, short flags)
{
    _InterlockedOr16(gpGlobals_14D4EC368->entries + edict + 32, flags);
}
static FORCEINLINE void ClearFlagBit3(CBaseEntity* ent)
{
    u32 flags = ent->m_nFlagsC8;
    if ((flags & 8u) != 0)
    {
        u32 next = flags & ~8u;
        if (flags != next)
        {
            if (ent->m_nEdict != -1)
                MarkEdictOr(ent->m_nEdict, 0x200);
            ent->m_nFlagsC8 = next;
        }
    }
}
}

// @decomp va=0x140d5f840 size=189 symbol=CServerGameClients_vfunc_15_140D5F840 status=cleaned name=CServerGameClients::vfunc_15 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_vfunc_15_140D5F840(void* self)
{
    for (s32 i = g_ClearFlagVec_165C56230.m_Size - 1; i >= 0; --i)
    {
        CBaseEntity* ent = reinterpret_cast<CBaseEntity*>(PointerOps::ThroughSimd(ServerHandles::g_EntInfoList_14241F1A8)[g_ClearFlagVec_165C56230.m_Memory.m_pMemory[i]].entity);
        if (ent && (u8(ent->m_nFlagsC8 >> 3) & 1) != 0)
            ClearFlagBit3(ent);
    }
    g_ClearFlagVec_165C56230.m_Size = 0;
    g_nClearFlagTick_14D4ECAE8 = gpGlobals_14D4EC368->m_nTickCount;
}
