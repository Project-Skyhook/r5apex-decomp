#include "tier0/platform.h"

namespace
{
struct TraceFilterGrenade { u8 base[0xec]; bool m_bFlagEC; };
struct TraceEntServer
{
    void** vtbl;
    u8 base[0xd0];
    u32 flags;
};

extern "C" bool CTraceFilterEntity_ShouldHit_140C41890(void*, void*, int32_t);
extern "C" void Filter_CheckEntityFlag_Server_140FAF0D0(void*, void*, int32_t);
}

// @decomp va=0x140faefc0 size=194 symbol=CTraceFilterGrenadeArc_ShouldHitEntity_140FAEFC0 status=cleaned name=CTraceFilterGrenadeArc::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CTraceFilterGrenadeArc_ShouldHitEntity_140FAEFC0(TraceFilterGrenade* self, TraceEntServer* ent, int32_t mask)
{
    if (self->m_bFlagEC)
    {
        if (reinterpret_cast<bool (*)(void*)>(ent->vtbl[0x2e8 / 8])(ent))
            return false;
        if (reinterpret_cast<void* (*)(void*)>(ent->vtbl[0x298 / 8])(ent))
            return false;
        if (u8(ent->flags >> 7) & 1)
        {
            Filter_CheckEntityFlag_Server_140FAF0D0(self, ent, mask);
            return true;
        }
    }
    bool hit = CTraceFilterEntity_ShouldHit_140C41890(self, ent, mask);
    if (hit)
        Filter_CheckEntityFlag_Server_140FAF0D0(self, ent, mask);
    return hit;
}
