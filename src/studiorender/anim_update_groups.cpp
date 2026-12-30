// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AnimEnt
{
    struct Vtbl
    {
        void* pad0[101];
        void (*OnFlagChanged)(AnimEnt*); // +0x328
    }* vtbl;
    u8 pad08[0x3e4];
    s32 field3ec; // 0x3ec
    u8 pad3f0[0xe8];
    s32 entIndex; // 0x4d8
    u8 pad4dc[0x2d0];
    f32 time; // 0x7ac
};

struct GlobalVars
{
    u8 pad00[0x10];
    f32 time; // 0x10
};

struct EntFlagTable
{
    u8 pad00[0x40];
    u32 flags[65536];
};

extern "C" GlobalVars* g_pGlobals_14171F448;
extern "C" EntFlagTable* g_pEntFlags_141720698;
extern "C" void Anim_Fn_1407C0BE0(AnimEnt* self, s32 idx);
extern "C" void Anim_Fn_1407C1360(AnimEnt* self, s32 idx);

}

// @decomp va=0x1407c12c0 symbol=AnimEnt_UpdateGroups_1407C12C0 status=cleaned name=UpdateGroups subsys=animation
extern "C" DECOMP_NOINLINE void AnimEnt_UpdateGroups_1407C12C0(AnimEnt* self)
{
    f32 now = g_pGlobals_14171F448->time;
    EntFlagTable* tbl = g_pEntFlags_141720698;
    self->time = now;
    if (!(tbl->flags[self->entIndex] & 0x100))
    {
        if (self->field3ec != 0x100)
        {
            self->field3ec = 0x100;
            self->vtbl->OnFlagChanged(self);
        }
    }
    for (s32 i = 0; i < 9; ++i)
        Anim_Fn_1407C0BE0(self, i);
    for (s32 i = 0; i < 4; ++i)
        Anim_Fn_1407C1360(self, i);
}
