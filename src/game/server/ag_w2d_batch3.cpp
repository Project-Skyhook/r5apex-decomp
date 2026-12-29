// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Wave 2D Batch 3: Exact matches promoted from server_and_world (< 400 B).

#include "tier0/platform.h"

namespace AgW2DBatch3
{

struct Vec3 { float x, y, z; };

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

struct SQObj { u32 type; u32 pad; s32 val; u32 pad2; };
struct SQVM { u8 pad0[0x58]; SQObj* base; };
struct WeaponSettingDesc { const char* name; const char* enumType; u8 pad[0x10]; };
struct WeaponEnumEntry { s32 id; u32 pad[3]; };

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern WeaponSettingDesc g_WeaponSettings_165C41D60[];
    extern WeaponEnumEntry g_WeaponEnumIds_141725B38[];

    Vec3* GetEyePos_140E9B940(u8* self, Vec3* out);
    bool CheckRange_140EC8C30(u8* self, u8* target, Vec3* eye, float frac, bool flag);
    bool CheckWeaponSetting_140C73A70(SQVM* vm, u8* ctx, s32 idx, u8* out, u8 mode);
    void Warning_1408DDB70(const char* fmt, ...);
    void* GetTarget_140EA46A0(u8* self);
    bool CheckLOS_140EF4750(Vec3* from, void* target, float range, Vec3* out1, float* out2);
}

// @decomp va=0x140d70fb0 size=180 status=cleaned symbol=AI_CheckEnemyInRange_140D70FB0
extern "C" DECOMP_NOINLINE s32 AI_CheckEnemyInRange_140D70FB0(u8* self)
{
    if (!*reinterpret_cast<void**>(self + 0x5ED8))
        return 0x71;
    using GetTargetFn = u8* (__fastcall*)(u8*);
    u8* target = (*reinterpret_cast<GetTargetFn**>(self))[0x3F8 / 8](self);
    if (!target)
        return 0;
    u32 flags = *reinterpret_cast<u32*>(self + 0x5A34);
    if (!(u8(flags >> 6) & 1))
        return 0;
    if (u8(flags >> 24) & 1)
        return 0;
    *reinterpret_cast<float*>(self + 0x5D08) = gpGlobals_14D4EC368->curtime;
    Vec3 eye;
    Vec3* pEye = GetEyePos_140E9B940(self, &eye);
    if (!CheckRange_140EC8C30(self, target, pEye, 0.5f, true))
        return 0;
    *reinterpret_cast<float*>(target + 0x220) = gpGlobals_14D4EC368->curtime;
    return 0x38;
}

// @decomp va=0x140c73c00 size=165 status=cleaned symbol=SQ_GetWeaponSettingEnum_140C73C00
extern "C" DECOMP_NOINLINE s32 SQ_GetWeaponSettingEnum_140C73C00(SQVM* vm, u8* ctx, s32 unused, s32 expectId)
{
    SQObj* args = vm->base;
    s32 idx = -1;
    u32 t = args[1].type;
    if (t & 0x04000000u)
    {
        if (t == 0x05000004u)
            idx = static_cast<s32>(*reinterpret_cast<float*>(&args[1].val));
        else
            idx = args[1].val;
    }
    if (!CheckWeaponSetting_140C73A70(vm, ctx, idx, ctx, 8))
        return 0;
    WeaponSettingDesc* entry = &g_WeaponSettings_165C41D60[idx];
    if (expectId >= 0 && expectId != g_WeaponEnumIds_141725B38[idx - 0x39a].id)
    {
        Warning_1408DDB70("Weapon setting '%s' is enum type '%s', not the type provided.\n", entry->name, entry->enumType);
    }
    return 1;
}

// @decomp va=0x140d719e0 size=161 status=cleaned symbol=CNPC_Goliath_vfunc_461_140D719E0
extern "C" DECOMP_NOINLINE void CNPC_Goliath_vfunc_461_140D719E0(u8* self)
{
    u8* cfg = *reinterpret_cast<u8**>(self + 0x5ED8);
    float val = *reinterpret_cast<float*>(self + 0x5BA0);
    if (val < *reinterpret_cast<float*>(cfg + 0x224C) || val > *reinterpret_cast<float*>(cfg + 0x2250))
    {
        *reinterpret_cast<u32*>(self + 0x5A34) |= 0x1000000u;
        return;
    }
    void* target = GetTarget_140EA46A0(self);
    Vec3 eye;
    Vec3 out1;
    float out2;
    if (!CheckLOS_140EF4750(GetEyePos_140E9B940(self, &eye), target, *reinterpret_cast<float*>(cfg + 0x1C30), &out1, &out2))
        *reinterpret_cast<u32*>(self + 0x5A34) |= 0x1000000u;
}

} // namespace AgW2DBatch3
