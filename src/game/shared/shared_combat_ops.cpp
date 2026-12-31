#include "game/client/weapon_viewmodel.h"
// Shared weapon, projectile, particle operator, and combat entity leaf accessors and predicates.

#include "tier0/platform.h"
#include "mathlib/vector.h"

extern "C" u8 g_StaticTable_1413ABFC0[];
extern "C" u8 g_StaticTable_1414B2A28[];
extern "C" u8 g_StaticTable_141723990[];
extern "C" u8 g_StaticTable_141723A90[];
extern "C" u8 g_StaticTable_141723AD0[];
extern "C" u8 g_StaticTable_141723B10[];
extern "C" u8 g_StaticTable_141723B50[];
extern "C" u8 g_StaticTable_141723B90[];
extern "C" u8 g_StaticTable_141723BD0[];
extern "C" u8 g_StaticTable_141723C10[];
extern "C" u8 g_StaticTable_141723C50[];
extern "C" u8 g_StaticTable_141723CD0[];
extern "C" u8 g_StaticTable_141723D50[];
extern "C" u8 g_StaticTable_141723E50[];
extern "C" u8 g_StaticTable_14172C230[];
extern "C" u8 g_StaticTable_14172C270[];
extern "C" u8 g_StaticTable_14172C330[];
extern "C" u8 g_StaticTable_14172C3F0[];
extern "C" u8 g_StaticTable_14172C4B0[];
extern "C" u8 g_StaticTable_14172C4F0[];
extern "C" u8 g_StaticTable_14172C570[];
extern "C" u8 g_StaticTable_14172C5F0[];
extern "C" u8 g_StaticTable_14172C670[];
extern "C" u8 g_StaticTable_14172C6F0[];
extern "C" u8 g_StaticTable_14172C730[];
extern "C" u8 g_StaticTable_14172C770[];
extern "C" u8 g_StaticTable_14172C830[];
extern "C" u8 g_StaticTable_14172C870[];
extern "C" u8 g_StaticTable_14172C8B0[];
extern "C" u8 g_StaticTable_14172C8F0[];
extern "C" u8 g_StaticTable_14172CD70[];
extern "C" u8 g_StaticTable_14172CDB0[];
extern "C" u8 g_StaticTable_14172CDF0[];
extern "C" u8 g_StaticTable_14172CE30[];
extern "C" u8 g_StaticTable_14172CE70[];
extern "C" u8 g_StaticTable_14172CEF0[];
extern "C" u8 g_StaticTable_14172CF30[];
extern "C" u8 g_StaticTable_141985E38[];
extern "C" u8 g_StaticTable_141986338[];
extern "C" u8 g_StaticTable_1419868D8[];
extern "C" u8 g_StaticTable_1419875D8[];
extern "C" u8 g_StaticTable_141987CF8[];
extern "C" u8 g_StaticTable_1419897D8[];
extern "C" u8 g_StaticTable_141F035B8[];
extern "C" u8 g_StaticTable_141F03828[];
extern "C" u8 g_StaticTable_141F07FE8[];
extern "C" u8 g_StaticTable_141F0AAF8[];
extern "C" u8 g_StaticTable_141F0AFA8[];
extern "C" u8 g_StaticTable_141F0B108[];
extern "C" u8 g_StaticTable_14233ACD0[];
extern "C" u8 g_StaticTable_14233B4B0[];
extern "C" u8 g_StaticTable_14233BC90[];
extern "C" u8 g_StaticTable_1423404B0[];
extern "C" u8 g_StaticTable_142340530[];
extern "C" u8 g_StaticTable_142340D50[];
extern "C" u8 g_StaticTable_142341E50[];
extern "C" u8 g_StaticTable_142342DD0[];
extern "C" u8 g_StaticTable_1427D0FC0[];
extern "C" u8 g_StaticTable_1427D1040[];
extern "C" u8 g_StaticTable_1427D10C0[];
extern "C" u8 g_StaticTable_1427D1140[];
extern "C" u8 g_StaticTable_1427D11C0[];
extern "C" u8 g_StaticTable_1427D1240[];
extern "C" u8 g_StaticTable_1427D12C0[];
extern "C" u8 g_StaticTable_1427D1340[];
extern "C" u8 g_StaticTable_1427D13C0[];
extern "C" u8 g_StaticTable_1427D4840[];
extern "C" u8 g_StaticTable_1427D6790[];
extern "C" u8 g_StaticTable_1427D6810[];
extern "C" u8 g_StaticTable_1427D6DE0[];
extern "C" u8 g_StaticTable_165E4A498[];
extern "C" u8 g_StaticTable_165E4A4D8[];
extern "C" u8 g_StaticTable_165E4A500[];
extern "C" u8 g_StaticTable_165E4A528[];
extern "C" u8 g_StaticTable_165E4A550[];
extern "C" u8 g_StaticTable_165E4A5A0[];
extern "C" u8 g_StaticTable_165E4A610[];
extern "C" u8 g_StaticTable_165E4A638[];
extern "C" u8 g_StaticTable_165E4B710[];
extern "C" u8 g_StaticTable_165E4B738[];
extern "C" u8 g_StaticTable_165E4B7B0[];
extern "C" u8 g_StaticTable_165E4B810[];
extern "C" u8 g_StaticTable_165E580A0[];
extern "C" u8 g_StaticTable_165E580C8[];
extern "C" u8 g_StaticTable_165E580F8[];
extern "C" u8 g_StaticTable_165E58180[];
extern "C" u8 g_StaticTable_165E581D8[];
extern "C" u8 g_StaticTable_165E58220[];
extern "C" void* g_pGlobalPtr_SCO;
extern "C" u32 g_uGlobalU32_SCO;
extern "C" f32 g_flGlobalF32_SCO;
extern "C" u8 g_bGlobalU8_SCO;


// @decomp va=0x1409c6cb0 symbol=CombatLeaf_1409c6cb0 status=cleaned name=sub_1409c6cb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_1409c6cb0(u8* self, u8 val)
{
    *(u8*)(self + 0x24d5) = val;
}

// @decomp va=0x1409c6cc0 symbol=CombatLeaf_1409c6cc0 status=cleaned name=sub_1409c6cc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_1409c6cc0(u8* self, f32 val)
{
    *(f32*)(self + 0x2570) = val;
}

// @decomp va=0x1409c6cd0 symbol=CombatLeaf_1409c6cd0 status=cleaned name=sub_1409c6cd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_1409c6cd0(u8* self)
{
    return *(f32*)(self + 0x2570);
}

// @decomp va=0x1409c82c0 symbol=C_FirstPersonProxy_vfunc_3_1409c82c0 status=cleaned name=C_FirstPersonProxy::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_FirstPersonProxy_vfunc_3_1409c82c0()
{
    return g_StaticTable_141F035B8;
}

// @decomp va=0x1409c8370 symbol=C_PredictedFirstPersonProxy_vfunc_3_1409c8370 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_PredictedFirstPersonProxy_vfunc_3_1409c8370()
{
    return g_StaticTable_141987CF8;
}

// @decomp va=0x1409c8420 symbol=C_PredictedFirstPersonProxy_vfunc_16_1409c8420 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_16 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_PredictedFirstPersonProxy_vfunc_16_1409c8420()
{
    return g_StaticTable_142340530;
}

// @decomp va=0x1409c8820 symbol=C_PredictedFirstPersonProxy_vfunc_14_1409c8820 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_14 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_PredictedFirstPersonProxy_vfunc_14_1409c8820()
{
    return g_StaticTable_141723CD0;
}

// @decomp va=0x1409c94b0 symbol=C_PredictedFirstPersonProxy_vfunc_252_1409c94b0 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_252 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PredictedFirstPersonProxy_vfunc_252_1409c94b0(u8* self)
{
    *(u32*)(self + 0xa28) |= 0x20u;
}

// @decomp va=0x1409cb1b0 symbol=C_WindowHint_vfunc_12_1409cb1b0 status=cleaned name=C_WindowHint::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WindowHint_vfunc_12_1409cb1b0()
{
    return g_StaticTable_141723990;
}

// @decomp va=0x1409cb630 symbol=C_WindowHint_vfunc_16_1409cb630 status=cleaned name=C_WindowHint::vfunc_16 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WindowHint_vfunc_16_1409cb630()
{
    return g_StaticTable_14233BC90;
}

// @decomp va=0x1409cbfc0 symbol=CombatLeaf_1409cbfc0 status=cleaned name=sub_1409cbfc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_1409cbfc0(u8* self)
{
    return *(f32*)(self + 0xa58);
}

// @decomp va=0x1409cbfd0 symbol=CombatLeaf_1409cbfd0 status=cleaned name=sub_1409cbfd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_1409cbfd0(u8* self)
{
    return *(f32*)(self + 0xa5c);
}

// @decomp va=0x1409cd250 symbol=C_WallrunCurve_vfunc_12_1409cd250 status=cleaned name=C_WallrunCurve::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WallrunCurve_vfunc_12_1409cd250()
{
    return g_StaticTable_141723C10;
}

// @decomp va=0x1409cfa30 symbol=CombatLeaf_1409cfa30 status=cleaned name=sub_1409cfa30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_1409cfa30(u8* self)
{
    return *(u8*)(self + 0xd64);
}

// @decomp va=0x1409d63a0 symbol=C_GrappleHook_vfunc_3_1409d63a0 status=cleaned name=C_GrappleHook::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_GrappleHook_vfunc_3_1409d63a0()
{
    return g_StaticTable_141F0AAF8;
}

// @decomp va=0x1409d6ae0 symbol=C_GrappleHook_vfunc_14_1409d6ae0 status=cleaned name=C_GrappleHook::vfunc_14 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_GrappleHook_vfunc_14_1409d6ae0()
{
    return g_StaticTable_141723AD0;
}

// @decomp va=0x1409dfaf0 symbol=CombatLeaf_1409dfaf0 status=cleaned name=sub_1409dfaf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_1409dfaf0(u8* self)
{
    return *(f32*)(self + 0x2850);
}

// @decomp va=0x1409dfb00 symbol=CombatLeaf_1409dfb00 status=cleaned name=sub_1409dfb00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_1409dfb00(u8* self)
{
    return *(f32*)(self + 0x2854);
}

// @decomp va=0x1409dfc20 symbol=CombatLeaf_1409dfc20 status=cleaned name=sub_1409dfc20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_1409dfc20(u8* self)
{
    return self + 0x2874;
}

// @decomp va=0x1409dfc30 symbol=CombatLeaf_1409dfc30 status=cleaned name=sub_1409dfc30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_1409dfc30(u8* self)
{
    *(u8*)(self + 0x2880) = 0;
}

// @decomp va=0x1409dfdf0 symbol=C_Projectile_vfunc_16_1409dfdf0 status=cleaned name=C_Projectile::vfunc_16 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Projectile_vfunc_16_1409dfdf0()
{
    return g_StaticTable_14233B4B0;
}

// @decomp va=0x1409e1820 symbol=C_BaseGrenade_vfunc_12_1409e1820 status=cleaned name=C_BaseGrenade::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_BaseGrenade_vfunc_12_1409e1820()
{
    return g_StaticTable_141723B10;
}

// @decomp va=0x1409e3010 symbol=C_Projectile_vfunc_3_1409e3010 status=cleaned name=C_Projectile::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Projectile_vfunc_3_1409e3010()
{
    return g_StaticTable_141986338;
}

// @decomp va=0x1409e3fe0 symbol=CombatLeaf_1409e3fe0 status=cleaned name=sub_1409e3fe0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_1409e3fe0(u8* self, u8 val)
{
    *(u8*)(self + 0x24d4) = val;
}

// @decomp va=0x1409e3ff0 symbol=CombatLeaf_1409e3ff0 status=cleaned name=sub_1409e3ff0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_1409e3ff0(u8* self)
{
    return *(u8*)(self + 0x14de);
}

// @decomp va=0x1409e4000 symbol=CombatLeaf_1409e4000 status=cleaned name=sub_1409e4000 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_1409e4000(u8* self, u8 val)
{
    *(u8*)(self + 0x1301) = val;
}

// @decomp va=0x1409e4120 symbol=CombatLeaf_1409e4120 status=cleaned name=sub_1409e4120 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_1409e4120(u8* self)
{
    return *(u32*)(self + 0x133c);
}

