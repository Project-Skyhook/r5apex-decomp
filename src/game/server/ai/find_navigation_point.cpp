#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

namespace
{
struct Node;
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index)
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Entity
{
    struct Methods
    {
        void* slots[0x4a8/8];
        void (*GetPoint)(Entity*, Vector*);
        void* reserved[(0xb48 - 0x4b0)/8];
        float (*GetRadius)(Entity*);
    }* methods;
    byte pad8[0x230 - 8];
    unsigned flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45c[0x15f4 - 0x45c];
    int hull;
};
struct Navigator
{
    void* methods;
    Entity* owner;
    byte pad[8];
    int mode;
    byte gap[0x38 - 0x1c];
    Network* network;
};
struct Query { void* methods; Entity* owner; };
struct Context { byte pad[0x30]; void* target; };
struct NPC
{
    byte pad[0x5c28];
    Navigator* navigator;
    void* reserved;
    Context* context;
    byte gap[0x5e08 - 0x5c40];
    Query* query;
};
extern "C" void CheckPosCallback_140CA8820();
extern "C" bool Search_140CAA6F0(Query*, void(*)(), Vector*, float, float, int, Vector*);
extern "C" int SearchPoint_140CA9370(Query*, Vector*, Vector*, float, float, Vector*);
extern "C" int SearchNode_140CA8950(Query*, Vector*, Vector*, Vector*, float, float);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" void AI_GetNodePosition_140F29860(Node*, Vector*, int);
}

// @decomp va=0x140ec8370 symbol=FindNavigationPoint_140EC8370 status=cleaned name=FindNavigationPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindNavigationPoint_140EC8370(NPC* self, Vector* start, Entity* target, Vector* result, float range, float limit, int* node)
{
    Vector point;
    int index;
    target->methods->GetPoint(target, &point);
    Query* query = self->query;
    Entity* owner = query->owner;
    float radius = (owner->methods->GetRadius(owner) > 48.f ? owner->methods->GetRadius(owner) : 48.f) * 4.f;
    if (Search_140CAA6F0(query, CheckPosCallback_140CA8820, &point, range, radius, 4, result))
        goto accept;
    if (self->context->target && ((1u << self->navigator->mode) & 0xe1))
    {
        result = PointerOps::ThroughSimd(result);
        bool found = SearchPoint_140CA9370(self->query, start, &point, range, limit, result) != 0;
        *node = -1;
        return found;
    }
    if (u8(target->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(target);
    index = SearchNode_140CA8950(self->query, start, &target->origin, &point, range, limit);
    *node = index;
    if (index != -1)
    {
        Navigator* nav = PointerOps::ThroughCarry(self->navigator);
        int hull = nav->owner->hull;
        Vector position;
        AI_GetNodePosition_140F29860(nav->network->At(index), &position, hull);
        result->x = position.x;
        result->y = position.y;
        result->z = position.z;
        goto accept;
    }
    return false;
accept:
    return true;
}
