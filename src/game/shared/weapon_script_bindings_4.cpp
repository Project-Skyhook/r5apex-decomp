// Additional Squirrel entity script bindings for weapon, projectile, NPC, and combat state queries and mutators.

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"

struct SQSharedState_WSB4
{
    u8 pad_00[0x4428];
    void* m_pErrorContext;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_nErrorFlag;           // +0x4438
};

struct HSquirrelVM_WSB4
{
    u8 pad_00[0x58];
    u8* m_pStackBase;           // +0x58
    SQSharedState_WSB4* m_pSharedState; // +0x60
};

struct CGlobalVars_WSB4
{
    u8 pad_00[0x28];
    f32 m_flCurTime;            // +0x28
};

struct ConVar_WSB4
{
    u8 pad_00[0x6c];
    s32 m_nValue;               // +0x6c
};

extern "C" CGlobalVars_WSB4* g_pGlobals_WSB4;
extern "C" ConVar_WSB4* g_pConVar_WSB4;
extern "C" void* g_pGlobalState_WSB4;

extern "C" void SQ_PushVector_WSB4(HSquirrelVM_WSB4* v, const Vector* pVec);

extern "C" void Ent_Call_i4_WSB4(void* ent, s32 a1, s32 a2, s32 a3, s32 a4);
extern "C" void Ent_Call_s1_f3_WSB4(void* ent, const char* s1, f32 f2, f32 f3, f32 f4);
extern "C" void Ent_Call_s1_i1_v1_WSB4(void* ent, const char* s1, s32 i2, const Vector* v3);
extern "C" void Ent_Call_s3_i1_f1_WSB4(void* ent, const char* s1, const char* s2, const char* s3, s32 i4, f32 f5);
extern "C" void Ent_Call_s1_i1_f1_WSB4(void* ent, const char* s1, s32 i2, f32 f3);
extern "C" void Ent_Call_f5_WSB4(void* ent, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
extern "C" void Ent_Call_f6_WSB4(void* ent, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);
extern "C" void Ent_Call_i1_f3_WSB4(void* ent, s32 i1, f32 f2, f32 f3, f32 f4);
extern "C" void CMissile_SetVelocityThinkEx_Cl_140a07450(void* ent, const Vector* v1, const Vector* v2, f32 f1, f32 f2, f32 f3, f32 f4, const Vector* v3, bool b);
extern "C" void ConfigureMissileVelocity_140FCAF60(void* ent, const Vector* v1, const Vector* v2, f32 f1, f32 f2, f32 f3, f32 f4, const Vector* v3, bool b);
extern "C" void Ent_Call_v2_f7_WSB4(void* ent, const Vector* v1, const Vector* v2, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7);
extern "C" void ResetWeaponSlots_140A55430(void* ent, bool b1, bool b2);
extern "C" void Ent_Call_b2_WSB4_141018470(void* ent, bool b1, bool b2);
extern "C" void Ent_Call_v2_i2_WSB4(void* ent, const Vector* v1, const Vector* v2, s32 i3, s32 i4);
extern "C" void FinishActivity_14100B7C0(void* ent);
extern "C" void Weapon_ClearNetHandles12B0_w3l(void* ent);
extern "C" void Ent_Call_int_WSB4(void* ent, s32 v);
extern "C" s32 Ent_Call_vm_b1_WSB4(void* ent, HSquirrelVM_WSB4* v, bool b);
extern "C" void Ent_Call_f2_WSB4(void* ent, f32 f1, f32 f2);
extern "C" void Ent_Call_i2_WSB4(void* ent, s32 a1, s32 a2);
extern "C" u8 Ent_Call_i2_boolr_WSB4(void* ent, s32 a1, s32 a2);
extern "C" u8 Ent_Call_b1_boolr_WSB4(void* ent, bool b1);
extern "C" u8 Ent_Check_i1_s1_WSB4(void* ent, s32 a1, const char* s);
extern "C" void Ent_Call_i1_b2_WSB4(void* ent, s32 i1, bool b2, bool b3);
extern "C" void Ent_Call_v2_i2_b7_WSB4(void* ent, const Vector* v1, const Vector* v2, s32 i3, s32 i4, bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, bool b7);
extern "C" void Ent_Call_f2_b1_WSB4(void* ent, f32 f1, f32 f2, bool b3);
extern "C" void Ent_Call_s1_b1_WSB4_141010BA0(void* ent, const char* s1, bool b2);
extern "C" void Ent_Call_s1_b1_WSB4_141036010(void* ent, const char* s1, bool b2);
extern "C" void Ent_Call_s1_WSB4(void* ent, const char* s1);
extern "C" void Ent_Call_s2_b1_WSB4(void* ent, const char* s1, const char* s2, bool b3);
extern "C" void Ent_Call_s1_f2_WSB4(void* ent, const char* s1, f32 f2, f32 f3);
extern "C" u8 Ent_Call_v1_boolr_WSB4(void* ent, const Vector* v1);

static __forceinline s32 SQ_ReadInt_WSB4(u8* base, s32 offset)
{
    if (*(u32*)(base + offset) == 0x5000002u)
        return *(s32*)(base + offset + 8);
    return (s32)*(f32*)(base + offset + 8);
}

static __forceinline f32 SQ_ReadFloat_WSB4(u8* base, s32 offset)
{
    if (*(u32*)(base + offset) == 0x5000004u)
        return *(f32*)(base + offset + 8);
    return (f32)*(s32*)(base + offset + 8);
}

static __forceinline const char* SQ_ReadStr_WSB4(u8* base, s32 offset)
{
    return (const char*)(*(u8**)(base + offset + 8) + 0x40);
}

static __forceinline s32 SQ_Finish_WSB4(HSquirrelVM_WSB4* v, s32 retVal)
{
    SQSharedState_WSB4* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag == 0)
        return retVal;
    ScriptNative::PopPendingError(ss->m_pErrorContext, v);
    return -1;
}