// @decomp va=0x1409e4200 symbol=shared_vfunc_9e4200_1409e4200 status=cleaned name=shared_vfunc_9e4200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 shared_vfunc_9e4200_1409e4200(u8* self)
{
    return *(f32*)(self + 0x1790) * *(f32*)(self + 0x3c8);
}

// @decomp va=0x1409e4d10 symbol=CombatLeaf_1409e4d10 status=cleaned name=sub_1409e4d10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_1409e4d10(u8* self)
{
    return *(f32*)(self + 0x24d0);
}

// @decomp va=0x1409e4d20 symbol=CombatLeaf_1409e4d20 status=cleaned name=sub_1409e4d20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_1409e4d20(u8* self)
{
    return *(f32*)(self + 0x1324);
}

// @decomp va=0x1409e4e20 symbol=CombatLeaf_1409e4e20 status=cleaned name=sub_1409e4e20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_1409e4e20(u8* self, f32 val)
{
    *(f32*)(self + 0x1308) = val;
}

// @decomp va=0x1409edc20 symbol=shared_vfunc_9edc20_1409edc20 status=cleaned name=shared_vfunc_9edc20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 shared_vfunc_9edc20_1409edc20(u8* self)
{
    if (*(u8*)(self + 0x2490) != 0)
        return *(f32*)(self + 0x1794);
    return 0.0f;
}

// @decomp va=0x1409edc40 symbol=C_ScriptTraceVolume_vfunc_3_1409edc40 status=cleaned name=C_ScriptTraceVolume::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_ScriptTraceVolume_vfunc_3_1409edc40()
{
    return g_StaticTable_141985E38;
}

// @decomp va=0x1409f2030 symbol=SmartAmmo_WeaponData_Client_vfunc_0_1409f2030 status=cleaned name=SmartAmmo_WeaponData_Client::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* SmartAmmo_WeaponData_Client_vfunc_0_1409f2030()
{
    return g_StaticTable_141723B90;
}

// @decomp va=0x1409f9220 symbol=C_Turret_vfunc_216_1409f9220 status=cleaned name=C_Turret::vfunc_216 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Turret_vfunc_216_1409f9220(u8* self)
{
    return self + 0x18d4;
}

// @decomp va=0x1409f9230 symbol=C_Turret_vfunc_3_1409f9230 status=cleaned name=C_Turret::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Turret_vfunc_3_1409f9230()
{
    return g_StaticTable_141F03828;
}

// @decomp va=0x1409f9740 symbol=C_Turret_vfunc_14_1409f9740 status=cleaned name=C_Turret::vfunc_14 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Turret_vfunc_14_1409f9740()
{
    return g_StaticTable_141723BD0;
}

// @decomp va=0x1409fa790 symbol=C_VortexSphere_vfunc_3_1409fa790 status=cleaned name=C_VortexSphere::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_VortexSphere_vfunc_3_1409fa790()
{
    return g_StaticTable_141F0AFA8;
}

// @decomp va=0x1409fae90 symbol=C_VortexSphere_vfunc_12_1409fae90 status=cleaned name=C_VortexSphere::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_VortexSphere_vfunc_12_1409fae90()
{
    return g_StaticTable_141723D50;
}

// @decomp va=0x1409fddd0 symbol=CombatLeaf_1409fddd0 status=cleaned name=sub_1409fddd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_1409fddd0(u8* self)
{
    return *(u32*)(self + 0xa10);
}

// @decomp va=0x1409fdde0 symbol=C_VortexSphere_vfunc_16_1409fdde0 status=cleaned name=C_VortexSphere::vfunc_16 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_VortexSphere_vfunc_16_1409fdde0()
{
    return g_StaticTable_142340D50;
}

// @decomp va=0x1409fe200 symbol=C_CrossbowBolt_vfunc_12_1409fe200 status=cleaned name=C_CrossbowBolt::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_CrossbowBolt_vfunc_12_1409fe200()
{
    return g_StaticTable_141723C50;
}

// @decomp va=0x1409fe980 symbol=C_CrossbowBolt_vfunc_16_1409fe980 status=cleaned name=C_CrossbowBolt::vfunc_16 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_CrossbowBolt_vfunc_16_1409fe980()
{
    return g_StaticTable_1423404B0;
}

// @decomp va=0x1409fec00 symbol=C_CrossbowBolt_vfunc_3_1409fec00 status=cleaned name=C_CrossbowBolt::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_CrossbowBolt_vfunc_3_1409fec00()
{
    return g_StaticTable_141F07FE8;
}

// @decomp va=0x1409ff430 symbol=CombatLeaf_1409ff430 status=cleaned name=sub_1409ff430 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_1409ff430(u8* self, u32 val)
{
    *(u32*)(self + 0x2804) = val;
}

// @decomp va=0x1409ffcf0 symbol=C_CrossbowBolt_vfunc_145_1409ffcf0 status=cleaned name=C_CrossbowBolt::vfunc_145 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_CrossbowBolt_vfunc_145_1409ffcf0()
{
    return 0x46404013u;
}

// @decomp va=0x140a011d0 symbol=C_Missile_vfunc_3_140a011d0 status=cleaned name=C_Missile::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Missile_vfunc_3_140a011d0()
{
    return g_StaticTable_1419868D8;
}

// @decomp va=0x140a012e0 symbol=C_Missile_vfunc_16_140a012e0 status=cleaned name=C_Missile::vfunc_16 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Missile_vfunc_16_140a012e0()
{
    return g_StaticTable_14233ACD0;
}

// @decomp va=0x140a03b90 symbol=C_Missile_vfunc_12_140a03b90 status=cleaned name=C_Missile::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Missile_vfunc_12_140a03b90()
{
    return g_StaticTable_141723B50;
}

// @decomp va=0x140a09020 symbol=C_ZiplineEnd_vfunc_3_140a09020 status=cleaned name=C_ZiplineEnd::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_ZiplineEnd_vfunc_3_140a09020()
{
    return g_StaticTable_1419875D8;
}

// @decomp va=0x140a090d0 symbol=C_Zipline_vfunc_3_140a090d0 status=cleaned name=C_Zipline::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Zipline_vfunc_3_140a090d0()
{
    return g_StaticTable_1419897D8;
}

// @decomp va=0x140a0bce0 symbol=C_Zipline_vfunc_16_140a0bce0 status=cleaned name=C_Zipline::vfunc_16 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Zipline_vfunc_16_140a0bce0()
{
    return g_StaticTable_142341E50;
}

// @decomp va=0x140a0c450 symbol=C_Zipline_vfunc_14_140a0c450 status=cleaned name=C_Zipline::vfunc_14 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Zipline_vfunc_14_140a0c450()
{
    return g_StaticTable_141723A90;
}

// @decomp va=0x140a23d50 symbol=CombatLeaf_140a23d50 status=cleaned name=sub_140a23d50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_140a23d50()
{
    return g_StaticTable_1414B2A28;
}

// @decomp va=0x140a25db0 symbol=CombatLeaf_140a25db0 status=cleaned name=sub_140a25db0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a25db0(u8* self)
{
    return *(u32*)(self + 0x29cc);
}

// @decomp va=0x140a25dc0 symbol=CombatLeaf_140a25dc0 status=cleaned name=sub_140a25dc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatLeaf_140a25dc0(u8* self)
{
    return *(u8*)(self + 0x1350) >= 1;
}

// @decomp va=0x140a25dd0 symbol=CombatLeaf_140a25dd0 status=cleaned name=sub_140a25dd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a25dd0(u8* self)
{
    return *(u32*)(self + 0x1674);
}

// @decomp va=0x140a263b0 symbol=CombatLeaf_140a263b0 status=cleaned name=sub_140a263b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_140a263b0(u8* self)
{
    return self + 0x16c0;
}

// @decomp va=0x140a26520 symbol=CombatLeaf_140a26520 status=cleaned name=sub_140a26520 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_140a26520(u8* self)
{
    return *(void**)(self + 0x2048);
}

// @decomp va=0x140a26530 symbol=CombatLeaf_140a26530 status=cleaned name=sub_140a26530 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_140a26530(u8* self)
{
    return *(void**)(self + 0x2050);
}

// @decomp va=0x140a26540 symbol=C_WeaponX_vfunc_3_140a26540 status=cleaned name=C_WeaponX::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WeaponX_vfunc_3_140a26540()
{
    return g_StaticTable_141F0B108;
}

// @decomp va=0x140a2c5f0 symbol=C_WeaponX_vfunc_14_140a2c5f0 status=cleaned name=C_WeaponX::vfunc_14 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WeaponX_vfunc_14_140a2c5f0()
{
    return g_StaticTable_141723E50;
}

// @decomp va=0x140a2ed40 symbol=C_WeaponX_vfunc_16_140a2ed40 status=cleaned name=C_WeaponX::vfunc_16 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WeaponX_vfunc_16_140a2ed40()
{
    return g_StaticTable_142342DD0;
}

// @decomp va=0x140a396b0 symbol=CombatLeaf_140a396b0 status=cleaned name=sub_140a396b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a396b0(u8* self)
{
    return *(u32*)(self + 0x132c);
}

// @decomp va=0x140a39c70 symbol=CombatLeaf_140a39c70 status=cleaned name=sub_140a39c70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64* CombatLeaf_140a39c70(u8* self, u64* out)
{
    *out = *(u64*)(self + 0x1870);
    return out;
}

// @decomp va=0x140a39c80 symbol=CombatLeaf_140a39c80 status=cleaned name=sub_140a39c80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64* CombatLeaf_140a39c80(u8* self, u64* out)
{
    *out = *(u64*)(self + 0x1880);
    return out;
}

// @decomp va=0x140a3c310 symbol=CombatLeaf_140a3c310 status=cleaned name=sub_140a3c310 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatLeaf_140a3c310(u8* self)
{
    return *(s32*)(self + 0x1354) != -1;
}

// @decomp va=0x140a3d180 symbol=CombatLeaf_140a3d180 status=cleaned name=sub_140a3d180 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_140a3d180(u8* self)
{
    return *(void**)(self + 0x63f0);
}

// @decomp va=0x140a3d560 symbol=CombatLeaf_140a3d560 status=cleaned name=sub_140a3d560 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_140a3d560(u8* self, u32 val)
{
    *(u32*)(self + 0x1440) = val;
}

// @decomp va=0x140a3d570 symbol=CombatLeaf_140a3d570 status=cleaned name=sub_140a3d570 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a3d570(u8* self)
{
    return *(u32*)(self + 0x1440);
}

// @decomp va=0x140a434d0 symbol=CombatLeaf_140a434d0 status=cleaned name=sub_140a434d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a434d0(u8* self)
{
    return *(u32*)(*(u8**)(self + 0x16b8) + 0x264);
}

// @decomp va=0x140a43500 symbol=CombatLeaf_140a43500 status=cleaned name=sub_140a43500 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a43500(u8* self)
{
    return *(f32*)(self + 0x1de0);
}

// @decomp va=0x140a43560 symbol=CombatLeaf_140a43560 status=cleaned name=sub_140a43560 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a43560(u8* self)
{
    return *(f32*)(self + 0x1de8);
}

// @decomp va=0x140a436b0 symbol=CombatLeaf_140a436b0 status=cleaned name=sub_140a436b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a436b0(u8* self)
{
    return *(f32*)(self + 0x1df0);
}

// @decomp va=0x140a43730 symbol=CombatLeaf_140a43730 status=cleaned name=sub_140a43730 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a43730(u8* self)
{
    return *(u8*)(*(u8**)(self + 0x16b8) + 0x277);
}

// @decomp va=0x140a43740 symbol=CombatLeaf_140a43740 status=cleaned name=sub_140a43740 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatLeaf_140a43740(u8* self)
{
    return (u32)(*(s32*)(self + 0x27e0) - 4) <= 1u;
}

// @decomp va=0x140a43e60 symbol=CombatLeaf_140a43e60 status=cleaned name=sub_140a43e60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatLeaf_140a43e60(u8* self)
{
    return *(s32*)(self + 0x166c) - *(s32*)(self + 0x1670);
}

