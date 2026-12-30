// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;          // +0x10
};

struct CBaseEntity
{
    u8 pad00[0x230];
    u32 m_fFlags;           // +0x230
    u8 pad234[0x21c];
    Vector m_vecAbsOrigin;  // +0x450
};

struct EntInfo
{
    CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad;
    u8 rest[0x20];
};

struct EntHandleGroup
{
    u8 pad00[0x10];
    u32 handles[16];        // +0x10
    s32 count;              // +0x50
    u8 pad54[0x94];
    float lastTime;         // +0xe8
};

extern "C" EntInfo g_EntList_14241F1A8[];
extern "C" CGlobalVars* gpGlobals_14D4EC368;
extern "C" void UpdateAbsOrigin_140D00790(CBaseEntity*);

static inline CBaseEntity* ResolveEHandle(u32 h)
{
    if (h != ~0u && g_EntList_14241F1A8[u16(h)].m_SerialNumber == (h >> 16))
        return g_EntList_14241F1A8[u16(h)].m_pEntity;
    return nullptr;
}
}

// @decomp va=0x140ca4490 size=361 symbol=EntGroup_CalcCentroid_140CA4490 status=cleaned name=EntGroup_CalcCentroid subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* EntGroup_CalcCentroid_140CA4490(EntHandleGroup* self, Vector* out)
{
    self->lastTime = gpGlobals_14D4EC368->curtime;
    s32 n = self->count;
    Vector sum = { 0.0f, 0.0f, 0.0f };
    if (n == 0)
    {
        *out = sum;
        return out;
    }
    for (s32 i = 0; i < n; ++i)
    {
        CBaseEntity* ent = ResolveEHandle(self->handles[i]);
        if (u8(ent->m_fFlags >> 11) & 1)
            UpdateAbsOrigin_140D00790(ent);
        sum.x += ent->m_vecAbsOrigin.x;
        sum.y += ent->m_vecAbsOrigin.y;
        sum.z += ent->m_vecAbsOrigin.z;
    }
    float inv = 1.0f / static_cast<float>(n);
    out->x = inv * sum.x;
    out->y = inv * sum.y;
    out->z = inv * sum.z;
    return out;
}
