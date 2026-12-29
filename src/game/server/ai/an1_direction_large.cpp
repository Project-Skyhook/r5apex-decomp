// Server AI eye direction 2D and head direction 2D.
#include "tier0/platform.h"
#include <float.h>
#include <xmmintrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct NPC
{
    struct Methods
    {
        void* slots[314];
        Vector* (*HeadDirection)(NPC*, Vector*);
        void* reserved;
        Vector* (*EyeDirection)(NPC*, Vector*);
    }* methods;
};

__forceinline Vector* Flatten(Vector* v)
{
    v->z = 0;
    float inv = 1.0f / (_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v->x * v->x + v->y * v->y))) + FLT_MIN);
    v->x *= inv;
    v->y *= inv;
    return v;
}
}

// @decomp va=0x140e83e20 symbol=EyeDirection2D_140E83E20 status=cleaned name=EyeDirection2D subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* EyeDirection2D_140E83E20(NPC* npc, Vector* out)
{
    npc->methods->EyeDirection(npc, out);
    return Flatten(out);
}

// @decomp va=0x140e84070 symbol=HeadDirection2D_140E84070 status=cleaned name=HeadDirection2D subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* HeadDirection2D_140E84070(NPC* npc, Vector* out)
{
    npc->methods->HeadDirection(npc, out);
    return Flatten(out);
}
