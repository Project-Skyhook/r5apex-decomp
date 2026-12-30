// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct EntityEntry
{
    u8* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_EntityList_14241F1A8[];
extern "C" u32 g_nOffset_142386148;
extern "C" float GetTime_140BF3260(u8*);

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    EntityEntry& slot = g_EntityList_14241F1A8[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static DECOMP_NOINLINE f32 GetEntOrFallbackFloat_140BF3340(u8* self)
{
    if (self[0x6ECC])
    {
        u32 h = *reinterpret_cast<u32*>(self + 0x1714);
        if (ResolveHandle(h))
            return *reinterpret_cast<f32*>(ResolveHandle(h) + 0x1A10);
    }
    u8* sub = *reinterpret_cast<u8**>(self + 0x5F08);
    return *reinterpret_cast<f32*>(sub + g_nOffset_142386148);
}
}

// @decomp va=0x140bf33b0 symbol=ComputeAccelFromTime_140BF33B0 status=cleaned name=ComputeAccelFromTime subsys=particles
extern "C" DECOMP_NOINLINE float ComputeAccelFromTime_140BF33B0(u8* self)
{
    float t = GetTime_140BF3260(self);
    if (t <= 0.0f)
        return 0.0f;
    float d = GetEntOrFallbackFloat_140BF3340(self);
    return static_cast<float>(2.0 * d / (t * t));
}
