// Server CAI_AssaultBehavior and CAI_FollowBehavior range checks.
// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"
#include <math.h>

namespace AIBehaviorRange
{
struct Vector { float x, y, z; };
struct NPC
{
    void** methods;
    byte pad[0x228];
    u32 flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    NPC* enemy()
    {
        using GetEnemy = NPC* (*)(NPC*);
        return reinterpret_cast<GetEnemy>(methods[127])(this);
    }
};
struct Handler { void** methods; };
struct Assault
{
    void** methods;
    NPC* owner;
    byte pad[0x30];
    Handler* handler;
    byte pad2[0xa0 - 0x48];
    float radius, alternate, height;
    byte pad3[6];
    bool useAlternate;
};
struct Follow
{
    void** methods;
    NPC* owner;
    byte pad[0x48];
    Vector point;
    byte pad2[0x134 - 0x64];
    float radius;
};
extern void Update_140D00790(NPC*);
extern Vector* Point_140EE0210(Assault*);
}
using namespace AIBehaviorRange;

// @decomp va=0x140ee0df0 symbol=AI_CheckAssaultPoint_140EE0DF0 status=cleaned name=CAI_AssaultBehavior::CheckAssaultPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckAssaultPoint_140EE0DF0(Assault* self, void* arg)
{
    float radius = self->useAlternate ? self->alternate : self->radius;
    auto bound = _mm_max_ss(_mm_set_ss(radius), _mm_set_ss(4.0f));
    NPC* npc = self->owner;
    if (byte(npc->flags >> 11) & 1)
        Update_140D00790(npc);
    float height = self->height;
    radius = _mm_cvtss_f32(_mm_sub_ss(bound, _mm_set_ss(0.1f)));
    auto point = Point_140EE0210(self);
    if (float(fabs(double(npc->origin.z - point->z))) <= height)
    {
        float x = npc->origin.x - point->x;
        float y = npc->origin.y - point->y;
        if (x * x + y * y <= radius * radius)
        {
            using Test = bool (*)(Handler*, void*);
            auto handler = self->handler;
            return reinterpret_cast<Test>(handler->methods[1])(handler, arg);
        }
    }
    return false;
}

// @decomp va=0x140ee2e40 symbol=AI_CheckFollowPoint_140EE2E40 status=cleaned name=CAI_FollowBehavior::CheckFollowPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckFollowPoint_140EE2E40(Follow* self)
{
    if (self->owner->enemy())
    {
        auto enemy = self->owner->enemy();
        if (byte(enemy->flags >> 11) & 1)
            Update_140D00790(enemy);
        float x = enemy->origin.x - self->point.x;
        float y = enemy->origin.y - self->point.y;
        float z = enemy->origin.z - self->point.z;
        if (x * x + y * y + z * z > self->radius * self->radius)
            return false;
    }
    return true;
}