// @decomp va=0x140a447c0 symbol=CombatLeaf_140a447c0 status=cleaned name=sub_140a447c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatLeaf_140a447c0(u8* self)
{
    return *(s32*)(self + 0x1344) == 0xb;
}

// @decomp va=0x140a4d540 symbol=CombatLeaf_140a4d540 status=cleaned name=sub_140a4d540 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a4d540(u8* self)
{
    return *(u8*)(self + 0x19f0);
}

// @decomp va=0x140a4eb20 symbol=CombatLeaf_140a4eb20 status=cleaned name=sub_140a4eb20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a4eb20(u8* self)
{
    return *(u32*)(self + 0x166c);
}

// @decomp va=0x140a50190 symbol=CombatLeaf_140a50190 status=cleaned name=sub_140a50190 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a50190(u8* self)
{
    return *(u32*)(self + 0x1b40);
}

// @decomp va=0x140a501a0 symbol=CombatLeaf_140a501a0 status=cleaned name=sub_140a501a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a501a0(u8* self)
{
    return *(u32*)(self + 0x1b68);
}

// @decomp va=0x140a501b0 symbol=CombatLeaf_140a501b0 status=cleaned name=sub_140a501b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_140a501b0(u8* self)
{
    return *(void**)(self + 0x1b88);
}

// @decomp va=0x140a50510 symbol=CombatLeaf_140a50510 status=cleaned name=sub_140a50510 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatLeaf_140a50510(u8* self)
{
    *(u32*)(self + 0x133c) = 0xffffffffu;
}

// @decomp va=0x140a50790 symbol=CombatLeaf_140a50790 status=cleaned name=sub_140a50790 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatLeaf_140a50790(u8* self)
{
    return (u32)(*(s32*)(self + 0x1344) - 0x13) <= 1u;
}

// @decomp va=0x140a50970 symbol=CombatLeaf_140a50970 status=cleaned name=sub_140a50970 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a50970(u8* self)
{
    return *(f32*)(self + 0x1d34);
}

// @decomp va=0x140a50c00 symbol=CombatLeaf_140a50c00 status=cleaned name=sub_140a50c00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a50c00(u8* self)
{
    return *(u32*)(self + 0x1bdc);
}

// @decomp va=0x140a50c10 symbol=CombatLeaf_140a50c10 status=cleaned name=sub_140a50c10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a50c10(u8* self)
{
    return *(u32*)(self + 0x1bd8);
}

// @decomp va=0x140a50d10 symbol=CombatLeaf_140a50d10 status=cleaned name=sub_140a50d10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a50d10(u8* self)
{
    return *(u32*)(self + 0x1d50);
}

// @decomp va=0x140a51050 symbol=CombatLeaf_140a51050 status=cleaned name=sub_140a51050 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a51050(u8* self)
{
    return *(u8*)(self + 0x134a);
}

// @decomp va=0x140a54e80 symbol=CombatLeaf_140a54e80 status=cleaned name=sub_140a54e80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a54e80(u8* self)
{
    return *(u8*)(self + 0x1448);
}

// @decomp va=0x140a54f40 symbol=CombatLeaf_140a54f40 status=cleaned name=sub_140a54f40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a54f40(u8* self)
{
    return *(f32*)(self + 0x23d0);
}

// @decomp va=0x140a57120 symbol=CombatLeaf_140a57120 status=cleaned name=sub_140a57120 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a57120(u8* self)
{
    return *(f32*)(self + 0x1c38);
}

// @decomp va=0x140a58c40 symbol=CombatLeaf_140a58c40 status=cleaned name=sub_140a58c40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a58c40(u8* self)
{
    return *(u32*)(self + 0x168c);
}

// @decomp va=0x140a58ee0 symbol=CombatLeaf_140a58ee0 status=cleaned name=sub_140a58ee0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a58ee0(u8* self)
{
    return *(f32*)(self + 0x130c);
}

// @decomp va=0x140a5ae50 symbol=CombatLeaf_140a5ae50 status=cleaned name=sub_140a5ae50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5ae50(u8* self)
{
    return *(u32*)(self + 0x1a3c);
}

// @decomp va=0x140a5ae60 symbol=CombatLeaf_140a5ae60 status=cleaned name=sub_140a5ae60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5ae60(u8* self)
{
    return *(u32*)(self + 0x2038);
}

// @decomp va=0x140a5ae70 symbol=CombatLeaf_140a5ae70 status=cleaned name=sub_140a5ae70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a5ae70(u8* self)
{
    return *(f32*)(self + 0x1a98);
}

// @decomp va=0x140a5b010 symbol=CombatLeaf_140a5b010 status=cleaned name=sub_140a5b010 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a5b010(u8* self)
{
    return *(f32*)(self + 0x1a9c);
}

// @decomp va=0x140a5b060 symbol=CombatLeaf_140a5b060 status=cleaned name=sub_140a5b060 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a5b060(u8* self)
{
    return *(f32*)(self + 0x1ab0);
}

// @decomp va=0x140a5b070 symbol=CombatLeaf_140a5b070 status=cleaned name=sub_140a5b070 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a5b070(u8* self)
{
    return *(f32*)(self + 0x1ab4);
}

// @decomp va=0x140a5b080 symbol=CombatLeaf_140a5b080 status=cleaned name=sub_140a5b080 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_140a5b080(u8* self)
{
    return *(void**)(self + 0x1af0);
}

// @decomp va=0x140a5b090 symbol=CombatLeaf_140a5b090 status=cleaned name=sub_140a5b090 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b090(u8* self)
{
    return *(u8*)(self + 0x1aa4);
}

// @decomp va=0x140a5b0a0 symbol=CombatLeaf_140a5b0a0 status=cleaned name=sub_140a5b0a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b0a0(u8* self)
{
    return *(u8*)(self + 0x1aa5);
}

// @decomp va=0x140a5b0b0 symbol=CombatLeaf_140a5b0b0 status=cleaned name=sub_140a5b0b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a5b0b0(u8* self)
{
    return *(f32*)(self + 0x1c94);
}

// @decomp va=0x140a5b0c0 symbol=CombatLeaf_140a5b0c0 status=cleaned name=sub_140a5b0c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a5b0c0(u8* self)
{
    return *(f32*)(self + 0x1c98);
}

// @decomp va=0x140a5b140 symbol=CombatLeaf_140a5b140 status=cleaned name=sub_140a5b140 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b140(u8* self)
{
    return *(u32*)(self + 0x13d8);
}

// @decomp va=0x140a5b170 symbol=CombatLeaf_140a5b170 status=cleaned name=sub_140a5b170 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b170(u8* self)
{
    return *(u8*)(self + 0x22a4);
}

// @decomp va=0x140a5b280 symbol=CombatLeaf_140a5b280 status=cleaned name=sub_140a5b280 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b280(u8* self)
{
    return *(u8*)(self + 0x1a0e);
}

// @decomp va=0x140a5b290 symbol=CombatLeaf_140a5b290 status=cleaned name=sub_140a5b290 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b290(u8* self)
{
    return *(u32*)(self + 0x1430);
}

// @decomp va=0x140a5b2a0 symbol=CombatLeaf_140a5b2a0 status=cleaned name=sub_140a5b2a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b2a0(u8* self)
{
    return *(u32*)(self + 0x13fc);
}

// @decomp va=0x140a5b2b0 symbol=CombatLeaf_140a5b2b0 status=cleaned name=sub_140a5b2b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a5b2b0(u8* self)
{
    return *(f32*)(self + 0x141c);
}

// @decomp va=0x140a5b460 symbol=CombatLeaf_140a5b460 status=cleaned name=sub_140a5b460 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b460(u8* self)
{
    return *(u32*)(self + 0x134c);
}

// @decomp va=0x140a5b470 symbol=CombatLeaf_140a5b470 status=cleaned name=sub_140a5b470 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5b470(u8* self)
{
    return *(u8*)(self + 0x1696);
}

// @decomp va=0x140a5c820 symbol=CombatLeaf_140a5c820 status=cleaned name=sub_140a5c820 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatLeaf_140a5c820(u8* self)
{
    return *(f32*)(self + 0x140c);
}

// @decomp va=0x140a5c860 symbol=CombatLeaf_140a5c860 status=cleaned name=sub_140a5c860 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5c860(u8* self)
{
    return *(u32*)(self + 0x1410);
}

// @decomp va=0x140a5c8a0 symbol=CombatLeaf_140a5c8a0 status=cleaned name=sub_140a5c8a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_140a5c8a0(u8* self)
{
    return *(u32*)(self + 0x1414);
}

// @decomp va=0x140a6bc90 symbol=CombatLeaf_140a6bc90 status=cleaned name=sub_140a6bc90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatLeaf_140a6bc90()
{
    return g_StaticTable_1413ABFC0;
}

// @decomp va=0x140a6c9d0 symbol=FullscreenViewport_vfunc_6_140a6c9d0 status=cleaned name=FullscreenViewport::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* FullscreenViewport_vfunc_6_140a6c9d0(u8* self)
{
    return *(void**)(self + 0x80);
}

// @decomp va=0x140a6f0a0 symbol=C_PhysicsObject_vfunc_6_140a6f0a0 status=cleaned name=C_PhysicsObject::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_PhysicsObject_vfunc_6_140a6f0a0(u8* self)
{
    return *(u8*)(self + 0x98);
}

// @decomp va=0x140a6f0b0 symbol=C_PhysicsObject_vfunc_33_140a6f0b0 status=cleaned name=C_PhysicsObject::vfunc_33 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_vfunc_33_140a6f0b0(u8* self, u32 val)
{
    *(u32*)(self + 0x28) = val;
}

// @decomp va=0x140a6f140 symbol=shared_vfunc_a6f140_140a6f140 status=cleaned name=shared_vfunc_a6f140 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* shared_vfunc_a6f140_140a6f140(u8* self)
{
    return self + 0x30;
}

// @decomp va=0x140a6f150 symbol=C_PhysicsObject_vfunc_10_140a6f150 status=cleaned name=C_PhysicsObject::vfunc_10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_vfunc_10_140a6f150(u8* self, f32 val)
{
    *(f32*)(*(u8**)(self + 8) + 0xf0) = val;
}

// @decomp va=0x140a6f160 symbol=C_PhysicsObject_vfunc_11_140a6f160 status=cleaned name=C_PhysicsObject::vfunc_11 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 C_PhysicsObject_vfunc_11_140a6f160(u8* self)
{
    return *(f32*)(*(u8**)(self + 8) + 0xf0);
}

// @decomp va=0x140a6f180 symbol=C_PhysicsObject_vfunc_26_140a6f180 status=cleaned name=C_PhysicsObject::vfunc_26 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 C_PhysicsObject_vfunc_26_140a6f180(u8* self)
{
    return *(f32*)(*(u8**)(self + 8) + 0x100);
}

// @decomp va=0x140a6f980 symbol=C_PhysicsObject_vfunc_18_140a6f980 status=cleaned name=C_PhysicsObject::vfunc_18 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_PhysicsObject_vfunc_18_140a6f980(u8* self)
{
    return *(u16*)(self + 0x20);
}

// @decomp va=0x140a6f9b0 symbol=C_PhysicsObject_vfunc_20_140a6f9b0 status=cleaned name=C_PhysicsObject::vfunc_20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_PhysicsObject_vfunc_20_140a6f9b0(u8* self)
{
    return *(u16*)(self + 0x22);
}

// @decomp va=0x140a89450 symbol=C_PhysicsObject_vfunc_27_140a89450 status=cleaned name=C_PhysicsObject::vfunc_27 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 C_PhysicsObject_vfunc_27_140a89450(u8* self)
{
    return *(f32*)(*(u8**)(self + 8) + 0xc8);
}

// @decomp va=0x140aa7680 symbol=CombatLeaf_140aa7680 status=cleaned name=sub_140aa7680 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatLeaf_140aa7680(u8* self)
{
    return *(u8*)(self + 0) != 0;
}

// @decomp va=0x140aa8ce0 symbol=shared_vfunc_aa8ce0_140aa8ce0 status=cleaned name=shared_vfunc_aa8ce0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 shared_vfunc_aa8ce0_140aa8ce0(u8* self)
{
    return 1ULL << *(s32*)(self + 0x78);
}

