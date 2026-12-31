// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct CBaseEntity
{
    byte pad00[0x230];
    u32 m_fFlags;
    byte pad234[0x21c];
    Vector m_vecAbsOrigin;
};

extern "C" Vector g_CachedPos_165C4EEE0;
extern "C" void UpdateAbsOrigin_140D00790(CBaseEntity*);

static FORCEINLINE CBaseEntity* ResolveEHandle(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& info = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    if (info.serial == (handle >> 16))
        return reinterpret_cast<CBaseEntity*>(info.entity);
    return nullptr;
}
}

// The group must contain live entity handles throughout the sort.
// @decomp va=0x140ca40d0 symbol=EntGroup_CompareDistSq_140CA40D0 status=cleaned name=EntGroup_CompareDistSq subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 EntGroup_CompareDistSq_140CA40D0(const u32* a, const u32* b)
{
    CBaseEntity* entA = ResolveEHandle(*a);
    if (u8(entA->m_fFlags >> 11) & 1)
        UpdateAbsOrigin_140D00790(entA);
    float ax = g_CachedPos_165C4EEE0.x - entA->m_vecAbsOrigin.x;
    float ay = g_CachedPos_165C4EEE0.y - entA->m_vecAbsOrigin.y;
    float az = g_CachedPos_165C4EEE0.z - entA->m_vecAbsOrigin.z;
    b = PointerOps::ThroughCarry(b);
    CBaseEntity* entB = ResolveEHandle(*b);
    if (u8(entB->m_fFlags >> 11) & 1)
        UpdateAbsOrigin_140D00790(entB);
    float bx = g_CachedPos_165C4EEE0.x - entB->m_vecAbsOrigin.x;
    float by = g_CachedPos_165C4EEE0.y - entB->m_vecAbsOrigin.y;
    float bz = g_CachedPos_165C4EEE0.z - entB->m_vecAbsOrigin.z;
    float da = ay * ay + ax * ax + az * az;
    float db = by * by + bx * bx + bz * bz;
    return da > db;
}
