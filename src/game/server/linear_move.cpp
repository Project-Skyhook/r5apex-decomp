// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/vector.h"
#include <intrin.h>

namespace LinearMotion
{

struct Globals
{
    byte pad[0x10];
    float time;
    byte unused[0x64];
    short* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void CancelThink_140B5D130(byte*);
extern "C" void SetLocalVelocity_140D025E0(byte*, const Vector*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short slot = *reinterpret_cast<short*>(self + 0x58);
    if (slot != -1)
        _InterlockedOr16(gpGlobals_14D4EC368->changes + 32 + slot, 0x200);
}
}
using namespace LinearMotion;

// @decomp va=0x140e10670 symbol=LinearMove_140E10670 status=cleaned name=LinearMove subsys=server_and_world
extern "C" DECOMP_NOINLINE void LinearMove_140E10670(byte* self, const Vector& dest, float speed)
{
    Vector& target = *reinterpret_cast<Vector*>(self + 0xb64);
    if (dest.x != target.x || dest.y != target.y || dest.z != target.z)
    {
        MarkChanged(self);
        target.x = dest.x;
        target.y = dest.y;
        target.z = dest.z;
    }
    int& state = *reinterpret_cast<int*>(self + 0xb7c);
    if (state != 1)
    {
        MarkChanged(self);
        state = 1;
    }

    Vector& origin = *reinterpret_cast<Vector*>(self + 0x554);
    if (origin.x != dest.x || origin.y != dest.y || origin.z != dest.z)
    {
        const Vector& current = origin;
        Vector delta;
        delta.x = dest.x - current.x;
        delta.y = dest.y - current.y;
        delta.z = dest.z - current.z;
        float squared = delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
        float duration = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared))) / speed;
        float localTime = *reinterpret_cast<float*>(self + 0x434);
        *reinterpret_cast<float*>(self + 0x43c) = duration >= 0 ? localTime + duration : -1.0f;
        CancelThink_140B5D130(self);
        float& endTime = *reinterpret_cast<float*>(self + 0xb80);
        float end = gpGlobals_14D4EC368->time + duration;
        if (endTime != end)
        {
            MarkChanged(self);
            endTime = end;
        }
        float inverse = 1.0f / duration;
        Vector velocity;
        *static_cast<volatile float*>(&velocity.x) = delta.x * inverse;
        velocity.y = delta.y * inverse;
        velocity.z = delta.z * inverse;
        SetLocalVelocity_140D025E0(self, &velocity);
    }
    else
    {
        using Done = void (*)(byte*);
        return (*reinterpret_cast<Done**>(self))[43](self);
    }
}