// @decomp va=0x140fe07b0 symbol=SQ_WeaponEnt_field_boolr_140fe07b0 status=cleaned name=SQ_WeaponEnt_field_boolr_140fe07b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_140fe07b0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0xe7c));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x140fe2690 symbol=SQ_WeaponEnt_field_boolr_140fe2690 status=cleaned name=SQ_WeaponEnt_field_boolr_140fe2690 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_140fe2690(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x13d6));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141021b50 symbol=SQ_WeaponEnt_field_boolr_141021b50 status=cleaned name=SQ_WeaponEnt_field_boolr_141021b50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141021b50(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x1586));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x1410233d0 symbol=SQ_WeaponEnt_field_boolr_1410233d0 status=cleaned name=SQ_WeaponEnt_field_boolr_1410233d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_1410233d0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x197e));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141023c20 symbol=SQ_WeaponEnt_field_boolr_141023c20 status=cleaned name=SQ_WeaponEnt_field_boolr_141023c20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141023c20(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x1a15));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141023c80 symbol=SQ_WeaponEnt_field_boolr_141023c80 status=cleaned name=SQ_WeaponEnt_field_boolr_141023c80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141023c80(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x1a14));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141023e40 symbol=SQ_WeaponEnt_field_boolr_141023e40 status=cleaned name=SQ_WeaponEnt_field_boolr_141023e40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141023e40(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x2214));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141025f70 symbol=SQ_WeaponEnt_field_boolr_141025f70 status=cleaned name=SQ_WeaponEnt_field_boolr_141025f70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141025f70(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x1338));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141027320 symbol=SQ_WeaponEnt_field_boolr_141027320 status=cleaned name=SQ_WeaponEnt_field_boolr_141027320 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141027320(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x123a));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141028b90 symbol=SQ_WeaponEnt_field_boolr_141028b90 status=cleaned name=SQ_WeaponEnt_field_boolr_141028b90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141028b90(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x1960));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141037a60 symbol=SQ_WeaponEnt_field_boolr_141037a60 status=cleaned name=SQ_WeaponEnt_field_boolr_141037a60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141037a60(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0xb52));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141037ac0 symbol=SQ_WeaponEnt_field_boolr_141037ac0 status=cleaned name=SQ_WeaponEnt_field_boolr_141037ac0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141037ac0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0xb51));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141037bb0 symbol=SQ_WeaponEnt_field_boolr_141037bb0 status=cleaned name=SQ_WeaponEnt_field_boolr_141037bb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_boolr_141037bb0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0xb50));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x140fe04f0 symbol=SQ_WeaponEnt_set_u8_0_140fe04f0 status=cleaned name=SQ_WeaponEnt_set_u8_0_140fe04f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_set_u8_0_140fe04f0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    *((u8*)ent + 0x1050) = 0;
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140fe0550 symbol=SQ_WeaponEnt_set_u8_1_140fe0550 status=cleaned name=SQ_WeaponEnt_set_u8_1_140fe0550 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_set_u8_1_140fe0550(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    *((u8*)ent + 0x1050) = 1;
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140fe3010 symbol=SQ_WeaponEnt_set_bool_140fe3010 status=cleaned name=SQ_WeaponEnt_set_bool_140fe3010 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_set_bool_140fe3010(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    *((u8*)ent + 0x23cd) = (*(s32*)(v->m_pStackBase + 0x18) != 0);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140fe3070 symbol=SQ_WeaponEnt_set_bool_140fe3070 status=cleaned name=SQ_WeaponEnt_set_bool_140fe3070 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_set_bool_140fe3070(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    *((u8*)ent + 0x23cc) = (*(s32*)(v->m_pStackBase + 0x18) != 0);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140fe13e0 symbol=SQ_WeaponEnt_set_int_140fe13e0 status=cleaned name=SQ_WeaponEnt_set_int_140fe13e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_set_int_140fe13e0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    *(s32*)((u8*)ent + 0x24a4) = SQ_ReadInt_WSB4(v->m_pStackBase, 0x10);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140fe21d0 symbol=SQ_WeaponEnt_set_int_140fe21d0 status=cleaned name=SQ_WeaponEnt_set_int_140fe21d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_set_int_140fe21d0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    *(s32*)((u8*)ent + 0x247c) = SQ_ReadInt_WSB4(v->m_pStackBase, 0x10);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140fe06b0 symbol=SQ_WeaponEnt_cmp_eq_i32_140fe06b0 status=cleaned name=SQ_WeaponEnt_cmp_eq_i32_140fe06b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_eq_i32_140fe06b0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *(s32*)((u8*)ent + 0xb1c) == 2);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141024aa0 symbol=SQ_WeaponEnt_cmp_ne_i32_141024aa0 status=cleaned name=SQ_WeaponEnt_cmp_ne_i32_141024aa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_ne_i32_141024aa0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *(s32*)((u8*)ent + 0x1244) != -1);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x1410250d0 symbol=SQ_WeaponEnt_cmp_ge_u8_1410250d0 status=cleaned name=SQ_WeaponEnt_cmp_ge_u8_1410250d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_ge_u8_1410250d0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *((u8*)ent + 0x1240) >= 1);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141026040 symbol=SQ_WeaponEnt_cmp_eq_i32_141026040 status=cleaned name=SQ_WeaponEnt_cmp_eq_i32_141026040 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_eq_i32_141026040(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *(s32*)((u8*)ent + 0x1234) == 0xb);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141027dd0 symbol=SQ_WeaponEnt_cmp_gt_i32_141027dd0 status=cleaned name=SQ_WeaponEnt_cmp_gt_i32_141027dd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_gt_i32_141027dd0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *(s32*)((u8*)ent + 0x1ac8) > 0);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141024200 symbol=SQ_WeaponEnt_cmp_range_i32_141024200 status=cleaned name=SQ_WeaponEnt_cmp_range_i32_141024200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_range_i32_141024200(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, (u32)(*(s32*)((u8*)ent + 0x1234) - 0x13) <= 1u);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141024cc0 symbol=SQ_WeaponEnt_cmp_range_i32_141024cc0 status=cleaned name=SQ_WeaponEnt_cmp_range_i32_141024cc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_range_i32_141024cc0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, (u32)(*(s32*)((u8*)ent + 0x2750) - 4) <= 1u);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141024d30 symbol=SQ_WeaponEnt_cmp_range_i32_141024d30 status=cleaned name=SQ_WeaponEnt_cmp_range_i32_141024d30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_range_i32_141024d30(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, (u32)(*(s32*)((u8*)ent + 0x2750) - 1) <= 4u);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141024c50 symbol=SQ_WeaponEnt_ptr_field_boolr_141024c50 status=cleaned name=SQ_WeaponEnt_ptr_field_boolr_141024c50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_ptr_field_boolr_141024c50(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* sub = *(u8**)((u8*)ent + 0x15a8);
    ScriptNative::PushBool(v, *(sub + 0x277));
    return SQ_Finish_WSB4(v, 1);
}

