// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Client entity float and vector helpers verified under /fp:precise (wave 6H).
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    f32 x, y, z;

    __forceinline Vec3& operator+=(const Vec3& o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct ConVarFloat
{
    u8 pad00[0x68];
    f32 m_flValue;
};

extern "C" {
    extern void* g_pEngineClient_7a1;
    extern ConVarFloat* g_pIdleResetInterval;
    extern f32 g_flLastIdleResetTime;

    f64 sub_140466c00();
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}
} // namespace

// @decomp va=0x1407a1700 size=105 status=cleaned symbol=MaybeResetIdleTimer_7a1700
extern "C" DECOMP_NOINLINE void MaybeResetIdleTimer_7a1700()
{
    using FnIsInGame = bool (*)(void*);
    if (!reinterpret_cast<FnIsInGame>((*reinterpret_cast<void***>(g_pEngineClient_7a1))[0x628 / 8])(g_pEngineClient_7a1))
        return;
    f32 now = static_cast<f32>(sub_140466c00());
    if (g_pIdleResetInterval->m_flValue > now - g_flLastIdleResetTime)
        return;
    g_flLastIdleResetTime = now;
    using FnClientCmd = void (*)(void*, const char*);
    reinterpret_cast<FnClientCmd>((*reinterpret_cast<void***>(g_pEngineClient_7a1))[0xB8 / 8])(g_pEngineClient_7a1, "resetidletimer");
}

// @decomp va=0x14067c1d0 size=115 status=cleaned symbol=AddTwoVec3_67c1d0
extern "C" DECOMP_NOINLINE void AddTwoVec3_67c1d0(u8* self, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1)
{
    Vec3 a = { x0, y0, z0 };
    Vec3 b = { x1, y1, z1 };
    FieldRef<Vec3>(self, 0x2F94) += a;
    FieldRef<Vec3>(self, 0x2FA0) += b;
}