// @decomp va=0x140aa9030 symbol=C_OP_ConstrainDistanceToPath_vfunc_8_140aa9030 status=cleaned name=C_OP_ConstrainDistanceToPath::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_OP_ConstrainDistanceToPath_vfunc_8_140aa9030()
{
    return 0x101u;
}

// @decomp va=0x140aa9630 symbol=shared_vfunc_aa9630_140aa9630 status=cleaned name=shared_vfunc_aa9630 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 shared_vfunc_aa9630_140aa9630(u8* self)
{
    return 1ULL << *(s32*)(self + 0x70);
}

// @decomp va=0x140aa9ed0 symbol=C_OP_WorldCollideConstraint_vfunc_2_140aa9ed0 status=cleaned name=C_OP_WorldCollideConstraint::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_OP_WorldCollideConstraint_vfunc_2_140aa9ed0()
{
    return 0x1f10u;
}

// @decomp va=0x140aac280 symbol=shared_vfunc_aac280_140aac280 status=cleaned name=shared_vfunc_aac280 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 shared_vfunc_aac280_140aac280(u8* self)
{
    return *(u8*)(self + 0x16);
}

// @decomp va=0x140aac290 symbol=shared_vfunc_aac290_140aac290 status=cleaned name=shared_vfunc_aac290 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 shared_vfunc_aac290_140aac290(u8* self)
{
    return *(u8*)(self + 0x15);
}

// @decomp va=0x140aac2a0 symbol=shared_vfunc_aac2a0_140aac2a0 status=cleaned name=shared_vfunc_aac2a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 shared_vfunc_aac2a0_140aac2a0(u8* self)
{
    return *(u8*)(self + 0x14);
}

// @decomp va=0x140aaf790 symbol=shared_vfunc_aaf790_140aaf790 status=cleaned name=shared_vfunc_aaf790 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 shared_vfunc_aaf790_140aaf790()
{
    return 0x100u;
}

// @decomp va=0x140ab00e0 symbol=C_INIT_CreateInEpitrochoid_vfunc_12_140ab00e0 status=cleaned name=C_INIT_CreateInEpitrochoid::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_CreateInEpitrochoid_vfunc_12_140ab00e0(u8* self)
{
    return 1ULL << *(s32*)(self + 0x84);
}

// @decomp va=0x140ab00f0 symbol=C_INIT_CreateInEpitrochoid_vfunc_33_140ab00f0 status=cleaned name=C_INIT_CreateInEpitrochoid::vfunc_33 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_INIT_CreateInEpitrochoid_vfunc_33_140ab00f0(u8* self)
{
    return *(u8*)(self + 0x9a) != 0;
}

// @decomp va=0x140ab06a0 symbol=C_INIT_CreateOnModel_vfunc_7_140ab06a0 status=cleaned name=C_INIT_CreateOnModel::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateOnModel_vfunc_7_140ab06a0()
{
    return 0xc105u;
}

// @decomp va=0x140ab06b0 symbol=C_INIT_SetHitboxToModel_vfunc_4_140ab06b0 status=cleaned name=C_INIT_SetHitboxToModel::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_SetHitboxToModel_vfunc_4_140ab06b0()
{
    return 0x500u;
}

// @decomp va=0x140ab0bf0 symbol=C_INIT_SetHitboxToModel_vfunc_7_140ab0bf0 status=cleaned name=C_INIT_SetHitboxToModel::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_SetHitboxToModel_vfunc_7_140ab0bf0()
{
    return 0xc000u;
}

// @decomp va=0x140ab0c00 symbol=C_INIT_SetHitboxToClosest_vfunc_4_140ab0c00 status=cleaned name=C_INIT_SetHitboxToClosest::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_SetHitboxToClosest_vfunc_4_140ab0c00()
{
    return 0x600u;
}

// @decomp va=0x140ab3250 symbol=shared_vfunc_ab3250_140ab3250 status=cleaned name=shared_vfunc_ab3250 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 shared_vfunc_ab3250_140ab3250(u8* self)
{
    return 1ULL << *(s32*)(self + 0x90);
}

// @decomp va=0x140ab3880 symbol=C_INIT_PositionOffset_vfunc_8_140ab3880 status=cleaned name=C_INIT_PositionOffset::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_PositionOffset_vfunc_8_140ab3880()
{
    return 0x10du;
}

// @decomp va=0x140ab4070 symbol=C_INIT_RandomSequence_vfunc_2_140ab4070 status=cleaned name=C_INIT_RandomSequence::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomSequence_vfunc_2_140ab4070()
{
    return 0x104u;
}

// @decomp va=0x140ab4450 symbol=C_INIT_LifespanFromVelocity_vfunc_8_140ab4450 status=cleaned name=C_INIT_LifespanFromVelocity::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_LifespanFromVelocity_vfunc_8_140ab4450()
{
    return 0x105u;
}

// @decomp va=0x140ab4460 symbol=C_INIT_InitialVelocityNoise_vfunc_9_140ab4460 status=cleaned name=C_INIT_InitialVelocityNoise::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_InitialVelocityNoise_vfunc_9_140ab4460(u8* self)
{
    return 1ULL << *(s32*)(self + 0xc4);
}

// @decomp va=0x140ab5550 symbol=shared_vfunc_ab5550_140ab5550 status=cleaned name=shared_vfunc_ab5550 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 shared_vfunc_ab5550_140ab5550()
{
    return 0x80u;
}

// @decomp va=0x140ab6bc0 symbol=C_INIT_RandomColor_vfunc_9_140ab6bc0 status=cleaned name=C_INIT_RandomColor::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_RandomColor_vfunc_9_140ab6bc0(u8* self)
{
    return 1ULL << *(s32*)(self + 0xa0);
}

// @decomp va=0x140ab6da0 symbol=shared_vfunc_ab6da0_140ab6da0 status=cleaned name=shared_vfunc_ab6da0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 shared_vfunc_ab6da0_140ab6da0()
{
    return 0x400u;
}

// @decomp va=0x140ab6e50 symbol=C_INIT_RandomSequence_vfunc_7_140ab6e50 status=cleaned name=C_INIT_RandomSequence::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomSequence_vfunc_7_140ab6e50()
{
    return 0x200u;
}

// @decomp va=0x140ab7210 symbol=C_INIT_SequenceFromCP_vfunc_9_140ab7210 status=cleaned name=C_INIT_SequenceFromCP::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_SequenceFromCP_vfunc_9_140ab7210(u8* self)
{
    return 1ULL << *(s32*)(self + 0x7c);
}

// @decomp va=0x140ab87e0 symbol=C_INIT_MoveBetweenPoints_vfunc_8_140ab87e0 status=cleaned name=C_INIT_MoveBetweenPoints::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_MoveBetweenPoints_vfunc_8_140ab87e0()
{
    return 0x505u;
}

// @decomp va=0x140ab87f0 symbol=C_INIT_DistanceToCPInit_vfunc_9_140ab87f0 status=cleaned name=C_INIT_DistanceToCPInit::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_DistanceToCPInit_vfunc_9_140ab87f0(u8* self)
{
    return 1ULL << *(s32*)(self + 0x8c);
}

// @decomp va=0x140ab8800 symbol=C_INIT_MoveBetweenPoints_vfunc_33_140ab8800 status=cleaned name=C_INIT_MoveBetweenPoints::vfunc_33 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_INIT_MoveBetweenPoints_vfunc_33_140ab8800(u8* self)
{
    return *(u8*)(self + 0x90) != 0;
}

// @decomp va=0x140ab95c0 symbol=C_INIT_AgeNoise_vfunc_8_140ab95c0 status=cleaned name=C_INIT_AgeNoise::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_AgeNoise_vfunc_8_140ab95c0()
{
    return 0x103u;
}

// @decomp va=0x140aba130 symbol=C_INIT_RemapScalarToVector_vfunc_7_140aba130 status=cleaned name=C_INIT_RemapScalarToVector::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_RemapScalarToVector_vfunc_7_140aba130(u8* self)
{
    return 4u | (1u << *(s32*)(self + 0x7c));
}

// @decomp va=0x140aba140 symbol=C_INIT_RemapScalarToVector_vfunc_9_140aba140 status=cleaned name=C_INIT_RemapScalarToVector::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_RemapScalarToVector_vfunc_9_140aba140(u8* self)
{
    return 1ULL << *(s32*)(self + 0xac);
}

// @decomp va=0x140aba5e0 symbol=C_INIT_OffsetVectorToVector_vfunc_9_140aba5e0 status=cleaned name=C_INIT_OffsetVectorToVector::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_OffsetVectorToVector_vfunc_9_140aba5e0(u8* self)
{
    return 1ULL << *(s32*)(self + 0xa8);
}

// @decomp va=0x140aba790 symbol=C_INIT_CreateSequentialPath_vfunc_7_140aba790 status=cleaned name=C_INIT_CreateSequentialPath::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateSequentialPath_vfunc_7_140aba790()
{
    return 0x8005u;
}

// @decomp va=0x140abae10 symbol=C_INIT_InitialRepulsionVelocity_vfunc_8_140abae10 status=cleaned name=C_INIT_InitialRepulsionVelocity::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_InitialRepulsionVelocity_vfunc_8_140abae10()
{
    return 0x108u;
}

// @decomp va=0x140abba90 symbol=C_INIT_RandomSecondSequence_vfunc_7_140abba90 status=cleaned name=C_INIT_RandomSecondSequence::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomSecondSequence_vfunc_7_140abba90()
{
    return 0x2000u;
}

// @decomp va=0x140abc620 symbol=C_INIT_ChaoticAttractor_vfunc_9_140abc620 status=cleaned name=C_INIT_ChaoticAttractor::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_ChaoticAttractor_vfunc_9_140abc620(u8* self)
{
    return 1ULL << *(s32*)(self + 0x94);
}

// @decomp va=0x140abee10 symbol=C_INIT_ModelCull_vfunc_4_140abee10 status=cleaned name=C_INIT_ModelCull::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_ModelCull_vfunc_4_140abee10()
{
    return 0x420u;
}

// @decomp va=0x140abef90 symbol=C_INIT_NormalAlignToCP_vfunc_7_140abef90 status=cleaned name=C_INIT_NormalAlignToCP::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_NormalAlignToCP_vfunc_7_140abef90()
{
    return 0x280000u;
}

// @decomp va=0x140abf0f0 symbol=C_INIT_NormalOffset_vfunc_7_140abf0f0 status=cleaned name=C_INIT_NormalOffset::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_NormalOffset_vfunc_7_140abf0f0()
{
    return 0x200100u;
}

// @decomp va=0x140abf100 symbol=C_INIT_NormalOffset_vfunc_8_140abf100 status=cleaned name=C_INIT_NormalOffset::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_NormalOffset_vfunc_8_140abf100()
{
    return 0x200000u;
}

// @decomp va=0x140abf3b0 symbol=C_INIT_RemapSpeedToScalar_vfunc_8_140abf3b0 status=cleaned name=C_INIT_RemapSpeedToScalar::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_RemapSpeedToScalar_vfunc_8_140abf3b0(u8* self)
{
    return 5u | (1u << *(s32*)(self + 0x78));
}

// @decomp va=0x140f80520 symbol=CEntityFactory_vfunc_3_140f80520 status=cleaned name=CEntityFactory::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CEntityFactory_vfunc_3_140f80520()
{
    return g_StaticTable_14172C230;
}

// @decomp va=0x140f80ba0 symbol=CInfoPlacementHelper_vfunc_3_140f80ba0 status=cleaned name=CInfoPlacementHelper::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CInfoPlacementHelper_vfunc_3_140f80ba0()
{
    return g_StaticTable_165E4A498;
}

// @decomp va=0x140f81750 symbol=CPortal_PointPush_vfunc_5_140f81750 status=cleaned name=CPortal_PointPush::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CPortal_PointPush_vfunc_5_140f81750()
{
    return g_StaticTable_14172C270;
}

// @decomp va=0x140f81ce0 symbol=CPortal_PointPush_vfunc_3_140f81ce0 status=cleaned name=CPortal_PointPush::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CPortal_PointPush_vfunc_3_140f81ce0()
{
    return g_StaticTable_165E4A4D8;
}