#pragma float_control(precise, on)
// @decomp va=0x141022b10 symbol=SQ_WeaponEnt_cmp_gt_f32_141022b10 status=cleaned name=SQ_WeaponEnt_cmp_gt_f32_141022b10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_gt_f32_141022b10(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, *(f32*)((u8*)ent + 0x1d58) > 0.0f);
    return SQ_Finish_WSB4(v, 1);
}
#pragma float_control(precise, off)

// @decomp va=0x1410254e0 symbol=SQ_WeaponEnt_cmp_and_i32_1410254e0 status=cleaned name=SQ_WeaponEnt_cmp_and_i32_1410254e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_and_i32_1410254e0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u32 res = 0;
    if (*(s32*)((u8*)ent + 0x155c) > 0)
        res = (*(s32*)((u8*)ent + 0x1560) >= 1);
    ScriptNative::PushBool(v, res);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141025fd0 symbol=SQ_WeaponEnt_cmp_cvar_ptr_141025fd0 status=cleaned name=SQ_WeaponEnt_cmp_cvar_ptr_141025fd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cmp_cvar_ptr_141025fd0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u32 res = 0;
    if (g_pConVar_WSB4->m_nValue != 0)
        res = (g_pGlobalState_WSB4 != NULL);
    ScriptNative::PushBool(v, res);
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x140fe0ed0 symbol=SQ_WeaponEnt_field_vecr_140fe0ed0 status=cleaned name=SQ_WeaponEnt_field_vecr_140fe0ed0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_vecr_140fe0ed0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    SQ_PushVector_WSB4(v, (const Vector*)((u8*)ent + 0x24d8));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x1409c1480 symbol=SQ_WeaponEnt_i4_1409c1480 status=cleaned name=SQ_WeaponEnt_i4_1409c1480 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_i4_1409c1480(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    s32 a4 = SQ_ReadInt_WSB4(base, 0x40);
    s32 a3 = SQ_ReadInt_WSB4(base, 0x30);
    s32 a2 = SQ_ReadInt_WSB4(base, 0x20);
    s32 a1 = SQ_ReadInt_WSB4(base, 0x10);
    Ent_Call_i4_WSB4(ent, a1, a2, a3, a4);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1409c2ba0 symbol=SQ_WeaponEnt_s1_f3_1409c2ba0 status=cleaned name=SQ_WeaponEnt_s1_f3_1409c2ba0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_s1_f3_1409c2ba0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f4 = SQ_ReadFloat_WSB4(base, 0x40);
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x30);
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x20);
    Ent_Call_s1_f3_WSB4(ent, SQ_ReadStr_WSB4(base, 0x10), f2, f3, f4);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1409c2cf0 symbol=SQ_WeaponEnt_s1_i1_v1_1409c2cf0 status=cleaned name=SQ_WeaponEnt_s1_i1_v1_1409c2cf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_s1_i1_v1_1409c2cf0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    s32 i2 = SQ_ReadInt_WSB4(base, 0x20);
    Ent_Call_s1_i1_v1_WSB4(ent, SQ_ReadStr_WSB4(base, 0x10), i2, (const Vector*)(base + 0x34));
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1409c2d70 symbol=SQ_WeaponEnt_s3_i1_f1_1409c2d70 status=cleaned name=SQ_WeaponEnt_s3_i1_f1_1409c2d70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_s3_i1_f1_1409c2d70(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f5 = SQ_ReadFloat_WSB4(base, 0x50);
    s32 i4 = SQ_ReadInt_WSB4(base, 0x40);
    Ent_Call_s3_i1_f1_WSB4(ent, SQ_ReadStr_WSB4(base, 0x10), SQ_ReadStr_WSB4(base, 0x20), SQ_ReadStr_WSB4(base, 0x30), i4, f5);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1409c2e20 symbol=SQ_WeaponEnt_s1_i1_f1_1409c2e20 status=cleaned name=SQ_WeaponEnt_s1_i1_f1_1409c2e20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_s1_i1_f1_1409c2e20(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x30);
    s32 i2 = SQ_ReadInt_WSB4(base, 0x20);
    Ent_Call_s1_i1_f1_WSB4(ent, SQ_ReadStr_WSB4(base, 0x10), i2, f3);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1409c3340 symbol=SQ_WeaponEnt_f5_1409c3340 status=cleaned name=SQ_WeaponEnt_f5_1409c3340 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_f5_1409c3340(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f5 = SQ_ReadFloat_WSB4(base, 0x50);
    f32 f4 = SQ_ReadFloat_WSB4(base, 0x40);
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x30);
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x20);
    f32 f1 = SQ_ReadFloat_WSB4(base, 0x10);
    Ent_Call_f5_WSB4(ent, f1, f2, f3, f4, f5);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1409c4340 symbol=SQ_WeaponEnt_f6_1409c4340 status=cleaned name=SQ_WeaponEnt_f6_1409c4340 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_f6_1409c4340(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f6 = SQ_ReadFloat_WSB4(base, 0x60);
    f32 f5 = SQ_ReadFloat_WSB4(base, 0x50);
    f32 f4 = SQ_ReadFloat_WSB4(base, 0x40);
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x30);
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x20);
    f32 f1 = SQ_ReadFloat_WSB4(base, 0x10);
    Ent_Call_f6_WSB4(ent, f1, f2, f3, f4, f5, f6);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1409c4700 symbol=SQ_WeaponEnt_i1_f3_1409c4700 status=cleaned name=SQ_WeaponEnt_i1_f3_1409c4700 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_i1_f3_1409c4700(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f4 = SQ_ReadFloat_WSB4(base, 0x40);
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x30);
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x20);
    s32 i1 = SQ_ReadInt_WSB4(base, 0x10);
    Ent_Call_i1_f3_WSB4(ent, i1, f2, f3, f4);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140a1bc50 symbol=SQ_WeaponEnt_v2_f4_v1_b1_140a1bc50 status=cleaned name=SQ_WeaponEnt_v2_f4_v1_b1_140a1bc50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_v2_f4_v1_b1_140a1bc50(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f4 = SQ_ReadFloat_WSB4(base, 0x60);
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x50);
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x40);
    f32 f1 = SQ_ReadFloat_WSB4(base, 0x30);
    bool b = (*(s32*)(base + 0x88) != 0);
    CMissile_SetVelocityThinkEx_Cl_140a07450(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24), f1, f2, f3, f4, (const Vector*)(base + 0x74), b);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140fe0ab0 symbol=SQ_WeaponEnt_v2_f4_v1_b1_140fe0ab0 status=cleaned name=SQ_WeaponEnt_v2_f4_v1_b1_140fe0ab0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_v2_f4_v1_b1_140fe0ab0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f4 = SQ_ReadFloat_WSB4(base, 0x60);
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x50);
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x40);
    f32 f1 = SQ_ReadFloat_WSB4(base, 0x30);
    bool b = (*(s32*)(base + 0x88) != 0);
    ConfigureMissileVelocity_140FCAF60(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24), f1, f2, f3, f4, (const Vector*)(base + 0x74), b);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140a1bd40 symbol=SQ_WeaponEnt_v2_f7_140a1bd40 status=cleaned name=SQ_WeaponEnt_v2_f7_140a1bd40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_v2_f7_140a1bd40(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f7 = SQ_ReadFloat_WSB4(base, 0x90);
    f32 f6 = SQ_ReadFloat_WSB4(base, 0x80);
    f32 f5 = SQ_ReadFloat_WSB4(base, 0x70);
    f32 f4 = SQ_ReadFloat_WSB4(base, 0x60);
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x50);
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x40);
    f32 f1 = SQ_ReadFloat_WSB4(base, 0x30);
    Ent_Call_v2_f7_WSB4(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24), f1, f2, f3, f4, f5, f6, f7);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140a65920 symbol=SQ_WeaponEnt_b2_140a65920 status=cleaned name=SQ_WeaponEnt_b2_140a65920 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_b2_140a65920(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    ResetWeaponSlots_140A55430(ent, *(s32*)(base + 0x18) != 0, *(s32*)(base + 0x28) != 0);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141025a50 symbol=SQ_WeaponEnt_b2_141025a50 status=cleaned name=SQ_WeaponEnt_b2_141025a50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_b2_141025a50(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    Ent_Call_b2_WSB4_141018470(ent, *(s32*)(base + 0x18) != 0, *(s32*)(base + 0x28) != 0);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140a67b40 symbol=SQ_WeaponEnt_v2_i2_140a67b40 status=cleaned name=SQ_WeaponEnt_v2_i2_140a67b40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_v2_i2_140a67b40(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    s32 i4 = SQ_ReadInt_WSB4(base, 0x40);
    s32 i3 = SQ_ReadInt_WSB4(base, 0x30);
    Ent_Call_v2_i2_WSB4(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24), i3, i4);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x140fe0de0 symbol=SQ_WeaponEnt_int0_140fe0de0 status=cleaned name=SQ_WeaponEnt_int0_140fe0de0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int0_140fe0de0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    Ent_Call_int_WSB4(ent, 0);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141020fa0 symbol=SQ_WeaponEnt_vm_b0_141020fa0 status=cleaned name=SQ_WeaponEnt_vm_b0_141020fa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vm_b0_141020fa0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    s32 r = Ent_Call_vm_b1_WSB4(ent, v, false);
    SQSharedState_WSB4* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag == 0)
        return r;
    ScriptNative::PopPendingError(ss->m_pErrorContext, v);
    return -1;
}

