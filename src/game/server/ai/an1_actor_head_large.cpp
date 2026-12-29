// Server AI eye direction 3D.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Actor
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x460 - 0x234];
    float yaw;
    byte pad3[0x5b78 - 0x464];
    Vector overrideDir;
    bool useOverride;
    byte pad4[0x5bfc - 0x5b85];
    byte movement;
    byte pad5[0x6668 - 0x5bfd];
    Vector eyeDirection;
    byte pad6[0x6680 - 0x6674];
    byte lock[40];
    byte pad7[0x6754 - 0x66a8];
    bool useViewTarget;
};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void CalculateAbsPosition_140D00790(Actor*);
extern "C" void UpdateLatchedValues_140E830F0(Actor*);
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" Vector g_Zero_167215060;
extern "C" float g_MinLength_163FEA524;
}

// @decomp va=0x140e83e90 symbol=EyeDirection3D_140E83E90 status=cleaned name=EyeDirection3D subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* EyeDirection3D_140E83E90(Actor* actor, Vector* out)
{
    UpdateLatchedValues_140E830F0(actor);
    if (actor->useOverride)
    {
        *out = actor->overrideDir;
        return out;
    }
    EnterCriticalSection(actor->lock);
    if (g_Zero_167215060.x == actor->eyeDirection.x && g_Zero_167215060.y == actor->eyeDirection.y && g_Zero_167215060.z == actor->eyeDirection.z)
    {
        LeaveCriticalSection(actor->lock);
        if (static_cast<byte>(actor->flags >> 11) & 1)
            CalculateAbsPosition_140D00790(actor);
        float angle = actor->yaw * 0.01745329238474369f;
        out->z = 0;
        SinCos_1403184D0(angle, &out->y, &out->x);
        return out;
    }
    if (actor->useViewTarget)
    {
        LeaveCriticalSection(actor->lock);
        *out = actor->eyeDirection;
        return out;
    }
    LeaveCriticalSection(actor->lock);
    Vector dir = actor->eyeDirection;
    if (!(actor->movement & 0x40))
    {
        dir.z = 0;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dir.y*dir.y + dir.x*dir.x + dir.z*dir.z)));
        float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }
    *out = dir;
    return out;
}
