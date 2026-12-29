// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>
namespace
{
struct Vector { float x,y,z; };
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Vector position;
    byte gap2[0xb30 - 0x45c];
    Entity* next;
};
struct Motor { byte pad[0x9c]; float yaw; };
struct Navigator { byte pad[0xe5]; bool forward; };
struct Actor : Entity
{
    byte gap3[0x5a94 - 0xb38];
    short slot;
    byte gap4[0x5c28 - 0x5a96];
    Navigator* navigator;
    byte gap5[0x18];
    Motor* motor;
};
extern "C" Entity** g_Slots_165C561A8;
extern "C" void UpdateOrigin_140D00790(Entity*);
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" byte g_Base_142895798[], g_Corner_142899510[];
extern "C" Entity* Cast_14119FA5C(Entity*, int, void*, void*, int);
extern "C" Entity* Select_140D75BD0(Entity*, Vector*, Vector*, bool*);
static FORCEINLINE Vector* Origin(Entity* self)
{
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateOrigin_140D00790(self);
    return &self->position;
}
}

// @decomp va=0x140eca240 symbol=FindPathCorner_140ECA240 status=cleaned name=FindPathCorner subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Entity* FindPathCorner_140ECA240(Actor* self)
{
    if (self->slot == -1)
        return nullptr;
    Entity* path = g_Slots_165C561A8[self->slot];
    Vector* origin = Origin(self);
    Entity* best = nullptr;
    float distance = FLT_MAX;
    for (Entity* node = path->next; node; )
    {
        Vector* position = Origin(node);
        float x = position->x - origin->x;
        float y = position->y - origin->y;
        float z = position->z - origin->z;
        float d = x*x + y*y + z*z;
        if (d < distance)
        {
            best = node;
            distance = d;
        }
        node = node->next;
        if (node == path->next)
            break;
    }
    Vector direction;
    direction.z = 0.f;
    SinCos_1403184D0(self->motor->yaw * 0.017453292f, &direction.y, &direction.x);
    bool forward = _mm_cvtsi128_si32(_mm_cvtsi32_si128(1)) != 0;
    bool result = forward;
    if (Entity* corner = Cast_14119FA5C(best, 0, g_Base_142895798, g_Corner_142899510, 0))
    {
        best = Select_140D75BD0(corner, Origin(self), &direction, &forward);
        result = forward;
    }
    self->navigator->forward = result;
    return best;
}