// @decomp va=0x141020ff0 symbol=SQ_WeaponEnt_vm_b1_141020ff0 status=cleaned name=SQ_WeaponEnt_vm_b1_141020ff0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vm_b1_141020ff0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    s32 r = Ent_Call_vm_b1_WSB4(ent, v, true);
    SQSharedState_WSB4* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag == 0)
        return r;
    ScriptNative::PopPendingError(ss->m_pErrorContext, v);
    return -1;
}

// @decomp va=0x141022620 symbol=SQ_WeaponEnt_f1_dup_141022620 status=cleaned name=SQ_WeaponEnt_f1_dup_141022620 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_f1_dup_141022620(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    f32 f1 = SQ_ReadFloat_WSB4(v->m_pStackBase, 0x10);
    Ent_Call_f2_WSB4(ent, f1, f1);
    return SQ_Finish_WSB4(v, 0);
}

#pragma float_control(precise, on)
// @decomp va=0x141022cb0 symbol=SQ_WeaponEnt_cond_time_void_141022cb0 status=cleaned name=SQ_WeaponEnt_cond_time_void_141022cb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_cond_time_void_141022cb0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* e = (u8*)ent;
    if (*(s32*)(e + 0x1234) == 7 && *(f32*)(e + 0x1568) > g_pGlobals_WSB4->m_flCurTime)
        FinishActivity_14100B7C0(e);
    return SQ_Finish_WSB4(v, 0);
}
#pragma float_control(precise, off)

