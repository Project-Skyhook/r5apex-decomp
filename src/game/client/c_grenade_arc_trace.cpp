#include "tier0/platform.h"

namespace
{
struct TraceFilterGrenade { u8 base[0xec]; bool m_bFlagEC; };
struct TraceEntClient
{
    void** vtbl;
    u8 base[0x38c];
    u32 flags;
};

extern "C" bool TraceBaseCli_1408AE4B0(void*, void*, int32_t);
extern "C" void Filter_CheckEntityFlag_Client_1409E9080(void*, void*, int32_t);
}

// @decomp va=0x1409e8f80 size=179 symbol=CTraceFilterGrenadeArc_Client_ShouldHitEntity_1409E8F80 status=cleaned name=CTraceFilterGrenadeArc_Client::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CTraceFilterGrenadeArc_Client_ShouldHitEntity_1409E8F80(TraceFilterGrenade* self, TraceEntClient* pHandleEnt, int32_t mask)
{
    TraceEntClient* ent = reinterpret_cast<TraceEntClient* (*)(void*)>(pHandleEnt->vtbl[0x30 / 8])(pHandleEnt);
    if (self->m_bFlagEC)
    {
        if (reinterpret_cast<bool (*)(void*)>(ent->vtbl[0x4b8 / 8])(ent))
            return false;
        if (reinterpret_cast<void* (*)(void*)>(ent->vtbl[0x590 / 8])(ent))
            return false;
        if (u8(ent->flags >> 7) & 1)
        {
            Filter_CheckEntityFlag_Client_1409E9080(self, ent, mask);
            return true;
        }
    }
    bool hit = TraceBaseCli_1408AE4B0(self, pHandleEnt, mask);
    if (hit)
        Filter_CheckEntityFlag_Client_1409E9080(self, ent, mask);
    return hit;
}