// @decomp va=0x140f926b0 symbol=CFirstPersonProxy_vfunc_3_140f926b0 status=cleaned name=CFirstPersonProxy::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CFirstPersonProxy_vfunc_3_140f926b0()
{
    return g_StaticTable_165E4A5A0;
}

// @decomp va=0x140f926c0 symbol=CPredictedFirstPersonProxy_vfunc_3_140f926c0 status=cleaned name=CPredictedFirstPersonProxy::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CPredictedFirstPersonProxy_vfunc_3_140f926c0()
{
    return g_StaticTable_165E4A610;
}

// @decomp va=0x140f92df0 symbol=CPredictedFirstPersonProxy_vfunc_6_140f92df0 status=cleaned name=CPredictedFirstPersonProxy::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CPredictedFirstPersonProxy_vfunc_6_140f92df0()
{
    return g_StaticTable_1427D1340;
}

// @decomp va=0x140f93220 symbol=CEntityFactory_vfunc_3_140f93220 status=cleaned name=CEntityFactory::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CEntityFactory_vfunc_3_140f93220()
{
    return g_StaticTable_14172C4F0;
}

// @decomp va=0x140f93230 symbol=CPredictedFirstPersonProxy_vfunc_5_140f93230 status=cleaned name=CPredictedFirstPersonProxy::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CPredictedFirstPersonProxy_vfunc_5_140f93230()
{
    return g_StaticTable_14172C670;
}

// @decomp va=0x140f93990 symbol=CWindowHint_vfunc_5_140f93990 status=cleaned name=CWindowHint::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWindowHint_vfunc_5_140f93990()
{
    return g_StaticTable_14172C770;
}

// @decomp va=0x140f939a0 symbol=CWindowHint_vfunc_6_140f939a0 status=cleaned name=CWindowHint::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWindowHint_vfunc_6_140f939a0()
{
    return g_StaticTable_1427D0FC0;
}

// @decomp va=0x140f95e90 symbol=CEntityFactory_vfunc_3_140f95e90 status=cleaned name=CEntityFactory::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CEntityFactory_vfunc_3_140f95e90()
{
    return g_StaticTable_14172C8B0;
}

// @decomp va=0x140f9de70 symbol=CGrappleHook_vfunc_3_140f9de70 status=cleaned name=CGrappleHook::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CGrappleHook_vfunc_3_140f9de70()
{
    return g_StaticTable_165E580A0;
}

// @decomp va=0x140f9e850 symbol=CEntityFactory_vfunc_3_140f9e850 status=cleaned name=CEntityFactory::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CEntityFactory_vfunc_3_140f9e850()
{
    return g_StaticTable_14172C570;
}

// @decomp va=0x140fa6b30 symbol=CMissile_vfunc_147_140fa6b30 status=cleaned name=CMissile::vfunc_147 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CMissile_vfunc_147_140fa6b30(u8* self)
{
    return *(f32*)(self + 0x24a8);
}

// @decomp va=0x140fa6b40 symbol=CMissile_vfunc_148_140fa6b40 status=cleaned name=CMissile::vfunc_148 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CMissile_vfunc_148_140fa6b40(u8* self, f32 val)
{
    *(f32*)(self + 0x24a8) = val;
}

// @decomp va=0x140fa6c30 symbol=CCrossbowBolt_vfunc_147_140fa6c30 status=cleaned name=CCrossbowBolt::vfunc_147 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CCrossbowBolt_vfunc_147_140fa6c30(u8* self)
{
    return *(f32*)(self + 0x24c8);
}

// @decomp va=0x140fa6c40 symbol=CProjectile_vfunc_6_140fa6c40 status=cleaned name=CProjectile::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CProjectile_vfunc_6_140fa6c40()
{
    return g_StaticTable_1427D11C0;
}

// @decomp va=0x140fa8970 symbol=CProjectile_vfunc_5_140fa8970 status=cleaned name=CProjectile::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CProjectile_vfunc_5_140fa8970()
{
    return g_StaticTable_14172C330;
}

// @decomp va=0x140fa8fd0 symbol=CProjectile_vfunc_3_140fa8fd0 status=cleaned name=CProjectile::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CProjectile_vfunc_3_140fa8fd0()
{
    return g_StaticTable_165E4A550;
}

// @decomp va=0x140faa920 symbol=shared_vfunc_faa920_140faa920 status=cleaned name=shared_vfunc_faa920 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 shared_vfunc_faa920_140faa920(u8* self)
{
    return *(f32*)(self + 0x1688) * *(f32*)(self + 0x5b8);
}

// @decomp va=0x140fac960 symbol=CTEProjectileTrail_vfunc_0_140fac960 status=cleaned name=CTEProjectileTrail::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTEProjectileTrail_vfunc_0_140fac960()
{
    return g_StaticTable_165E4B710;
}

// @decomp va=0x140fb1390 symbol=shared_vfunc_fb1390_140fb1390 status=cleaned name=shared_vfunc_fb1390 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 shared_vfunc_fb1390_140fb1390(u8* self)
{
    if (*(u8*)(self + 0x2388) != 0)
        return *(f32*)(self + 0x168c);
    return 0.0f;
}

// @decomp va=0x140fb13b0 symbol=CScriptTraceVolume_vfunc_3_140fb13b0 status=cleaned name=CScriptTraceVolume::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CScriptTraceVolume_vfunc_3_140fb13b0()
{
    return g_StaticTable_165E4B7B0;
}

// @decomp va=0x140fb2280 symbol=CScriptTraceVolume_vfunc_6_140fb2280 status=cleaned name=CScriptTraceVolume::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CScriptTraceVolume_vfunc_6_140fb2280()
{
    return g_StaticTable_1427D1140;
}

// @decomp va=0x140fb2780 symbol=CScriptTraceVolume_vfunc_5_140fb2780 status=cleaned name=CScriptTraceVolume::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CScriptTraceVolume_vfunc_5_140fb2780()
{
    return g_StaticTable_14172C5F0;
}

// @decomp va=0x140fbbf00 symbol=CTurret_vfunc_3_140fbbf00 status=cleaned name=CTurret::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTurret_vfunc_3_140fbbf00()
{
    return g_StaticTable_165E4A500;
}

// @decomp va=0x140fbc4e0 symbol=CTurret_vfunc_5_140fbc4e0 status=cleaned name=CTurret::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTurret_vfunc_5_140fbc4e0()
{
    return g_StaticTable_14172C3F0;
}

// @decomp va=0x140fbc4f0 symbol=CTurret_vfunc_6_140fbc4f0 status=cleaned name=CTurret::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTurret_vfunc_6_140fbc4f0()
{
    return g_StaticTable_1427D1040;
}

// @decomp va=0x140fbe050 symbol=CVortexSphere_vfunc_3_140fbe050 status=cleaned name=CVortexSphere::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CVortexSphere_vfunc_3_140fbe050()
{
    return g_StaticTable_165E4B738;
}

// @decomp va=0x140fbe8d0 symbol=CEntityFactory_vfunc_3_140fbe8d0 status=cleaned name=CEntityFactory::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CEntityFactory_vfunc_3_140fbe8d0()
{
    return g_StaticTable_14172C830;
}

// @decomp va=0x140fc1d30 symbol=CVortexSphere_vfunc_6_140fc1d30 status=cleaned name=CVortexSphere::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CVortexSphere_vfunc_6_140fc1d30()
{
    return g_StaticTable_1427D12C0;
}

// @decomp va=0x140fc3280 symbol=CEntityFactory_vfunc_3_140fc3280 status=cleaned name=CEntityFactory::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CEntityFactory_vfunc_3_140fc3280()
{
    return g_StaticTable_14172C730;
}

// @decomp va=0x140fc3720 symbol=CCrossbowBolt_vfunc_6_140fc3720 status=cleaned name=CCrossbowBolt::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CCrossbowBolt_vfunc_6_140fc3720()
{
    return g_StaticTable_1427D1240;
}

// @decomp va=0x140fc39e0 symbol=CCrossbowBolt_vfunc_3_140fc39e0 status=cleaned name=CCrossbowBolt::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CCrossbowBolt_vfunc_3_140fc39e0()
{
    return g_StaticTable_165E580C8;
}

// @decomp va=0x140fc6070 symbol=CMissile_vfunc_3_140fc6070 status=cleaned name=CMissile::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CMissile_vfunc_3_140fc6070()
{
    return g_StaticTable_165E4A638;
}

// @decomp va=0x140fc6400 symbol=CMissile_vfunc_6_140fc6400 status=cleaned name=CMissile::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CMissile_vfunc_6_140fc6400()
{
    return g_StaticTable_1427D13C0;
}

// @decomp va=0x140fc7a70 symbol=CMissile_vfunc_5_140fc7a70 status=cleaned name=CMissile::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CMissile_vfunc_5_140fc7a70()
{
    return g_StaticTable_14172C6F0;
}

// @decomp va=0x140fccdf0 symbol=CZiplineEnd_vfunc_3_140fccdf0 status=cleaned name=CZiplineEnd::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CZiplineEnd_vfunc_3_140fccdf0()
{
    return g_StaticTable_165E4A528;
}

// @decomp va=0x140fcce00 symbol=CZipline_vfunc_3_140fcce00 status=cleaned name=CZipline::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CZipline_vfunc_3_140fcce00()
{
    return g_StaticTable_165E4B810;
}

// @decomp va=0x140fceaf0 symbol=CZipline_vfunc_6_140fceaf0 status=cleaned name=CZipline::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CZipline_vfunc_6_140fceaf0()
{
    return g_StaticTable_1427D10C0;
}

// @decomp va=0x140fcfb10 symbol=CZiplineEnd_vfunc_5_140fcfb10 status=cleaned name=CZiplineEnd::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CZiplineEnd_vfunc_5_140fcfb10()
{
    return g_StaticTable_14172C870;
}

// @decomp va=0x140fcfb20 symbol=CZipline_vfunc_5_140fcfb20 status=cleaned name=CZipline::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CZipline_vfunc_5_140fcfb20()
{
    return g_StaticTable_14172C4B0;
}

// @decomp va=0x140fdf130 symbol=CEntityFactory_vfunc_2_140fdf130 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_140fdf130()
{
    return 0x1160u;
}

// @decomp va=0x140fdf470 symbol=CEntityFactory_vfunc_2_140fdf470 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_140fdf470()
{
    return 0x2510u;
}

// @decomp va=0x140fdf600 symbol=CEntityFactory_vfunc_2_140fdf600 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_140fdf600()
{
    return 0x59c0u;
}

// @decomp va=0x140fdf9c0 symbol=CEntityFactory_vfunc_2_140fdf9c0 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_140fdf9c0()
{
    return 0x1240u;
}

// @decomp va=0x140fdfa90 symbol=CEntityFactory_vfunc_2_140fdfa90 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_140fdfa90()
{
    return 0x1220u;
}

// @decomp va=0x140feb440 symbol=CWeaponX_vfunc_3_140feb440 status=cleaned name=CWeaponX::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWeaponX_vfunc_3_140feb440()
{
    return g_StaticTable_165E580F8;
}

// @decomp va=0x140feb4f0 symbol=CWeaponX_vfunc_5_140feb4f0 status=cleaned name=CWeaponX::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWeaponX_vfunc_5_140feb4f0()
{
    return g_StaticTable_14172C8F0;
}

// @decomp va=0x140fef900 symbol=CWeaponX_NetworkVar_m_playerData_vfunc_2_140fef900 status=cleaned name=CWeaponX::NetworkVar_m_playerData::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWeaponX_NetworkVar_m_playerData_vfunc_2_140fef900()
{
    return g_StaticTable_14172CD70;
}

// @decomp va=0x140ff22b0 symbol=CWeaponX_vfunc_6_140ff22b0 status=cleaned name=CWeaponX::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWeaponX_vfunc_6_140ff22b0()
{
    return g_StaticTable_1427D4840;
}

// @decomp va=0x141020c50 symbol=CEntityFactory_vfunc_2_141020c50 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_141020c50()
{
    return 0x2a80u;
}

// @decomp va=0x14102ccf0 symbol=CNPC_Marvin_vfunc_5_14102ccf0 status=cleaned name=CNPC_Marvin::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_Marvin_vfunc_5_14102ccf0()
{
    return g_StaticTable_14172CDB0;
}

