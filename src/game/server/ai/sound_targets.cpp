// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct SoundTarget
{
    SoundTarget* next;     // +0x00
    u8 pad08[0x08];
    u32 m_hOwner;          // +0x10
    u8 pad14[0x3c];
    s32 m_nPriority;       // +0x50
    u8 pad54[0x88];
    Vector m_vecOrigin;    // +0xdc
    float m_flRadius;      // +0xe8
    u8 padEC[0x28];
    u32 m_fFlags;          // +0x114
};

struct CEntityTeam
{
    u8 pad00[0x594];
    s32 m_iTeamNum;
};

extern "C" SoundTarget* g_pSoundList_165C4EEF8;

static FORCEINLINE CEntityTeam* LookupOwner(const u32& handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    auto* info = &ServerHandles::g_EntInfoList_14241F1A8[handle & 0xffffu];
    if (info->serial == (handle >> 16))
        return reinterpret_cast<CEntityTeam*>(info->entity);
    return nullptr;
}
}

// @decomp va=0x140ca3720 symbol=FindClosestSoundTarget_140CA3720 status=cleaned name=FindClosestSoundTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE SoundTarget* FindClosestSoundTarget_140CA3720(void* self, SoundTarget* ignore, const Vector* origin, s32 team, s32 maxPriority, float maxDistSq)
{
    for (SoundTarget* cur = g_pSoundList_165C4EEF8; cur != nullptr; cur = cur->next)
    {
        if (cur == ignore)
            continue;
        if (cur->m_flRadius == 0.0f)
            continue;
        if ((cur->m_fFlags & 1) == 0)
            continue;
        if (cur->m_nPriority == 0 || cur->m_nPriority >= maxPriority)
            continue;
        if (LookupOwner(cur->m_hOwner)->m_iTeamNum != team)
            continue;
        float dx = origin->x - cur->m_vecOrigin.x;
        float dy = origin->y - cur->m_vecOrigin.y;
        float dz = origin->z - cur->m_vecOrigin.z;
        float distSq = dy * dy + dx * dx + dz * dz;
        if (distSq < maxDistSq)
            return cur;
    }
    return nullptr;
}
