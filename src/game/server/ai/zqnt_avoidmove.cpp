// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <math.h>

namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    struct Methods
    {
        void* pad[0xb48/8];
        float (*HullWidth)(NPC*);
        float (*HullHeight)(NPC*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
};
struct Random
{
    struct Methods
    {
        void* pad[2];
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
extern "C" Random g_Random_14241D000;
extern "C" void Rotate_14042D5B0(Vector*, float, Vector*);
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" float g_MinLength_163FEA524;
__forceinline float LengthSquared(const Vector* v, float z)
{
    return v->x * v->x + v->y * v->y + z * z;
}
}

// @decomp va=0x140ebaeb0 symbol=SeparationDirection_140EBAEB0 status=cleaned name=SeparationDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SeparationDirection_140EBAEB0(NPC* npc, NPC* other, Vector* delta)
{
    if (static_cast<byte>(other->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(other);
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);

    delta->x = npc->origin.x - other->origin.x;
    delta->y = npc->origin.y - other->origin.y;
    delta->z = npc->origin.z - other->origin.z;
    float radius = 0.4f * (other->methods->HullWidth(other) + npc->methods->HullWidth(npc));
    if (LengthSquared(delta, delta->z) > radius * radius)
        return false;
    if (-delta->z > npc->methods->HullHeight(npc) * 0.5f)
        return false;

    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSquared(delta, 0.0f))));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    delta->x *= scale;
    delta->y *= scale;
    delta->z = 0.0f * scale;
    if (static_cast<float>(fabs(static_cast<double>(length - 0.0f))) <= 0.001f)
    {
        float yaw = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, 0.0f, 360.0f);
        delta->x = 1.0f;
        delta->y = 0.0f;
        delta->z = 0.0f;
        Rotate_14042D5B0(delta, yaw, delta);
    }
    return true;
}