// @decomp va=0x14102cea0 symbol=CEntityFactory_vfunc_2_14102cea0 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_14102cea0()
{
    return 0x6a50u;
}

// @decomp va=0x14102d130 symbol=CNPC_Soldier_vfunc_5_14102d130 status=cleaned name=CNPC_Soldier::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_Soldier_vfunc_5_14102d130()
{
    return g_StaticTable_14172CE30;
}

// @decomp va=0x14102d3f0 symbol=CNPC_Pilot_vfunc_5_14102d3f0 status=cleaned name=CNPC_Pilot::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_Pilot_vfunc_5_14102d3f0()
{
    return g_StaticTable_14172CDF0;
}

// @decomp va=0x14102d770 symbol=CNPC_Titan_vfunc_350_14102d770 status=cleaned name=CNPC_Titan::vfunc_350 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_Titan_vfunc_350_14102d770(u8* self)
{
    return self + 0x6ae8;
}

// @decomp va=0x14102d780 symbol=CNPC_Titan_vfunc_346_14102d780 status=cleaned name=CNPC_Titan::vfunc_346 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_Titan_vfunc_346_14102d780(u8* self, f32 val)
{
    *(f32*)(self + 0x6a90) = val;
}

// @decomp va=0x14102d790 symbol=CNPC_Titan_vfunc_347_14102d790 status=cleaned name=CNPC_Titan::vfunc_347 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CNPC_Titan_vfunc_347_14102d790(u8* self)
{
    return *(f32*)(self + 0x6a90);
}

// @decomp va=0x14102d7e0 symbol=CombatLeaf_14102d7e0 status=cleaned name=sub_14102d7e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_14102d7e0(u8* self)
{
    return *(u8*)(self + 0x6b69);
}

// @decomp va=0x141031a20 symbol=CNPC_Titan_vfunc_6_141031a20 status=cleaned name=CNPC_Titan::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_Titan_vfunc_6_141031a20()
{
    return g_StaticTable_1427D6810;
}

// @decomp va=0x1410320a0 symbol=CNPC_Titan_vfunc_3_1410320a0 status=cleaned name=CNPC_Titan::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_Titan_vfunc_3_1410320a0()
{
    return g_StaticTable_165E581D8;
}

// @decomp va=0x1410327a0 symbol=CTitanSoul_vfunc_6_1410327a0 status=cleaned name=CTitanSoul::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTitanSoul_vfunc_6_1410327a0()
{
    return g_StaticTable_1427D6790;
}

// @decomp va=0x141034d80 symbol=CTitanSoul_vfunc_3_141034d80 status=cleaned name=CTitanSoul::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTitanSoul_vfunc_3_141034d80()
{
    return g_StaticTable_165E58180;
}

// @decomp va=0x1410363f0 symbol=CTitanSoul_vfunc_5_1410363f0 status=cleaned name=CTitanSoul::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTitanSoul_vfunc_5_1410363f0()
{
    return g_StaticTable_14172CEF0;
}

// @decomp va=0x141036400 symbol=CEntityFactory_vfunc_3_141036400 status=cleaned name=CEntityFactory::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CEntityFactory_vfunc_3_141036400()
{
    return g_StaticTable_14172CE70;
}

// @decomp va=0x141036560 symbol=CEntityFactory_vfunc_2_141036560 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_141036560()
{
    return 0x6b70u;
}

// @decomp va=0x1410382b0 symbol=CNPC_SentryTurret_vfunc_5_1410382b0 status=cleaned name=CNPC_SentryTurret::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_SentryTurret_vfunc_5_1410382b0()
{
    return g_StaticTable_14172CF30;
}

// @decomp va=0x141038c00 symbol=CNPC_SentryTurret_vfunc_3_141038c00 status=cleaned name=CNPC_SentryTurret::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_SentryTurret_vfunc_3_141038c00()
{
    return g_StaticTable_165E58220;
}

// @decomp va=0x1410390b0 symbol=CNPC_SentryTurret_vfunc_6_1410390b0 status=cleaned name=CNPC_SentryTurret::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CNPC_SentryTurret_vfunc_6_1410390b0()
{
    return g_StaticTable_1427D6DE0;
}

// @decomp va=0x14103ce10 symbol=CombatLeaf_14103ce10 status=cleaned name=sub_14103ce10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatLeaf_14103ce10(u8* self)
{
    return *(u32*)(self + 0x6654);
}

// @decomp va=0x14103d060 symbol=CEntityFactory_vfunc_2_14103d060 status=cleaned name=CEntityFactory::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CEntityFactory_vfunc_2_14103d060()
{
    return 0x6730u;
}

// === AUTO-APPENDED SMALL LEAVES & THUNKS ===

extern "C" bool TitanCheck_10314b0_1410314B0(void* self);
extern "C" f32 g_flTable_a6ebe0_142346BF8[];
extern "C" struct GlobalObj_a242f0 g_MenuObj_a242f0;
extern "C" u8 BaseCheck_7d22c0_1407D22C0(void* self);
extern "C" u8 g_bTableUsed_a6ebe0_142346C3C;
extern "C" u8* g_pCvar_102f6d0;
extern "C" void EvalPos_9e5330_1409E5330(void* self, void* out);
extern "C" void EvalPos_fabbe0_140FABBE0(void* self, void* out);
extern "C" void OpDefV2_aac9c0_140AAC9C0(u8* a1, void* a2);
extern "C" void PanelKeyBase_4a7930_1404A7930(void* self, s32 key);
extern "C" void PhysCall_a9ed20_140A9ED20(void* p, u32 a, u32 b);
extern "C" void ScriptWarn_a504f0_1408DDB70(const char* msg);
extern "C" void SetCPPos_aaee10_140AAEE10(void* pSys, s32 cp, void* pVec);
extern "C" void SubCall_5eecd0(u8* sub);
extern "C" void SubCall_5eed60(void* sub);
extern "C" void SubCall_5eede0(void* sub);
extern "C" void Tail00_140A44520(void* a1, s32 a2, s32 a3);
extern "C" void Tail01_140A502B0(void* a1, void* a2, bool a3, bool a4);
extern "C" void Tail10_140A502B0(void* a1, void* a2, bool a3, bool a4);
extern "C" void Tail11_140A502B0(void* a1, void* a2, bool a3, bool a4);
extern "C" void TailArg2B_140A43B60(void* a1, bool a2);
extern "C" void TailArg2_140A04D40(void* a1, s32 a2);
extern "C" void TailArg2_140A43B60(void* a1, s32 a2);
extern "C" void TailArg2_140BCF0E0(void* a1, s32 a2);
extern "C" void TailArg2_140FC8890(void* a1, s32 a2);
extern "C" void TailArg2_14103CE20(void* a1, s32 a2);
extern "C" void TailArg3B_140A52720(void* a1, void* a2, bool a3);
extern "C" void TailArg3B_140A52720(void* a1, void* a2, bool a3);
extern "C" void TailDeref_140A81410(void* a1, void* a2);
extern "C" void TailF2_141019540(void* a1, f32 a2, f32 a3);
extern "C" void TailOr_1409CBDA0(u8* self);
extern "C" void TailOr_1409CEAB0(u8* self);
extern "C" void TailTarget_140A00110(void* a1, void* a2, void* a3, void* a4);
extern "C" void TailTarget_1405F8AC0(void* a1, void* a2, void* a3, void* a4);
extern "C" void TailTarget_140A4D620(void* a1, void* a2, void* a3, void* a4);
extern "C" void TailTarget_140A5A6A0(void* a1, void* a2, void* a3, void* a4);
extern "C" void TailTarget_140A85290(void* a1, void* a2, void* a3, void* a4);
extern "C" void TailTarget_140FFBD80(void* a1, void* a2, void* a3, void* a4);
extern "C" void TailTarget_140B4D550(void* a1, void* a2, void* a3, void* a4);
extern "C" void TailTarget_140CD82E0(void* a1, void* a2, void* a3, void* a4);
extern "C" void ThunkTarget_1406207F0(u8* self, void* a2, void* a3, void* a4);
extern "C" void ThunkTarget_1407EFF80(u8* self, void* a2, void* a3, void* a4);
extern "C" void ThunkTarget_140B73520(u8* self, void* a2, void* a3, void* a4);
extern "C" void ThunkTarget_141020D30(u8* self, void* a2, void* a3, void* a4);
extern "C" void* g_pViewport_a6cdb0_1693EF480;
extern "C" void*** g_pMdlInfo_a3d4e0;
struct GlobalObj_a242f0 { void** vtbl; };

// @decomp va=0x1409cbd80 symbol=CombatSmall_1409cbd80 status=cleaned name=C_WindowHint::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_1409cbd80(u8* self)
{
    *(u32*)(self + 0x98) |= 0x20000u;
    *(u32*)(self + 0x58) |= 0x40000u;
    TailOr_1409CBDA0(self);
}

// @decomp va=0x1409cea90 symbol=CombatSmall_1409cea90 status=cleaned name=C_WallrunCurve::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_1409cea90(u8* self)
{
    *(u32*)(self + 0x98) |= 0x20000u;
    *(u32*)(self + 0x58) |= 0x40000u;
    TailOr_1409CEAB0(self);
}

// @decomp va=0x1409cfa10 symbol=CombatSmall_1409cfa10 status=cleaned name=sub_1409cfa10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_1409cfa10(u8* self) { if (*(s32*)(self + 0xa0c) != 1) *(s32*)(self + 0xa0c) = 1; }

// @decomp va=0x1409dfad0 symbol=CombatSmall_1409dfad0 status=cleaned name=sub_1409dfad0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_1409dfad0(u8* self, f32 a, f32 b) { *(f32*)(self + 0x2850) = a; *(f32*)(self + 0x2854) = b; }

// @decomp va=0x1409e4cf0 symbol=CombatSmall_1409e4cf0 status=cleaned name=shared_vfunc_9e4cf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatSmall_1409e4cf0(void* self, void* out) { EvalPos_9e5330_1409E5330(self, out); return out; }

// @decomp va=0x1409e5660 symbol=CombatSmall_1409e5660 status=cleaned name=sub_1409e5660 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_1409e5660(u8* self) { if (!self[0x2490]) return 0; return *(s32*)(self + 0x16d8); }

// @decomp va=0x1409e7180 symbol=CombatSmall_1409e7180 status=cleaned name=C_FakeProjectileTrail::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_1409e7180(u8* self, void* a2, void* a3, void* a4)
{
    ThunkTarget_1406207F0(self - 0x20, a2, a3, a4);
}

// @decomp va=0x1409ee1f0 symbol=CombatSmall_1409ee1f0 status=cleaned name=C_ScriptTraceVolume::vfunc_80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_1409ee1f0(u8* self, void* a2, void* a3, void* a4)
{
    ThunkTarget_1407EFF80(self + 0x458, a2, a3, a4);
}

// @decomp va=0x1409f9ca0 symbol=CombatSmall_1409f9ca0 status=cleaned name=C_Turret::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatSmall_1409f9ca0(void* self) { return BaseCheck_7d22c0_1407D22C0(self) != 0; }

// @decomp va=0x140a00400 symbol=CombatSmall_140a00400 status=cleaned name=sub_140a00400 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a00400(void* a1, void* a2, void* a3, void* a4)
{
    TailTarget_140A00110(a1, a2, a3, a4);
}

// @decomp va=0x140a04b00 symbol=CombatSmall_140a04b00 status=cleaned name=C_Missile::vfunc_94 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a04b00(void* a1, void* a2, void* a3, void* a4)
{
    TailTarget_1405F8AC0(a1, a2, a3, a4);
}

// @decomp va=0x140a04f50 symbol=CombatSmall_140a04f50 status=cleaned name=sub_140a04f50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a04f50(void* a1)
{
    TailArg2_140A04D40(a1, 0);
}

// @decomp va=0x140a0eb40 symbol=CombatSmall_140a0eb40 status=cleaned name=sub_140a0eb40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatSmall_140a0eb40(u8* self) { if (self[0xd54]) return true; return *(s32*)(self + 0xa0c) == 1; }

// @decomp va=0x140a24600 symbol=CombatSmall_140a24600 status=cleaned name=ScriptMenu::vfunc_129 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a24600(void* self, s32 key) { if (key != 0x46) PanelKeyBase_4a7930_1404A7930(self, key); }

