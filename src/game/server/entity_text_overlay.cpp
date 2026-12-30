// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "mathlib/vector.h"
#include <intrin.h>

namespace ServerOverlay
{
struct Matrix { float m[3][4]; };
struct Collision
{
    byte pad[16];
    Vector mins, maxs;
};
struct Entity
{
    byte base[0x328];
    Collision collision;
};
struct Overlay;
struct Methods
{
    void* reserved[24];
    void (*text)(Overlay*, const Vector&, int, float, int, int, int, int, const char*, ...);
};
struct Overlay { Methods* methods; };
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" const Matrix* CollisionToWorld_140B72D70(Collision*, Matrix*);

static FORCEINLINE float SumBounds(const float& lo, const float& hi)
{
    return _mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&lo), _mm_load_ss(&hi)));
}

static FORCEINLINE float Transform(const Vector& v, const float* row)
{
    return v.x * row[0] + v.y * row[1] + v.z * row[2] + row[3];
}
}
using namespace ServerOverlay;

// @decomp va=0x140ce53e0 size=380 symbol=DrawEntityText_140CE53E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DrawEntityText_140CE53E0(Entity* entity, int line, const char* text, float duration,
    int red, int green, int blue, int alpha)
{
    Vector center;
    center.y = SumBounds(entity->collision.mins.y, entity->collision.maxs.y);
    center.x = SumBounds(entity->collision.mins.x, entity->collision.maxs.x);
    center.z = SumBounds(entity->collision.mins.z, entity->collision.maxs.z);
    center.x *= 0.5f;
    center.y *= 0.5f;
    center.z *= 0.5f;
    Matrix temp;
    const Matrix* transform = CollisionToWorld_140B72D70(&entity->collision, &temp);
    Vector world = { Transform(center, transform->m[0]), Transform(center, transform->m[1]),
                     Transform(center, transform->m[2]) };
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->text(g_Overlay_14D4ECC50, world, line, duration, red, green, blue, alpha, text);
}
