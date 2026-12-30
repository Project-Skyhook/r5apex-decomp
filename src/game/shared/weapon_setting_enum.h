#pragma once
#include "tier0/platform.h"

namespace WeaponSetting
{
struct SQObj { u32 type; u32 pad; union { s32 val; const u8* obj; }; };
struct SQVM { u8 pad0[0x58]; SQObj* base; };
struct WeaponSettingDesc { const char* name; const char* enumType; u8 pad[0x10]; };
struct WeaponEnumEntry { s32 id; u32 pad[3]; };

extern "C"
{
    extern WeaponSettingDesc g_WeaponSettings_165C41D60[];
    extern WeaponEnumEntry g_WeaponEnumIds_141725B38[];

    bool CheckWeaponSetting_140C73A70(SQVM* vm, u8* ctx, s32 idx, u8* out, u8 mode);
    void Warning_1408DDB70(const char* fmt, ...);
}

static FORCEINLINE s32 CheckEnum(SQVM* vm, u8* ctx, s32 unused, s32 expectId)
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
}
