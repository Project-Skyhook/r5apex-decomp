// Server world: computes the normalized direction vector between path nodes.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    byte reserved[0x230];
    u32 flags;
    byte pad234[0x1cc];
    float matrix[3][4];
    byte pad430[32];
    Vector origin;
    byte pad45c[0x5b4 - 0x45c];
    u32 pathFlags;
    byte pad5b8[0xb10 - 0x5b8];
    Entity* next;
    Entity* previous;
    Entity* alternate;

    FORCEINLINE Entity* Previous()
    {
        return alternate && (pathFlags & 0x8004) == 0x8004 ? alternate : previous;
    }
    FORCEINLINE Entity* Next()
    {
        return alternate && (pathFlags & 0x8004) == 0x8000 ? alternate : next;
    }
};
extern "C" float epsilon_163FEA524;
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE void Update(Entity* self)
{
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
}
}

// @decomp va=0x140caf760 symbol=PathDirection_140CAF760 status=cleaned name=PathDirection subsys=server_and_world
extern "C" DECOMP_NOINLINE void PathDirection_140CAF760(void*, Entity* node, Vector* out)
{
    if (node->Previous())
    {
        Entity* prev = node->Previous();
        Update(prev);
        Update(node);
        out->x = node->origin.x - prev->origin.x;
        out->y = node->origin.y - prev->origin.y;
        out->z = node->origin.z - prev->origin.z;
    }
    else if (node->Next())
    {
        Update(node);
        Entity* next = node->Next();
        Update(next);
        out->x = next->origin.x - node->origin.x;
        out->y = next->origin.y - node->origin.y;
        out->z = next->origin.z - node->origin.z;
    }
    else
    {
        out->x = 1.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(out->x*out->x + out->y*out->y + out->z*out->z)));
    float scale = 1.f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_set_ss(epsilon_163FEA524)));
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}
