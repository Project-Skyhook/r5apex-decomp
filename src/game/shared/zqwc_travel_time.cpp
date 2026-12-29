// Shared weapons: computes missile travel time along its trajectory.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

#include <float.h>

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};

extern "C" EntityEntry g_Entries_141F33F58[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

struct Vector
{
    float x, y, z;
};

extern "C" void UpdateVelocity_140620060(byte*);

extern "C" byte* g_Globals_14171F448;
extern "C" byte* g_MissileScale_142339ED8;

}

// @decomp va=0x140a064e0 symbol=MissileTravelTime_140A064E0 status=cleaned name=MissileTravelTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float MissileTravelTime_140A064E0(byte* self)
{
    byte* data = *reinterpret_cast<byte**>(self + 0x1330);
    float limit = *reinterpret_cast<float*>(data + 0x670);
    if (!(limit > 0.f))
        limit = FLT_MAX;
    if (self[0x452] != 5 && self[0x2504])
    {
        float rate;
        if (!self[0x2880])
        {
            Entity* target = Resolve(*reinterpret_cast<u32*>(self + 0x2864));
            if (!target)
                return limit;
            using GetPlayer = byte* (*)(Entity*);
            byte* player = reinterpret_cast<GetPlayer*>(target->methods)[0x550 / 8](target);
            if (player && player[0x3094])
                rate = *reinterpret_cast<float*>(self + 0x2854);
            else
                rate = *reinterpret_cast<float*>(self + 0x2850);
        }
        else
            rate = *reinterpret_cast<float*>(self + 0x2850);
        UpdateVelocity_140620060(self);
        const Vector& v = *reinterpret_cast<Vector*>(self + 0x140);
        float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v.x*v.x + v.y*v.y + v.z*v.z)));
        rate *= *reinterpret_cast<float*>(g_MissileScale_142339ED8 + 0x68);
        float remaining = rate != 0.f ? speed / rate : 0.f;
        return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(remaining), _mm_set_ss(limit)));
    }
    else
    {
        int tick = *reinterpret_cast<int*>(self + 0x50c);
        float finish = tick == -1 ? -1.f : tick * *reinterpret_cast<float*>(g_Globals_14171F448 + 0x44);
        float remaining = finish - *reinterpret_cast<float*>(g_Globals_14171F448 + 0x10);
        return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(remaining), _mm_set_ss(limit)));
    }
}
