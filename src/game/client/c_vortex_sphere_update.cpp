// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientGlobals
{
    u8 pad_0000[0x10];
    s32 tickcount; // 0x10
    u8 pad_0014[0x14];
    float curtime;     // 0x28
};
struct EntFlagsTable
{
    u8 pad_0000[0x40];
    u32 flags[1]; // 0x40
};
struct NetSub458
{
    u8 pad_0000[0x28];
    u32 m_flags28; // 0x28
    u8 m_b2c;      // 0x2c
    u8 pad_002d[0xb];
    u8 m_b38;      // 0x38
    u8 pad_0039[0x5];
    u16 m_w3e;     // 0x3e
};
struct ClientProjectile
{
    void** vtbl;
    u8 pad_0008[0x8c];
    u32 m_flags94;
    u8 pad_0098[0x354];
    u32 m_flags3ec;  // 0x3ec
    u8 pad_03f0[0x62];
    u16 m_w452;
    u8 pad_0454[4];
    NetSub458 m_sub458;   // 0x458
    u8 pad_0498[0x40];
    s32 m_entIdx;     // 0x4d8
    u8 pad_04dc[0x2d0];
    s32 m_tick7ac;    // 0x7ac
    u8 pad_07b0[0x254];
    float m_fA04;         // 0xa04
    float m_fA08;         // 0xa08
};

extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" EntFlagsTable* g_EntFlags_141720698;
extern "C" u8 g_Sub458Ctx_14C01BAA0[];
extern "C" void Sub_1407F12F0(void* sub);
extern "C" void Sub_1407F15D0(void* sub, s32 value);
extern "C" void RemoveSpatialNode_1402EE9D0(void* context, u16 index);

static FORCEINLINE void UpdateCollisionFlags(ClientProjectile* self)
{
    self->m_tick7ac = g_ClientGlobals_14171F448->tickcount;
    if (!(g_EntFlags_141720698->flags[self->m_entIdx] & 0x100u))
    {
        if (self->m_flags3ec != 0x100u)
        {
            self->m_flags3ec = 0x100u;
            reinterpret_cast<void(*)(void*)>(self->vtbl[0x328 / 8])(self);
        }
    }
}

static FORCEINLINE void ClearSpatialNode(NetSub458* sub)
{
    u32 old = sub->m_flags28;
    u32 next = old | 0x4000u;
    if (next != old)
    {
        u32 diff = next ^ sub->m_flags28;
        sub->m_flags28 = next;
        if ((diff & 0x80u) != 0)
            Sub_1407F12F0(sub);
    }
    u8 prev = sub->m_b38;
    sub->m_b38 = prev + 1;
    if (prev == 0 && sub->m_w3e != 0)
        Sub_1407F15D0(sub, 0);
    if (sub->m_w3e != 0)
    {
        RemoveSpatialNode_1402EE9D0(g_Sub458Ctx_14C01BAA0, sub->m_w3e);
        sub->m_w3e = 0;
    }
}
}

// @decomp va=0x1409d7150 size=217 symbol=C_GrappleHook_vfunc_24_1409D7150 status=cleaned name=C_GrappleHook::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_GrappleHook_vfunc_24_1409D7150(ClientProjectile* __restrict self)
{
    UpdateCollisionFlags(self);
    NetSub458* sub = &self->m_sub458;
    if (sub->m_b2c)
    {
        Sub_1407F12F0(sub);
        sub->m_b2c = 0;
    }
    auto* bytes = reinterpret_cast<unsigned char*>(&self->m_w452);
    bytes[0] = 0;
    bytes[1] = 0;
    ClearSpatialNode(sub);
}

// @decomp va=0x1409fba00 size=241 symbol=C_VortexSphere_vfunc_24_1409FBA00 status=cleaned name=C_VortexSphere::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_VortexSphere_vfunc_24_1409FBA00(ClientProjectile* __restrict self)
{
    UpdateCollisionFlags(self);
    NetSub458* sub = &self->m_sub458;
    ClearSpatialNode(sub);
    if ((u8(self->m_flags94 >> 3) & 1) && self->m_fA08 == 0.0f)
        self->m_fA08 = self->m_fA04 + self->m_fA04;
}
