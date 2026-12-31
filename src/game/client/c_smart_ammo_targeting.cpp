#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>
#include "game/client/entity_handle_lookup.h"

namespace SmartAmmo
{
struct TargetEntity { void** vtbl; };

struct WeaponTargeting
{
    byte pad_0000[0x1300];
    u32 m_hOwner;
    byte pad_1304[0x10d0];
    float range;
    byte pad_23d8[0x28];
    float nearTime;
    float farTime;
    float altNearTime;
    float altFarTime;
};

static FORCEINLINE void* ClientLookup(u32 handle)
{
    if (handle != ~0u)
    {
        const auto& entry = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
        if (entry.serial == (handle >> 16))
            return PointerOps::ThroughCarry(entry.entity);
    }
    return nullptr;
}

// @decomp va=0x1409f60a0 symbol=TargetingTime_1409F60A0 status=cleaned name=TargetingTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float TargetingTime_1409F60A0(void* state, void* targetEntity)
{
    const auto* weapon = static_cast<const WeaponTargeting*>(state);
    auto* target = static_cast<TargetEntity*>(targetEntity);
    // Distance-based targeting requires an equipped weapon with a live owner.
    auto* resolved = static_cast<TargetEntity*>(ClientLookup(weapon->m_hOwner));
    auto* owner = PointerOps::ThroughCarry(resolved);
    float minVal = weapon->nearTime;
    float maxVal = weapon->farTime;
    if (reinterpret_cast<bool(*)(void*)>(target->vtbl[0x598 / 8])(target))
    {
        float nearAlt = weapon->altNearTime;
        float farAlt = weapon->altFarTime;
        if (nearAlt >= 0.0f)
            minVal = nearAlt;
        if (farAlt >= 0.0f)
            maxVal = farAlt;
    }
    float low = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(minVal), _mm_set_ss(maxVal)));
    if (low == maxVal)
        return low;
    Vector a, b;
    reinterpret_cast<void(*)(void*, Vector*)>(owner->vtbl[0x270 / 8])(owner, &a);
    reinterpret_cast<void(*)(void*, Vector*)>(target->vtbl[0x270 / 8])(target, &b);
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dx * dx + dy * dy + dz * dz)));
    float zero = 0.0f;
    float range = weapon->range;
    if (zero == range)
        return (dist - range >= 0.0f) ? maxVal : low;
    float t = (dist - zero) / (range - zero);
    float ct = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.0f)));
    return low + (maxVal - low) * ct;
}
}
