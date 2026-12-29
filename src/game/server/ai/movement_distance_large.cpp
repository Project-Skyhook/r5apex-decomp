// Server AI movement distance computation helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace AIMovementDistance
{
struct NPC { void** methods; };
struct Vector { float x, y, z; };
struct Movement
{
    void* methods;
    NPC* owner;
    byte pad[0x88];
    float duration;
    byte pad2[8];
    Vector velocity;
};
}
using namespace AIMovementDistance;

// @decomp va=0x140f04260 symbol=AI_MovementDistance_140F04260 status=cleaned name=AI_MovementDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float AI_MovementDistance_140F04260(Movement* self)
{
    using Speed = float (*)(NPC*);
    float y = self->velocity.y, x = self->velocity.x, z = self->velocity.z;
    float speed = reinterpret_cast<Speed>(self->owner->methods[275])(self->owner);
    return float((_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z))) + speed) * 0.5 * self->duration);
}
