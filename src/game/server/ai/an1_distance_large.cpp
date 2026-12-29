// Server AI hull distance.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[72];
        Entity* (*AsNPC)(Entity*);
        void* pad[288];
        float (*HullWidth)(Entity*);
    }* methods;
    byte reserved[0x338 - 8];
    float mins[3], maxs[3];
};
}

// @decomp va=0x140e8f790 symbol=HullDistance_140E8F790 status=cleaned name=HullDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float HullDistance_140E8F790(Entity* self, Entity* target, float distance)
{
    distance -= self->methods->HullWidth(self) * 0.5f;
    Entity* npc = target ? target->methods->AsNPC(target) : nullptr;
    if (npc)
        distance -= npc->methods->HullWidth(npc) * 0.5f;
    else
    {
        float dx = target->maxs[0] - target->mins[0];
        float dy = target->maxs[1] - target->mins[1];
        float dz = 0;
        distance -= _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy*dy + dx*dx + dz*dz))) * 0.5f * 0.5f;
    }
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(distance), _mm_set_ss(0.0f)));
}
