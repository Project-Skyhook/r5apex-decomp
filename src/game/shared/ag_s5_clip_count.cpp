// @decomp-flags /fp:precise
// Source Engine: Weapon burst/magazine clip count calculation (client and server).
#include "tier0/platform.h"
#include <math.h>
#include <xmmintrin.h>

namespace
{
struct ClientClipTarget
{
    void** vtable;
    uint8_t pad_0008[0x508];
    int32_t m_shotsRemaining; // 0x510
};

struct ServerClipTarget
{
    void** vtable;
    uint8_t pad_0008[0x480];
    int32_t m_shotsRemaining; // 0x488
};

struct ClientWeaponClipState
{
    uint8_t pad_0000[0x1bf0];
    int32_t m_clipSizeMode0; // 0x1bf0
    int32_t m_clipSizeMode1; // 0x1bf4
    uint8_t pad_1bf8[0x7e8];
    float m_costMode0;       // 0x23e0
    float m_costMode1;       // 0x23e4
    float m_altScale;        // 0x23e8
    uint8_t pad_23ec[0x4];
    int32_t m_maxCountBase;  // 0x23f0
    int32_t m_maxCountAlt;   // 0x23f4
    uint8_t pad_23f8[0x68];
    float m_extraTimer;      // 0x2460
    uint8_t pad_2464[0x4];
    float m_extraScale;      // 0x2468
};

struct ServerWeaponClipState
{
    uint8_t pad_0000[0x1b60];
    int32_t m_clipSizeMode0; // 0x1b60
    int32_t m_clipSizeMode1; // 0x1b64
    uint8_t pad_1b68[0x7e8];
    float m_costMode0;       // 0x2350
    float m_costMode1;       // 0x2354
    float m_altScale;        // 0x2358
    uint8_t pad_235c[0x4];
    int32_t m_maxCountBase;  // 0x2360
    int32_t m_maxCountAlt;   // 0x2364
    uint8_t pad_2368[0x68];
    float m_extraTimer;      // 0x23d0
    uint8_t pad_23d4[0x4];
    float m_extraScale;      // 0x23d8
};

typedef bool (*UseAltScaleFn)(void* target);
typedef int (*GetModeFn)(void* target);

static FORCEINLINE float FloatMax(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float FloatMin(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float ClampClipCount(float val, int maxCount)
{
    float lo = FloatMax(val, 1.0f);
    float hi = static_cast<float>(maxCount < 1 ? 1 : maxCount);
    return FloatMin(lo, hi);
}
} // namespace

// @decomp va=0x1409f5f60 symbol=Weapon_ComputeClipCount_Client_1409F5F60 status=cleaned name=Weapon_ComputeClipCount_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_ComputeClipCount_Client_1409F5F60(
    const ClientWeaponClipState* self,
    ClientClipTarget* target)
{
    float scale = 1.0f;
    if (reinterpret_cast<UseAltScaleFn>(target->vtable[0x598 / 8])(target))
        scale = self->m_altScale;

    if (self->m_extraTimer > 0.0f)
        scale *= self->m_extraScale;

    float result = 0.0f;
    int mode = reinterpret_cast<GetModeFn>(target->vtable[0xb0 / 8])(target);
    switch (mode)
    {
    case 0:
        result = self->m_costMode0;
        if (result < 0.0f)
            result = ceilf(static_cast<float>(target->m_shotsRemaining) / (static_cast<float>(self->m_clipSizeMode0) * scale));
        break;
    case 1:
        result = self->m_costMode1;
        if (result < 0.0f)
            result = ceilf(static_cast<float>(target->m_shotsRemaining) / (static_cast<float>(self->m_clipSizeMode1) * scale));
        break;
    default:
        break;
    }

    int maxCount = self->m_maxCountAlt > 0 ? self->m_maxCountAlt : self->m_maxCountBase;
    return ClampClipCount(result, maxCount);
}

// @decomp va=0x140fb88e0 symbol=Weapon_ComputeClipCount_Server_140FB88E0 status=cleaned name=Weapon_ComputeClipCount_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_ComputeClipCount_Server_140FB88E0(
    const ServerWeaponClipState* self,
    ServerClipTarget* target)
{
    float scale = 1.0f;
    if (reinterpret_cast<UseAltScaleFn>(target->vtable[0x230 / 8])(target))
        scale = self->m_altScale;

    if (self->m_extraTimer > 0.0f)
        scale *= self->m_extraScale;

    float result = 0.0f;
    int mode = reinterpret_cast<GetModeFn>(target->vtable[0x470 / 8])(target);
    switch (mode)
    {
    case 0:
        result = self->m_costMode0;
        if (result < 0.0f)
            result = ceilf(static_cast<float>(target->m_shotsRemaining) / (static_cast<float>(self->m_clipSizeMode0) * scale));
        break;
    case 1:
        result = self->m_costMode1;
        if (result < 0.0f)
            result = ceilf(static_cast<float>(target->m_shotsRemaining) / (static_cast<float>(self->m_clipSizeMode1) * scale));
        break;
    default:
        break;
    }

    int maxCount = self->m_maxCountAlt > 0 ? self->m_maxCountAlt : self->m_maxCountBase;
    return ClampClipCount(result, maxCount);
}
