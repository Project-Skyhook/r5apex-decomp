// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

struct EntityState {
    f32 f00, f04;
    u32 f08, f0C, f10, f14, f18;
    f32 f1C, f20;
    u32 pad24;
    u64 q28, q30, q38, q40, q48, q50;
};
extern "C" {
    extern u32 g_Off_142386DD0, g_Off_142386C68, g_Off_142386FC0, g_Off_1423877F8, g_Off_142387810;
    extern u32 g_Off_142387F38, g_Off_142386A88, g_Off_1423880F8, g_Off_142387888, g_Off_142387FC0, g_Off_1423872C0;
}

namespace
{
struct WeaponOwner
{
    byte reserved[0x16dc];
    u32 handles[6];
};
struct WeaponSlot
{
    u8* weapon;
    u32 serial;
    byte reserved[20];
};
extern "C" WeaponSlot g_ClientEntitySlots_141F33F58[];
static FORCEINLINE u8* GetSlot(WeaponOwner* owner, u32 index)
{
    if (index >= 6)
        return nullptr;
    const u32 handle = owner->handles[index];
    if (handle == ~0u)
        return nullptr;
    WeaponSlot* slot = &g_ClientEntitySlots_141F33F58[static_cast<u16>(handle)];
    return slot->serial == (handle >> 16) ? slot->weapon : nullptr;
}

static DECOMP_NOINLINE u8* FindActiveOffhand_140A5E580(WeaponOwner* owner)
{
    for (int i = 0; i < 6; ++i)
    {
        u8* weapon = GetSlot(owner, i);
        if (weapon && weapon[0x27c0])
            return weapon;
    }
    return nullptr;
}

}

// @decomp va=0x14080b320 status=cleaned subsys=client_entities symbol=CaptureClientEntityState_14080B320
extern "C" DECOMP_NOINLINE void CaptureClientEntityState_14080B320(WeaponOwner* owner, const u8* entity, EntityState* out)
{
    u8* weapon = FindActiveOffhand_140A5E580(owner);
    const auto addr = _mm_cvtsi64_si128(reinterpret_cast<s64>(entity));
    entity = reinterpret_cast<const u8*>(_mm_cvtsi128_si64(addr));
    float x, y, near, far;
    if (weapon)
    {
        far = *reinterpret_cast<float*>(weapon + 0x27d0);
        near = *reinterpret_cast<float*>(weapon + 0x27cc);
        y = *reinterpret_cast<float*>(weapon + 0x27c4);
        x = *reinterpret_cast<float*>(weapon + 0x27c8);
    }
    else
    {
        x = y = 0.0f;
        near = far = 10.0f;
    }
    out->f00 = x;
    out->f04 = y;
    out->f1C = near;
    out->f20 = far;
    _ReadWriteBarrier();
    out->f08 = *reinterpret_cast<const u32*>(entity + g_Off_142386DD0);
    out->f0C = *reinterpret_cast<const u32*>(entity + g_Off_142386C68);
    out->f10 = *reinterpret_cast<const u32*>(entity + g_Off_142386FC0);
    out->f18 = *reinterpret_cast<const u32*>(entity + g_Off_1423877F8);
    out->f14 = *reinterpret_cast<const u32*>(entity + g_Off_142387810);
    out->q28 = *reinterpret_cast<const u64*>(entity + g_Off_142387F38);
    out->q30 = *reinterpret_cast<const u64*>(entity + g_Off_142386A88);
    out->q38 = *reinterpret_cast<const u64*>(entity + g_Off_1423880F8);
    out->q40 = *reinterpret_cast<const u64*>(entity + g_Off_142387888);
    out->q48 = *reinterpret_cast<const u64*>(entity + g_Off_142387FC0);
    out->q50 = *reinterpret_cast<const u64*>(entity + g_Off_1423872C0);
}