// @decomp va=0x140a393c0 symbol=ClientWeapon_GetViewmodelScript_140A393C0 status=cleaned name=GetWeaponViewmodel_Script subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClientWeapon_GetViewmodelScript_140A393C0(void* weapon)
{
    return ClientWeapon_GetOwnerViewModel_140A39320(static_cast<u8*>(weapon));
}

// @decomp va=0x140a43e20 symbol=CombatSmall_140a43e20 status=cleaned name=sub_140a43e20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a43e20(void* a1)
{
    TailArg2_140A43B60(a1, 0);
}

// @decomp va=0x140a43e30 symbol=CombatSmall_140a43e30 status=cleaned name=sub_140a43e30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a43e30(void* a1)
{
    TailArg2B_140A43B60(a1, true);
}

// @decomp va=0x140a43e40 symbol=CombatSmall_140a43e40 status=cleaned name=sub_140a43e40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatSmall_140a43e40(u8* self) { if (*(s32*)(self + 0x166c) <= 0) return false; return *(s32*)(self + 0x1670) >= 1; }

// @decomp va=0x140a447b0 symbol=CombatSmall_140a447b0 status=cleaned name=sub_140a447b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a447b0(void* a1)
{
    Tail00_140A44520(a1, 0, 0);
}

// @decomp va=0x140a4d740 symbol=CombatSmall_140a4d740 status=cleaned name=sub_140a4d740 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a4d740(void* a1, void* a2, void* a3, void* a4)
{
    TailTarget_140A4D620(a1, a2, a3, a4);
}

// @decomp va=0x140a501c0 symbol=CombatSmall_140a501c0 status=cleaned name=sub_140a501c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_140a501c0(u8* self) { s32 v = *(s32*)(self + 0x1b58); return v <= 0 ? 0 : v; }

// @decomp va=0x140a50480 symbol=CombatSmall_140a50480 status=cleaned name=sub_140a50480 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a50480(void* a1, void* a2)
{
    Tail11_140A502B0(a1, a2, true, true);
}

// @decomp va=0x140a50490 symbol=CombatSmall_140a50490 status=cleaned name=sub_140a50490 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a50490(void* a1, void* a2)
{
    Tail01_140A502B0(a1, a2, false, true);
}

// @decomp va=0x140a504a0 symbol=CombatSmall_140a504a0 status=cleaned name=sub_140a504a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a504a0(void* a1, void* a2)
{
    Tail10_140A502B0(a1, a2, true, false);
}

// @decomp va=0x140a504f0 symbol=CombatSmall_140a504f0 status=cleaned name=sub_140a504f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a504f0(u8* self, s32 n) { if (n < 0) { ScriptWarn_a504f0_1408DDB70("Cannot set lifetime shots to a number less than 0."); return; } *(s32*)(self + 0x133c) = n; }

// @decomp va=0x140a50c20 symbol=CombatSmall_140a50c20 status=cleaned name=sub_140a50c20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a50c20(u8* self) { *(u32*)(self + 0x1690) = *(u32*)(self + 0x1bd8); }

// @decomp va=0x140a50e30 symbol=CombatSmall_140a50e30 status=cleaned name=sub_140a50e30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CombatSmall_140a50e30(u8* self) { u8* p = *(u8**)(self + 0x16b8); return p + *(u16*)(p + 0x25a) + 0x6e4; }

// @decomp va=0x140a52c70 symbol=CombatSmall_140a52c70 status=cleaned name=sub_140a52c70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a52c70(void* a1, void* a2)
{
    TailArg3B_140A52720(a1, a2, true);
}

// @decomp va=0x140a52c80 symbol=CombatSmall_140a52c80 status=cleaned name=sub_140a52c80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a52c80(void* a1, void* a2)
{
    TailArg3B_140A52720(a1, a2, false);
}

// @decomp va=0x140a5a680 symbol=CombatSmall_140a5a680 status=cleaned name=sub_140a5a680 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a5a680(u8* self) { if (*(f32*)(self + 0x1ba0) > 0.0f) *(f32*)(self + 0x1658) = -2.0f; }

// @decomp va=0x140a5a9e0 symbol=CombatSmall_140a5a9e0 status=cleaned name=sub_140a5a9e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a5a9e0(void* a1, void* a2, void* a3, void* a4)
{
    TailTarget_140A5A6A0(a1, a2, a3, a4);
}

// @decomp va=0x140a5ae40 symbol=CombatSmall_140a5ae40 status=cleaned name=sub_140a5ae40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatSmall_140a5ae40(u8* self) { return *(s32*)(self + 0x1b58) > 0; }

// @decomp va=0x140a5b430 symbol=CombatSmall_140a5b430 status=cleaned name=sub_140a5b430 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a5b430(u8* self) { ++*(s32*)(self + 0x134c); }

// @decomp va=0x140a6cdb0 symbol=CombatSmall_140a6cdb0 status=cleaned name=CBaseViewport::vfunc_277 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a6cdb0(u8* self) { g_pViewport_a6cdb0_1693EF480 = self ? (self + 0x2d0) : nullptr; }

// @decomp va=0x140a6cf40 symbol=CombatSmall_140a6cf40 status=cleaned name=FullscreenViewport::vfunc_271 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatSmall_140a6cf40(u8* self) { return *(void**)(self + 0x350) == nullptr; }

// @decomp va=0x140a6ebe0 symbol=CombatSmall_140a6ebe0 status=cleaned name=sub_140a6ebe0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CombatSmall_140a6ebe0(void* self, s32 idx) { g_bTableUsed_a6ebe0_142346C3C = 1; return g_flTable_a6ebe0_142346BF8[idx]; }

// @decomp va=0x140a85220 symbol=CombatSmall_140a85220 status=cleaned name=sub_140a85220 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a85220(u8* self) { PhysCall_a9ed20_140A9ED20(*(void**)self, *(u32*)(self + 8), *(u32*)(self + 0xc)); }

// @decomp va=0x140a87020 symbol=CombatSmall_140a87020 status=cleaned name=sub_140a87020 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a87020(void** self, void* a2)
{
    TailDeref_140A81410(*self, a2);
}

// @decomp va=0x140a872a0 symbol=CombatSmall_140a872a0 status=cleaned name=sub_140a872a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140a872a0(void* a1, void* a2, void* a3, void* a4)
{
    TailTarget_140A85290(a1, a2, a3, a4);
}

// @decomp va=0x140aa8ad0 symbol=CombatSmall_140aa8ad0 status=cleaned name=shared_vfunc_aa8ad0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatSmall_140aa8ad0(void* a1, void* a2, void* a3, u32* pOut) { *pOut = 0; return 0; }

// @decomp va=0x140aaa0f0 symbol=CombatSmall_140aaa0f0 status=cleaned name=C_OP_WorldTraceConstraint::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatSmall_140aaa0f0(u8* self) { return *(s32*)(self + 0x70) == 0 ? 0x20u : 0u; }

// @decomp va=0x140aac400 symbol=CombatSmall_140aac400 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140aac400(void* self, u8* pObj, void* a3) { OpDefV2_aac9c0_140AAC9C0(pObj + 0x70, a3); }

// @decomp va=0x140aaf7d0 symbol=CombatSmall_140aaf7d0 status=cleaned name=shared_vfunc_aaf7d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140aaf7d0(void* a1, void* a2, u32* pOut) { *pOut = 0; }

// @decomp va=0x140ab3db0 symbol=CombatSmall_140ab3db0 status=cleaned name=C_INIT_PositionPlaceOnGround::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatSmall_140ab3db0(u8* self) { return !self[0x10a] ? 7u : 0x200007u; }

// @decomp va=0x140ab4080 symbol=CombatSmall_140ab4080 status=cleaned name=C_INIT_VelocityRandom::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 CombatSmall_140ab4080(u8* self) { return self[0x9c] ? (1ULL << *(s32*)(self + 0x78)) : 0ULL; }

// @decomp va=0x140ab5080 symbol=CombatSmall_140ab5080 status=cleaned name=C_INIT_RandomScalar::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_140ab5080(u8* self)
{
    return 1 << *(s32*)(self + 0x84);
}

// @decomp va=0x140ab5130 symbol=CombatSmall_140ab5130 status=cleaned name=C_INIT_RandomVector::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_140ab5130(u8* self)
{
    return 1 << *(s32*)(self + 0x90);
}

// @decomp va=0x140ab5260 symbol=CombatSmall_140ab5260 status=cleaned name=shared_vfunc_ab5260 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_140ab5260(u8* self)
{
    return 1 << *(s32*)(self + 0x80);
}

// @decomp va=0x140ab5c40 symbol=CombatSmall_140ab5c40 status=cleaned name=C_INIT_RandomColor::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_140ab5c40(u8* self)
{
    return 1 << *(s32*)(self + 0xa4);
}

// @decomp va=0x140ab7d40 symbol=CombatSmall_140ab7d40 status=cleaned name=shared_vfunc_ab7d40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_140ab7d40(u8* self)
{
    return 1 << *(s32*)(self + 0x78);
}

// @decomp va=0x140ab8d40 symbol=CombatSmall_140ab8d40 status=cleaned name=shared_vfunc_ab8d40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_140ab8d40(u8* self)
{
    return 1 << *(s32*)(self + 0x7c);
}

// @decomp va=0x140ab9170 symbol=CombatSmall_140ab9170 status=cleaned name=C_INIT_NormalAlignToCP::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140ab9170(u8* self) { s32 v = *(s32*)(self + 0x78); if (v > 0x3f) v = 0x3f; *(s32*)(self + 0x78) = v > 0 ? v : 0; }

// @decomp va=0x140abc420 symbol=CombatSmall_140abc420 status=cleaned name=C_INIT_RemapWorldCPtoScreen::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140abc420(u8* self, u8* pSys) { if (*(s32*)(self + 0x78) == *(s32*)(self + 0x7c)) *(s32*)(self + 0x7c) = -1; pSys[0x3d8] |= 0x10; }

// @decomp va=0x140abc600 symbol=CombatSmall_140abc600 status=cleaned name=C_INIT_SetCPPosition::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140abc600(u8* self, void* pSys) { s32 cp = *(s32*)(self + 0x78); if (cp >= 0) SetCPPos_aaee10_140AAEE10(pSys, cp, self + 0x7c); }

// @decomp va=0x140abc630 symbol=CombatSmall_140abc630 status=cleaned name=C_INIT_ChaoticAttractor::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140abc630(void* a1, void* a2, u8* pOut) { *(u64*)pOut = 0; *(u32*)(pOut + 8) = 0; }

// @decomp va=0x140abe710 symbol=CombatSmall_140abe710 status=cleaned name=C_INIT_CreateFromPlaneCache::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatSmall_140abe710(u8* self) { return self[0x91] ? 0x200007u : 7u; }

// @decomp va=0x140abfa00 symbol=CombatSmall_140abfa00 status=cleaned name=ctype::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatSmall_140abfa00(void* self, u8 c) { return c; }

// @decomp va=0x140f85da0 symbol=CombatSmall_140f85da0 status=cleaned name=sub_140f85da0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 CombatSmall_140f85da0(u64 n) { return (n + 0x11) & ~3ULL; }

// @decomp va=0x140fa6c20 symbol=CombatSmall_140fa6c20 status=cleaned name=CMissile::vfunc_314 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_140fa6c20(u8* self) { return *(s32*)(self + 0x488) - 0x14; }

// @decomp va=0x140fab670 symbol=CombatSmall_140fab670 status=cleaned name=CBaseGrenade::vfunc_311 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatSmall_140fab670(void* self, void* out) { EvalPos_fabbe0_140FABBE0(self, out); return out; }

// @decomp va=0x140faef60 symbol=CombatSmall_140faef60 status=cleaned name=sub_140faef60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140faef60(void* a1)
{
    TailArg2_140BCF0E0(a1, 0);
}

// @decomp va=0x140fb1a80 symbol=CombatSmall_140fb1a80 status=cleaned name=CScriptTraceVolume::vfunc_15 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140fb1a80(u8* self, void* a2, void* a3, void* a4)
{
    ThunkTarget_140B73520(self + 0x328, a2, a3, a4);
}