// @decomp va=0x141024700 symbol=SQ_WeaponEnt_check_valid_void_141024700 status=cleaned name=SQ_WeaponEnt_check_valid_void_141024700 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_check_valid_void_141024700(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    if (*(s32*)((u8*)ent + 0x1244) == -1)
        DevWarning_8ddb70("Weapon is not in a custom activity");
    else
        Weapon_ClearNetHandles12B0_w3l(ent);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1410260b0 symbol=SQ_WeaponEnt_i2_0_0_boolr_1410260b0 status=cleaned name=SQ_WeaponEnt_i2_0_0_boolr_1410260b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_i2_0_0_boolr_1410260b0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, Ent_Call_i2_boolr_WSB4(ent, 0, 0));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141026120 symbol=SQ_WeaponEnt_b1_1_boolr_141026120 status=cleaned name=SQ_WeaponEnt_b1_1_boolr_141026120 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_b1_1_boolr_141026120(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, Ent_Call_b1_boolr_WSB4(ent, true));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141026180 symbol=SQ_WeaponEnt_b1_0_boolr_141026180 status=cleaned name=SQ_WeaponEnt_b1_0_boolr_141026180 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_b1_0_boolr_141026180(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, Ent_Call_b1_boolr_WSB4(ent, false));
    return SQ_Finish_WSB4(v, 1);
}

