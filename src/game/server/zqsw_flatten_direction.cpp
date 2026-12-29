#include "tier0/platform.h"
#include <float.h>
#include <xmmintrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    struct Methods
    {
        void* slots[312];
        Vector* (*Direction)(Entity*, Vector*);
        void* reserved;
        Vector* (*EyeDirection)(Entity*, Vector*);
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

// @decomp va=0x140cdb750 symbol=Direction2D_140CDB750 status=cleaned name=Direction2D subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* Direction2D_140CDB750(Entity* npc, Vector* out)
{
    npc->methods->Direction(npc, out);
    return Flatten(out);
}
