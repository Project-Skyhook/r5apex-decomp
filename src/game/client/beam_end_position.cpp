#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizerCFG- /Os
#include "mathlib/vector.h"
#include "game/client/entity_root_parent.h"

namespace
{
struct BeamTarget
{
    void** vtbl;
    void* pad08;
    void** renderVtbl;
};
struct Beam
{
    struct Vtbl
    {
        void* pad0[8];
        const Vector* (*GetAbsOrigin)(Beam*); // +0x40
    }* vtbl;
    u8 pad08[0xa18];
    s32 beamType;          // 0xa20
    u32 padA24;
    u32 hTarget;   // 0xa28
    u8 padA2c[0x24];
    s32 attachIdx;         // 0xa50
};
extern "C" Vector g_beamPos_16A2D5238;

}

// @decomp va=0x1407eb330 symbol=Beam_GetEndPos_1407EB330 status=cleaned name=Beam::GetEndPos subsys=animation
extern "C" DECOMP_NOINLINE const Vector* Beam_GetEndPos_1407EB330(Beam* self)
{
    if (self->beamType == 0 || self->beamType == 3)
        return self->vtbl->GetAbsOrigin(self);
    auto* target = reinterpret_cast<BeamTarget*>(ResolveClientHandle<false>(self->hTarget));
    s32 attach = self->attachIdx;
    if (!target)
        return self->vtbl->GetAbsOrigin(self);
    using GetAttachFn = bool (*)(void*, s32, Vector*);
    if (!reinterpret_cast<GetAttachFn>(target->vtbl[0x298 / 8])(target, attach, &g_beamPos_16A2D5238))
    {
        using IsPlayerFn = bool (*)(void*);
        using EyePosFn = const Vector* (*)(void*, Vector*);
        using RenderOrgFn = const Vector* (*)(void*);
        Vector tmp;
        const Vector* p;
        if (reinterpret_cast<IsPlayerFn>(target->vtbl[0x4b8 / 8])(target))
            p = reinterpret_cast<EyePosFn>(target->vtbl[0x270 / 8])(target, &tmp);
        else
            p = reinterpret_cast<RenderOrgFn>(target->renderVtbl[0x10 / 8])(&PointerOps::ThroughCarry(target)->renderVtbl);
        g_beamPos_16A2D5238.x = p->x;
        g_beamPos_16A2D5238.y = p->y;
        g_beamPos_16A2D5238.z = p->z;
    }
    return &g_beamPos_16A2D5238;
}
