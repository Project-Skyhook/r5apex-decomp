// Server AI timed target detach helper.
#include "tier0/platform.h"

namespace AgW4mAiDetach
{
struct EntInfo48
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct GlobalVars
{
    u8 pad00[0x10];
    f32 curtime;
};

struct TargetVtbl
{
    u8 pad00[0x230];
    void (*OnDetach)(void* self);
};

struct TargetEnt
{
    TargetVtbl* vtbl;
};

struct TimedEnt
{
    u8 pad00[0xb68];
    u32 m_hTarget;
    f32 m_flNextTime;
};

extern "C" EntInfo48 g_EntList_14241F1A8[];
extern "C" GlobalVars* g_pGlobals_14D4EC368;

static FORCEINLINE TargetEnt* ResolveEntDoor(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfo48* e = &g_EntList_14241F1A8[h & 0xffffu];
    return (e->m_nSerial == (h >> 16)) ? static_cast<TargetEnt*>(e->m_pEntity) : nullptr;
}
} // namespace AgW4mAiDetach

using namespace AgW4mAiDetach;

// @decomp va=0x140efd7e0 symbol=TimedEnt_Detach_140EFD7E0 status=cleaned name=sub_140efd7e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void TimedEnt_Detach_140EFD7E0(TimedEnt* self, f32 delay)
{
    u32 h = self->m_hTarget;
    if (ResolveEntDoor(h))
    {
        TargetEnt* t = ResolveEntDoor(h);
        t->vtbl->OnDetach(t);
    }
    GlobalVars* g = g_pGlobals_14D4EC368;
    self->m_hTarget = 0xffffffffu;
    self->m_flNextTime = delay + g->curtime;
}
