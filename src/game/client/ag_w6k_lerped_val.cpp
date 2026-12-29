// Client entity lerped blend target accessor.
#include "tier0/platform.h"

namespace AgW6kLerpedVal
{
struct EntInfo20
{
    u8* entity;
    s32 serial;
    u8 pad[0x14];
};
static_assert(sizeof(EntInfo20) == 0x20, "EntInfo20 size");

struct CBaseHandle
{
    u32 m_Index;
    FORCEINLINE u8* Get() const;
};

struct CBaseEntity
{
    u8 pad[0x16f4];
    CBaseHandle hTarget;
};

struct BlendTargetEnt
{
    u8 pad[0x1ee4];
    float minVal;
    u8 pad1ee8[4];
    float maxVal;
};

extern "C"
{
    extern EntInfo20 g_entList_141f33f58[]; // 0x141f33f58
    float Entity_GetBlendFrac_140865d90(void* self);
}

FORCEINLINE u8* CBaseHandle::Get() const
{
    if (m_Index == 0xffffffffu)
        return nullptr;
    EntInfo20* pInfo = &g_entList_141f33f58[m_Index & 0xffffu];
    if (pInfo->serial != static_cast<s32>(m_Index >> 16))
        return nullptr;
    return pInfo->entity;
}
} // namespace AgW6kLerpedVal

using namespace AgW6kLerpedVal;

// @decomp va=0x140856e50 symbol=sub_140856e50 status=cleaned name=sub_140856e50 subsys=client_entities
extern "C" DECOMP_NOINLINE float sub_140856e50(CBaseEntity* self)
{
    BlendTargetEnt* t = reinterpret_cast<BlendTargetEnt*>(self->hTarget.Get());
    if (!t)
        return 0.0f;
    float frac = Entity_GetBlendFrac_140865d90(self);
    return t->minVal + (t->maxVal - t->minVal) * frac;
}
