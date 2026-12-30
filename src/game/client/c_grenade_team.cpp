#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GrenadeOwner
{
    u8 pad0[0x9e8];
    u64 teamMask; // +0x9e8
};

struct GrenadeSub
{
    struct Vtbl
    {
        void* pad0[0x20 / 8];
        void (*OnPostInit)(GrenadeSub*, s32 flag); // +0x20
    }* vtbl;
    u8 pad8[0x9c8];
    void* cached9d0; // +0x9d0
};

extern "C" {
    GrenadeOwner* Grenade_GetOwner_1407E1810(u8* base);            // 0x1407e1810
    void Grenade_SetTeamMask_1407DC660(u8* base, u64 mask);               // 0x1407dc660
}

}

// @decomp va=0x1407dfde0 symbol=InitGrenade_1407DFDE0 status=cleaned name=C_BaseGrenade::vfunc_12 subsys=animation
extern "C" DECOMP_NOINLINE void InitGrenade_1407DFDE0(GrenadeSub* self)
{
    if (!self->cached9d0)
    {
        GrenadeOwner* owner = Grenade_GetOwner_1407E1810((u8*)self - 0x18);
        if (owner)
            Grenade_SetTeamMask_1407DC660((u8*)self - 0x18, owner->teamMask);
        else
            Grenade_SetTeamMask_1407DC660((u8*)self - 0x18, ~0ull);
    }
    self->vtbl->OnPostInit(self, 0);
}
