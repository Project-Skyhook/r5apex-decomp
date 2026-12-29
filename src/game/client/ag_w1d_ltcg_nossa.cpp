// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
// Client entities (< 200 B): LTCG + /d2SSAOptimizer- exact matches.
#include "tier0/platform.h"

namespace AgW1dLtcgNossa
{

struct GlobalVarsBase
{
    u8 pad00[0x10];
    float curtime;
};

struct PhysPropVtbl
{
    u8 pad00[0x3A0];
    void (*SetThinkTime)(void* self, float time);
};

struct PhysProp
{
    PhysPropVtbl* vtbl;
    u8 pad08[0x1310];
    float m_flEndTime;
};

extern "C"
{
    extern GlobalVarsBase* g_pGlobals_14171F448;
}

} // namespace AgW1dLtcgNossa

using namespace AgW1dLtcgNossa;

// @decomp va=0x140739390 symbol=C_PhysPropClientside_ScheduleFade_140739390 status=cleaned name=C_PhysPropClientside::vfunc_262 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PhysPropClientside_ScheduleFade_140739390(PhysProp* self, float delay)
{
    self->m_flEndTime = delay + g_pGlobals_14171F448->curtime + 1.0f;
    self->vtbl->SetThinkTime(self, delay + g_pGlobals_14171F448->curtime);
}
