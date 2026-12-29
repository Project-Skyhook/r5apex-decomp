// @decomp-ltcg
// Source Engine AI behavior helpers with LTCG register preservation.

#include "tier0/platform.h"

struct AIOuter
{
    u8  pad_00[0x5bfc];
    u32 flags5bfc;
};

struct AIFollowBehav
{
    void**   vtbl;
    AIOuter* outer;
    u8       pad_10[0x39];
    u8       active49;
};

static volatile u64 g_aiLtcgS1;
static volatile u64 g_aiLtcgS2;
static volatile u64 g_aiLtcgS3;

// Leaf helper preserving r8 across calls under LTCG.
static DECOMP_NOINLINE bool sub_140ed66e0(AIOuter* outer)
{
    u64 a = outer->flags5bfc;
    u64 b = g_aiLtcgS1;
    g_aiLtcgS2 = a + b;
    g_aiLtcgS3 = a ^ b;
    return (a & 1u) != 0;
}

extern "C" __declspec(dllexport) bool __keep_ag_w4c_ai_behav_ltcg(AIOuter* o)
{
    return sub_140ed66e0(o);
}

// @decomp va=0x140ee2b50 symbol=CAI_FollowBehavior_vfunc_12 status=cleaned name=CAI_FollowBehavior::vfunc_12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_FollowBehavior_vfunc_12(AIFollowBehav* self)
{
    if (self->active49 && !(self->outer->flags5bfc & 0xc00u) && sub_140ed66e0(self->outer))
        return reinterpret_cast<bool(*)(AIFollowBehav*)>(self->vtbl[0x128 / 8])(self) != false;
    return false;
}