// @decomp va=0x141027a40 symbol=SQ_WeaponEnt_check_i1_set_i2_141027a40 status=cleaned name=SQ_WeaponEnt_check_i1_set_i2_141027a40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_check_i1_set_i2_141027a40(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    s32 i2 = SQ_ReadInt_WSB4(base, 0x20);
    s32 i1 = SQ_ReadInt_WSB4(base, 0x10);
    if (Ent_Check_i1_s1_WSB4(ent, i1, "SetWeaponPrimaryAmmoCount"))
        Ent_Call_i2_WSB4(ent, i1, i2);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x1410280b0 symbol=SQ_WeaponEnt_i1_b0_b1_1410280b0 status=cleaned name=SQ_WeaponEnt_i1_b0_b1_1410280b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_i1_b0_b1_1410280b0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    s32 i1 = SQ_ReadInt_WSB4(v->m_pStackBase, 0x10);
    Ent_Call_i1_b2_WSB4(ent, i1, false, true);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141028120 symbol=SQ_WeaponEnt_i1_b1_b1_141028120 status=cleaned name=SQ_WeaponEnt_i1_b1_b1_141028120 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_i1_b1_b1_141028120(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    s32 i1 = SQ_ReadInt_WSB4(v->m_pStackBase, 0x10);
    Ent_Call_i1_b2_WSB4(ent, i1, true, true);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141028430 symbol=SQ_WeaponEnt_v2_i2_b7_141028430 status=cleaned name=SQ_WeaponEnt_v2_i2_b7_141028430 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_v2_i2_b7_141028430(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    s32 i4 = SQ_ReadInt_WSB4(base, 0x40);
    s32 i3 = SQ_ReadInt_WSB4(base, 0x30);
    Ent_Call_v2_i2_b7_WSB4(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24), i3, i4, false, true, false, false, false, false, false);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141028900 symbol=SQ_WeaponEnt_f2_b0_141028900 status=cleaned name=SQ_WeaponEnt_f2_b0_141028900 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_f2_b0_141028900(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x20);
    f32 f1 = SQ_ReadFloat_WSB4(base, 0x10);
    Ent_Call_f2_b1_WSB4(ent, f1, f2, false);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141028990 symbol=SQ_WeaponEnt_f2_b1_141028990 status=cleaned name=SQ_WeaponEnt_f2_b1_141028990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_f2_b1_141028990(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x20);
    f32 f1 = SQ_ReadFloat_WSB4(base, 0x10);
    Ent_Call_f2_b1_WSB4(ent, f1, f2, true);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141028a20 symbol=SQ_WeaponEnt_str_nonempty_b1_141028a20 status=cleaned name=SQ_WeaponEnt_str_nonempty_b1_141028a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str_nonempty_b1_141028a20(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    const char* s = SQ_ReadStr_WSB4(v->m_pStackBase, 0x10);
    if (s && *s)
        Ent_Call_s1_b1_WSB4_141010BA0(ent, s, true);
    else
        DevWarning_8ddb70("Null string for sound");
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141028aa0 symbol=SQ_WeaponEnt_str_nonempty_141028aa0 status=cleaned name=SQ_WeaponEnt_str_nonempty_141028aa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str_nonempty_141028aa0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    const char* s = SQ_ReadStr_WSB4(v->m_pStackBase, 0x10);
    if (s && *s)
        Ent_Call_s1_WSB4(ent, s);
    else
        DevWarning_8ddb70("Null string for sound");
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141028b20 symbol=SQ_WeaponEnt_s2_b1_141028b20 status=cleaned name=SQ_WeaponEnt_s2_b1_141028b20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_s2_b1_141028b20(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    Ent_Call_s2_b1_WSB4(ent, SQ_ReadStr_WSB4(base, 0x10), SQ_ReadStr_WSB4(base, 0x20), true);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141036df0 symbol=SQ_WeaponEnt_s1_f2_141036df0 status=cleaned name=SQ_WeaponEnt_s1_f2_141036df0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_s1_f2_141036df0(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f3 = SQ_ReadFloat_WSB4(base, 0x30);
    f32 f2 = SQ_ReadFloat_WSB4(base, 0x20);
    Ent_Call_s1_f2_WSB4(ent, SQ_ReadStr_WSB4(base, 0x10), f2, f3);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141036f80 symbol=SQ_WeaponEnt_s1_b1_141036f80 status=cleaned name=SQ_WeaponEnt_s1_b1_141036f80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_s1_b1_141036f80(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    Ent_Call_s1_b1_WSB4_141036010(ent, SQ_ReadStr_WSB4(base, 0x10), *(s32*)(base + 0x28) != 0);
    return SQ_Finish_WSB4(v, 0);
}

// @decomp va=0x141038070 symbol=SQ_WeaponEnt_v1_boolr_141038070 status=cleaned name=SQ_WeaponEnt_v1_boolr_141038070 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_v1_boolr_141038070(HSquirrelVM_WSB4* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    ScriptNative::PushBool(v, Ent_Call_v1_boolr_WSB4(ent, (const Vector*)(v->m_pStackBase + 0x14)));
    return SQ_Finish_WSB4(v, 1);
}
