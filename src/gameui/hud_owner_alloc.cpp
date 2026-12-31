// @decomp-ltcg
#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
struct HudContext
{
    u8 pad00[0x38];
    s32 m_nMode;
};

struct HudOwnerState
{
    u64 p00;
    u64 p08;
    u64 p10;
    s32 n18;
    u32 pad1C;
};

struct HudOwner
{
    void* m_pPanel;
    s64 m_nVal08;
    u64 m_pVal10;
    u8 pad18[0xFA00];
    s32 m_nValFA18;
    u32 padFA1C;
    HudContext* m_pCtx;
    s32 m_nSlotIdx;
    u32 padFA2C;
    HudOwnerState m_sub; // +0xFA30
};
static_assert(sizeof(HudOwner) == 0xFA50, "HUD owner size");
}

// @decomp va=0x14097cd40 status=cleaned subsys=hud_and_rui symbol=HudOwner_Alloc
extern "C" DECOMP_NOINLINE HudOwner* HudOwner_Alloc(void* panel, HudContext* ctx)
{
    return [&]() -> HudOwner*
    {
        HudOwner* obj = static_cast<HudOwner*>(MemAlloc_Get()->AllocImpl(sizeof(HudOwner)));
        if (obj)
        {
            obj->m_sub.p00 = 0;
            obj->m_sub.p08 = 0;
            obj->m_sub.p10 = 0;
            obj->m_sub.n18 = 0;
            obj->m_pPanel = panel;
            obj->m_nVal08 = -1;
            obj->m_pCtx = ctx;
            s32 slot = (ctx->m_nMode == 2) ? 1 : 0;
            obj->m_nValFA18 = 0;
            _ReadWriteBarrier();
            obj->m_pVal10 = 0;
            obj->m_nSlotIdx = slot;
            return obj;
        }
        return nullptr;
    }();
}
