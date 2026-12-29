// @decomp-ltcg
// Source Engine particles: CCollisionProperty::vfunc_27 (bitfield + LTCG rdx-clobber stub).
#include "tier0/platform.h"

namespace
{
struct CollProp_27
{
    u8  pad00[0x08];
    u8* ent;
    u8  pad10[0x18];
    u32 padBits : 8;
    u32 isAttached : 1;
    u32 restBits : 23;
};
} // namespace

static volatile u64 g_coll27Sink[4];

extern "C" {
void* __fastcall sub_140b72d70(u8* coll, void* out);
}

static DECOMP_NOINLINE u8* __fastcall sub_140b5e5f0(u8* ent)
{
    u64 a = reinterpret_cast<u64>(ent);
    u64 b = a ^ 0x123456789abcdef0ULL;
    u64 c = b * 3 + a;
    u64 d = (c >> 7) ^ b;
    g_coll27Sink[0] = b;
    g_coll27Sink[1] = c;
    g_coll27Sink[2] = d;
    g_coll27Sink[3] = a + d;
    return reinterpret_cast<u8*>(c ^ d);
}

// @decomp va=0x140b72640 symbol=CCollisionProperty_vfunc_27 status=cleaned name=CCollisionProperty::vfunc_27 subsys=particles
extern "C" DECOMP_NOINLINE void* CCollisionProperty_vfunc_27(CollProp_27* self, void* out)
{
    if (static_cast<bool>(self->isAttached))
    {
        u8* p = sub_140b5e5f0(self->ent);
        if (p)
            return sub_140b72d70(p + 0x328, out);
    }
    return nullptr;
}

extern "C" __declspec(dllexport) u8* __keep_ag_w4k_coll27(u8* e)
{
    return sub_140b5e5f0(e);
}