// @decomp va=0x140fb3580 symbol=CombatSmall_140fb3580 status=cleaned name=sub_140fb3580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8** CombatSmall_140fb3580(u8** self, u8** out, u8* entry) { *out = *self + *(u32*)(entry + 0x1c); return out; }

// @decomp va=0x140fc8db0 symbol=CombatSmall_140fc8db0 status=cleaned name=sub_140fc8db0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140fc8db0(void* a1)
{
    TailArg2_140FC8890(a1, 0);
}

// @decomp va=0x140fe01d0 symbol=CombatSmall_140fe01d0 status=cleaned name=CUtlVectorDataOps::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CombatSmall_140fe01d0(void* self, u8** pp) { return *(u64*)(*pp + 0xe0) == 0; }

// @decomp va=0x140fe01e0 symbol=CombatSmall_140fe01e0 status=cleaned name=CUtlVectorDataOps::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140fe01e0(void* self, u8** pp) { *(u64*)(*pp + 0xe0) = 0; }

// @decomp va=0x140feb430 symbol=CombatSmall_140feb430 status=cleaned name=CWeaponXList::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140feb430(u8* self, void* a2, void* a3, void* a4)
{
    ThunkTarget_141020D30(self + 0x18, a2, a3, a4);
}

// @decomp va=0x140ffbd70 symbol=CombatSmall_140ffbd70 status=cleaned name=CWeaponX::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_140ffbd70(void* a1, void* a2, void* a3, void* a4)
{
    TailTarget_140FFBD80(a1, a2, a3, a4);
}

// @decomp va=0x141017c70 symbol=CombatSmall_141017c70 status=cleaned name=CWeaponX::vfunc_300 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_141017c70(void* a1, void* a2, void* a3, void* a4)
{
    TailTarget_140B4D550(a1, a2, a3, a4);
}

// @decomp va=0x1410204a0 symbol=CombatSmall_1410204a0 status=cleaned name=sub_1410204a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_1410204a0(void* a1, void* a2, void* a3, void* a4)
{
    TailTarget_140CD82E0(a1, a2, a3, a4);
}

// @decomp va=0x141020640 symbol=CombatSmall_141020640 status=cleaned name=sub_141020640 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_141020640(void* a1, f32 a2)
{
    TailF2_141019540(a1, a2, a2);
}

// @decomp va=0x14102e060 symbol=CombatSmall_14102e060 status=cleaned name=sub_14102e060 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CombatSmall_14102e060(void* self) { return TitanCheck_10314b0_1410314B0(self) ? 0x65 : 0; }

// @decomp va=0x141032090 symbol=CombatSmall_141032090 status=cleaned name=sub_141032090 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CombatSmall_141032090(void* self, u8* a2, void* a3) { return a2[0x6b68] ? a3 : nullptr; }

// @decomp va=0x14103c900 symbol=CombatSmall_14103c900 status=cleaned name=sub_14103c900 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSmall_14103c900(void* a1)
{
    TailArg2_14103CE20(a1, 3);
}

// ============================================================================
// Batch 7A: Small Combat Leaf Utilities, Virtual Base Thunks & Predicates
// ============================================================================

#include <intrin.h>

struct VtblPad16_B7
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
};

struct IPartInitTarget_B7
{
    virtual void v0() = 0; virtual void v1() = 0;
    virtual void Init(void* pSelf, void* pData, u32 count) = 0; // +0x10
};

struct IPartRender_B7
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void RenderScaled(void* a2, u32 a3, u32 a4) = 0; // +0x120
};

struct IPhysObj44_B7
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void VFunc41() = 0; // +0x148
};

struct IVortexBase_B7
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0;
    virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0; virtual void v3b() = 0;
    virtual void v3c() = 0; virtual void v3d() = 0; virtual void v3e() = 0; virtual void v3f() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v4a() = 0; virtual void v4b() = 0;
    virtual void v4c() = 0; virtual void v4d() = 0; virtual void v4e() = 0; virtual void v4f() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v5a() = 0; virtual void v5b() = 0;
    virtual void v5c() = 0; virtual void v5d() = 0; virtual void v5e() = 0; virtual void v5f() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v6a() = 0; virtual void v6b() = 0;
    virtual void v6c() = 0; virtual void v6d() = 0; virtual void v6e() = 0; virtual void v6f() = 0;
    virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void OnTick(f32 t) = 0; // +0x3a0 (slot 116)
};

#define V16_B7(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IEnginePred_B7
{
    V16_B7(e0_) V16_B7(e1_) V16_B7(e2_) V16_B7(e3_)
    V16_B7(e4_) V16_B7(e5_) V16_B7(e6_) V16_B7(e7_)
    V16_B7(e8_) V16_B7(e9_) V16_B7(ea_) V16_B7(eb_)
    V16_B7(ec_) V16_B7(ed_) V16_B7(ee_)
    virtual void ef_0() = 0; virtual void ef_1() = 0; virtual void ef_2() = 0; virtual void ef_3() = 0;
    virtual void ef_4() = 0; virtual void ef_5() = 0; virtual void ef_6() = 0; virtual void ef_7() = 0;
    virtual void ef_8() = 0; virtual void ef_9() = 0; virtual void ef_a() = 0; virtual void ef_b() = 0;
    virtual void ef_c() = 0;
    virtual bool IsInPrediction() = 0; // +0x7e8 (slot 253)
};

struct IRenderable_B7
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void va() = 0;
    virtual void* GetModel() = 0; // +0x58 (slot 11)
};

struct Block64_B7
{
    u64 q[8];
};

struct GlobalTime_B7
{
    u8  pad_00[0x10];
    f32 m_flTime10;
    u8  pad_14[0x14];
    f32 m_flCurTime;
    u8  pad_2c[0x10];
    s32 m_nGameMode; // +0x3c
    u8  pad_40[0x28];
    f32 m_flVal68;   // +0x68
    s32 m_nVal6c;    // +0x6c
};

struct ClEntEntry_B7
{
    u8* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad;
    u64 m_qPad1;
    u64 m_qPad2;
};

extern "C" GlobalTime_B7* g_pTime_B7_14171F448;
extern "C" GlobalTime_B7* g_pTimeSv_B7;
extern "C" GlobalTime_B7* g_pConVar_B7;
extern "C" IEnginePred_B7* g_pPred_B7_14D415040;
extern "C" ClEntEntry_B7 g_ClEntList_B7[];
extern "C" u8 g_bPredFlag1_B7;
extern "C" u8 g_bPredFlag2_B7;
extern "C" void* g_pPredObj_B7_14D4138E0;
extern "C" const char g_szNullEntWarn_B7[];
extern "C" void Phys_SetPos_B7(void* body, void* a2, void* a3, void* a4, void* a5, u8 flag);
extern "C" void Phys_Simple_B7_140A88CF0(void* body);
extern "C" void Vortex_AltThink_B7(void* ent);
extern "C" void ScriptWarn_B7_1408DDB70(const char* fmt, ...);
extern "C" void Titan_BaseNotify_B7(void* self, void* a2, void* a3);
extern "C" s32 StrCmp_B7(const char* a, const char* b);
extern "C" void ClEnt_Release_B7(void* ent);
extern "C" bool Weapon_IsAltCharging_Cl_B7(void* wpn);
extern "C" bool Weapon_IsAltCharging_Sv_B7(void* wpn);
extern "C" void Weapon_StopCharge_Cl_B7(void* wpn, bool a2, bool a3);
extern "C" void Weapon_StopCharge_Sv_B7(void* wpn, bool a2, bool a3);
extern "C" bool Weapon_ShouldReset_Sv_B7(void* wpn);
extern "C" bool Weapon_IsPredClient_B7_140A386C0(void* wpn);
extern "C" void ThunkTarget_B7(u8* self);

// --- 49x 9B Virtual Base Adjuster Thunks (441B) ---
template <s32 Adj>
static __forceinline void VBaseAdjThunk_B7(u8* self)
{
    ThunkTarget_B7(self - Adj);
}

// --- Small Clean Functions (7B..79B) ---

// @decomp va=0x140aaedc0 symbol=PartOp_UnpackInitWithFlag_140aaedc0 status=cleaned name=shared_vfunc_aaedc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PartOp_UnpackInitWithFlag_140aaedc0(u8* self, u8* src)
{
    self[0x70] = src[*(u16*)(src + 6)];
    *(Block64_B7*)(self + 8) = *(const Block64_B7*)(src + 0x20);
    IPartInitTarget_B7* target = *(IPartInitTarget_B7**)(self + 0x58);
    target->Init(self, src + *(u16*)(src + 8), *(u16*)(src + 2));
}

// @decomp va=0x140aa8b00 symbol=PartOp_UnpackInit_140aa8b00 status=cleaned name=shared_vfunc_aa8b00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PartOp_UnpackInit_140aa8b00(u8* self, u8* src)
{
    *(Block64_B7*)(self + 8) = *(const Block64_B7*)(src + 0x20);
    IPartInitTarget_B7* target = *(IPartInitTarget_B7**)(self + 0x58);
    target->Init(self, src + *(u16*)(src + 8), *(u16*)(src + 2));
}

// moved to weapon_entity_props.cpp (/fp:precise)

// moved to weapon_entity_props.cpp (/fp:precise)

// @decomp va=0x140a6f130 symbol=CPhysObj_vfunc44_140a6f130 status=cleaned name=C_PhysicsObject::vfunc_44 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPhysObj_vfunc44_140a6f130(IPhysObj44_B7* self)
{
    self->VFunc41();
}

// @decomp va=0x140a6f2d0 symbol=CPhysObj_vfunc39_140a6f2d0 status=cleaned name=C_PhysicsObject::vfunc_39 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPhysObj_vfunc39_140a6f2d0(u8* self)
{
    Phys_Simple_B7_140A88CF0(*(void**)(self + 8));
}

// moved to weapon_entity_props.cpp (/fp:precise)

// @decomp va=0x140a436c0 symbol=Weapon_StartSustainedDischarge_140a436c0 status=cleaned name=sub_140a436c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_StartSustainedDischarge_140a436c0(u8* wpn, f32 frac)
{
    f32 dur = *(f32*)(wpn + 0x1de8);
    if (dur <= 0.0f)
    {
        ScriptWarn_B7_1408DDB70("Weapon does not have a sustained discharge fire mode");
        return;
    }
    if (wpn[0x7fc] == 0)
    {
        ScriptWarn_B7_1408DDB70("Cannot be called on nonpredicted weapons from client script");
        return;
    }
    *(f32*)(wpn + 0x1678) = dur * frac + g_pTime_B7_14171F448->m_flCurTime;
}

// moved to weapon_entity_props.cpp (/fp:precise)

// @decomp va=0x140a43570 symbol=Weapon_GetSustainedElapsed_140a43570 status=cleaned name=sub_140a43570 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Weapon_GetSustainedElapsed_140a43570(const u8* wpn)
{
    if (*(const s32*)(wpn + 0x1344) == 7)
    {
        f32 endTime = *(const f32*)(wpn + 0x1678);
        f32 curTime = g_pTime_B7_14171F448->m_flCurTime;
        if (endTime > curTime)
            return curTime - (endTime - *(const f32*)(wpn + 0x1de8));
    }
    return 0.0f;
}

// moved to weapon_entity_props.cpp (/fp:precise)

// @decomp va=0x140aaedb0 symbol=PartOp_ShouldRun_140aaedb0 status=cleaned name=shared_vfunc_aaedb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool PartOp_ShouldRun_140aaedb0(const u8* self, bool cond)
{
    return !cond || self[0x70] != 0;
}

// moved to weapon_entity_props.cpp (/fp:precise)

// @decomp va=0x140a54ef0 symbol=Weapon_GetPredFloat155c_140a54ef0 status=cleaned name=sub_140a54ef0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Weapon_GetPredFloat155c_140a54ef0(u8* wpn)
{
    if ((!Weapon_IsPredClient_B7_140A386C0(wpn) || !g_pPredObj_B7_14D4138E0) && !g_pPred_B7_14D415040->IsInPrediction())
        ScriptWarn_B7_1408DDB70("Cannot be called from non-predicted client script");
    return *(f32*)(wpn + 0x155c);
}
