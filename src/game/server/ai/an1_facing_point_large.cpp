// Server AI facing point.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Actor
{
    struct Methods
    {
        void* slots[314];
        Vector* (*HeadDirection)(Actor*, Vector*);
    }* methods;
    byte pad[0x665c - 8];
    Vector eyePosition;
};
extern "C" void UpdateLatchedValues_140E830F0(Actor*);
extern "C" float g_MinLength_163FEA524;
}

// @decomp va=0x140e83380 symbol=FacingPoint_140E83380 status=cleaned name=FacingPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FacingPoint_140E83380(Actor* actor, const Vector& point)
{
    Vector forward;
    actor->methods->HeadDirection(actor, &forward);
    UpdateLatchedValues_140E830F0(actor);
    Vector eye = actor->eyePosition;
    float x = point.x - eye.x;
    float y = point.y - eye.y;
    float z = point.z - eye.z;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
    float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    if (length < 1.0f)
        return false;
    return inv*y*forward.y + inv*x*forward.x + inv*z*forward.z > 0.5f;
}
