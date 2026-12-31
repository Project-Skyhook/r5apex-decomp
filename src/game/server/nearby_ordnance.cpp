// @decomp-flags /fp:precise /d2SSAOptimizerCFG-
#include "tier0/index_bits.h"
#include "game/server/entity_handle_lookup.h"
#include "game/server/entity_range.h"

namespace
{
struct NearbyOrdnance
{
    void* methods;
    u8* owner;
    Vector origin;
    byte reserved[20];
    u8* entities[64];
    int count;
    float radius;
};

inline u8* LookupHandle(u32 handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    _ReadWriteBarrier();
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[IndexOps::ThroughSimd(handle & 0xffff)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}
}

// @decomp va=0x140be7270 symbol=FindOrdnanceNearby_AddEnt_140BE7270 status=cleaned name=FindOrdnanceNearby_PartitionEnumerator::AddEntity subsys=particles
extern "C" DECOMP_NOINLINE s32 FindOrdnanceNearby_AddEnt_140BE7270(NearbyOrdnance* self, u8* pHandle)
{
    auto* ent = LookupHandle(*reinterpret_cast<u32*>(pHandle + 0x08));
    _ReadWriteBarrier();
    if (!ent)
        goto skip;
    if (ent[0x230] & 1)
        goto skip;
    if (*reinterpret_cast<u32*>(ent + 0x624) & 0x200)
        goto skip;
    {
        void** vtbl = *reinterpret_cast<void***>(ent);
        if (!reinterpret_cast<bool (*)(u8*)>(vtbl[0x3c0 / 8])(ent))
            goto skip;
        float radius = self->radius;
        if (radius <= 0.0f)
            goto skip;
        u32 state = *reinterpret_cast<u32*>(ent + 0x2750) - 1;
        if (state > 4)
            goto skip;
        if (radius < 0.0f)
            goto skip;
        if (!WithinEntityRange(self->owner, ent, radius, &self->origin))
            goto skip;
        self->entities[self->count] = ent;
        ++self->count;
        return self->count >= 64;
    }
skip:
    return 0;
}
