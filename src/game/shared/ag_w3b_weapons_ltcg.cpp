// @decomp-ltcg
// Source Engine game/shared: compact weapon, placement helper, and wallrun curve virtual wrappers.
#include "tier0/platform.h"

namespace
{
struct GlobalFlag_wt
{
    u8 pad00[0x6c];
    s32 flag6c;
};

static volatile u64 g_wt_sink;

extern "C" GlobalFlag_wt* g_pWallrunGlobal_14233c068;
extern "C" void Weapon_Base40_140cc5200(void* self);
extern "C" void Placement_Base23_140cfa810(void* self);
extern "C" void Placement_Sub_140b72690(void* sub, u64 zero);
extern "C" void Wallrun_Base34_140ce57b0(void* self);

static DECOMP_NOINLINE void Weapon_Post40_141020da0(void* unused_self, void** ppSelf)
{
    (void)unused_self;
    g_wt_sink = reinterpret_cast<u64>(ppSelf);
}

static DECOMP_NOINLINE void Placement_Post_140f81100(void* unused_self, void* same)
{
    (void)unused_self;
    g_wt_sink = reinterpret_cast<u64>(same);
}

static DECOMP_NOINLINE void Wallrun_Post_140f96520(void* self, s32 u1, s32 u2, s32 u3, f32 z0)
{
    (void)u1;
    (void)u2;
    (void)u3;
    g_wt_sink = reinterpret_cast<u64>(self) + *reinterpret_cast<u32*>(&z0);
}

static DECOMP_NOINLINE void Wep_Call7_140a4f230(
    void* a0, u8 a1, u8 a2, u8 a3, u8 unused_a4,
    u8 a5, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10, u8 a11)
{
    (void)unused_a4;
    g_wt_sink = reinterpret_cast<u64>(a0) + a1 + a2 + a3 + a5 + a6 + a7 + a8 + a9 + a10 + a11;
}
} // namespace

extern "C" __declspec(dllexport) void KeepWeaponPost40_141020da0(void* u, void** p)
{
    Weapon_Post40_141020da0(u, p);
}

extern "C" __declspec(dllexport) void KeepPlacementPost_140f81100(void* u, void* s)
{
    Placement_Post_140f81100(u, s);
}

extern "C" __declspec(dllexport) void KeepWallrunPost_140f96520(void* s, s32 u1, s32 u2, s32 u3, f32 z)
{
    Wallrun_Post_140f96520(s, u1, u2, u3, z);
}

extern "C" __declspec(dllexport) void KeepWepCall7_140a4f230(
    void* a0, u8 a1, u8 a2, u8 a3, u8 unused_a4,
    u8 a5, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10, u8 a11)
{
    Wep_Call7_140a4f230(a0, a1, a2, a3, unused_a4, a5, a6, a7, a8, a9, a10, a11);
}

// @decomp va=0x141000170 symbol=CWeaponX_vfunc40 status=cleaned name=CWeaponX::vfunc_40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_vfunc40(void* self)
{
    Weapon_Base40_140cc5200(self);
    void* tmp = self;
    Weapon_Post40_141020da0(self, &tmp);
}

// @decomp va=0x140f81320 symbol=CInfoPlacementHelper_vfunc23 status=cleaned name=CInfoPlacementHelper::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CInfoPlacementHelper_vfunc23(u8* self)
{
    Placement_Base23_140cfa810(self);
    Placement_Sub_140b72690(self + 0x328, 0);
    Placement_Post_140f81100(self, self);
}

// @decomp va=0x140f964e0 symbol=CWallrunCurve_vfunc34 status=cleaned name=CWallrunCurve::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWallrunCurve_vfunc34(u8* self)
{
    Wallrun_Base34_140ce57b0(self);
    if ((self[0x5e0] & 4) != 0 || g_pWallrunGlobal_14233c068->flag6c != 0)
    {
        Wallrun_Post_140f96520(self, 0, 0, 0, 0.0f);
    }
}

// @decomp va=0x140a4f6a0 symbol=Wep_Call7_140a4f6a0 status=cleaned name=sub_140a4f6a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Wep_Call7_140a4f6a0(void* self, u8 a1, u8 a2, u8 a3)
{
    Wep_Call7_140a4f230(self, a1, a2, a3, 0, 0, 1, 0, 0, 0, 0, 0);
}
