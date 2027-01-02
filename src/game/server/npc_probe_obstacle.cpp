#include <cassert>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    float LengthSqr() const { return z*z + (x*x + y*y); }
};
struct Physics
{
    struct Methods
    {
        void* pad[7];
        bool (*IsMoveable)(Physics*);
        void* pad2[26 - 8];
        float (*GetMass)(Physics*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* pad[70];
        bool (*IsNPC)(Entity*);
        void* pad2[361 - 71];
        float (*HullWidth)(Entity*);
    }* methods;
    byte pad[0x308 - 8];
    byte moveType;
    byte pad2[0x3b8 - 0x309];
    Physics* physics;
};
struct Navigator
{
    byte pad[0xef];
    bool hasPhysicsObstacle;
    bool ignorePhysics;
    bool ignoreNPCs;
};
struct Motor
{
    byte pad[0xa4];
    Vector velocity;
};
struct NPC : Entity
{
    byte pad[0x5c28 - sizeof(Entity)];
    Navigator* nav;
    byte pad2[0x5c48 - 0x5c30];
    Motor* motor;
};
struct ConVar
{
    byte pad[0x6c];
    int enabled;
};
extern "C" ConVar* g_AvoidNPCs_1427C3BF8;
extern "C" const Vector* GetPosition_140B38600(Entity*);
}

// @decomp va=0x140ebcab0 symbol=ShouldProbeObstacle_140EBCAB0 status=cleaned name=shared_vfunc_ebcab0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ShouldProbeObstacle_140EBCAB0(NPC* npc, Entity* obstacle)
{
    if (obstacle->moveType == 7)
    {
        Physics* physics = obstacle->physics;
        if (physics && physics->methods->IsMoveable(physics) && physics->methods->GetMass(physics) < 80.0f)
        {
            npc->nav->hasPhysicsObstacle = true;
            if (npc->nav->ignorePhysics)
                return false;
        }
    }
    if (obstacle->methods->IsNPC(obstacle))
    {
        if (npc->nav->ignoreNPCs || !g_AvoidNPCs_1427C3BF8->enabled)
            return false;
        NPC* other = obstacle->methods->IsNPC(obstacle) ? static_cast<NPC*>(obstacle) : nullptr;
        assert(other); // The entity type is stable across both queries.
        const Vector& b = other->motor->velocity;
        const Vector& a = npc->motor->velocity;
        if (a.x * b.x + a.y * b.y + a.z * b.z > 0.0f)
        {
            float speed = a.LengthSqr();
            if (b.LengthSqr() >= speed)
                return false;

            const Vector& from = *GetPosition_140B38600(npc);
            const Vector& to = *GetPosition_140B38600(obstacle);
            Vector delta = {to.x - from.x, to.y - from.y, to.z - from.z};
            float width = npc->methods->HullWidth(npc);
            float minDistanceSqr = width * width;
            float xy = delta.x * delta.x + delta.y * delta.y;
            float zz = delta.z * delta.z;
            float distanceSqr = zz + xy;
            if ((speed > minDistanceSqr ? speed : minDistanceSqr) < distanceSqr)
                return false;
        }
    }
    return true;
}
