#include <emmintrin.h>
// @decomp-ltcg
#include "game/shared/weapon_setting_enum.h"

using namespace WeaponSetting;

static DECOMP_NOINLINE s32 GetEnum_140C73C00(SQVM* vm, u8* ctx, s32 unused, s32 expectId)
{
    return CheckEnum(vm, ctx, unused, expectId);
}

extern "C" s32 sq_aux_invalidtype(SQVM* vm, u32 type);

static FORCEINLINE s32 GetEnumId(SQVM* vm)
{
    const SQObj& arg = vm->base[2];
    switch (_mm_cvtsi128_si32(_mm_cvtsi32_si128(arg.type)))
    {
    case 0x08000010:
    case 0x08000400:
        return *reinterpret_cast<const s32*>(arg.obj + 0x30);
    case 0x08000040:
        return *reinterpret_cast<const s32*>(arg.obj + 0x50);
    case 0x0a000020:
        return *reinterpret_cast<const s32*>(arg.obj + 0x54);
    case 0x0a000080:
        return *reinterpret_cast<const s32*>(arg.obj + 0x48);
    default:
        return sq_aux_invalidtype(vm, arg.type);
    }
}

// @decomp va=0x140a58ca0 size=138 symbol=Weapon_CheckSettingEnum_140A58CA0 status=cleaned
extern "C" DECOMP_NOINLINE s32 Weapon_CheckSettingEnum_140A58CA0(u8* self, SQVM* vm)
{
    return GetEnum_140C73C00(vm, self + 0x1870, 0, GetEnumId(vm));
}

// @decomp va=0x14101bcc0 size=138 symbol=Weapon_CheckSettingEnum_14101BCC0 status=cleaned
extern "C" DECOMP_NOINLINE s32 Weapon_CheckSettingEnum_14101BCC0(u8* self, SQVM* vm)
{
    return GetEnum_140C73C00(vm, self + 0x17e0, 0, GetEnumId(vm));
}
