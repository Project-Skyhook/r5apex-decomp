#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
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
        if (!count) return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Entity { byte pad[0x15f4]; int hull; };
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
    struct Methods
    {
        void* reserved[0xe48/8];
        float (*GetLimit)(NPC*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45c[0x5c28 - 0x45c];
    Navigator* navigator;
    void* reserved;
    Context* context;
    byte gap[0x5e08 - 0x5c40];
    Query* query;
};
struct Goal { byte pad[8]; float range; };
extern "C" Vector* GoalPosition_140E06830(Goal*);
extern "C" bool SearchFallback_140CA88B0(Query*, Vector*, float, Vector*);
extern "C" int SearchPoint_140CA9370(Query*, Vector*, Vector*, float, float, Vector*);
extern "C" int SearchNode_140CA8950(Query*, Vector*, Vector*, Vector*, float, float);
extern "C" void CalcAbsPosition_140D00790(NPC*);
extern "C" void GetNodePosition_140F29860(Node*, Vector*, int);
}

// @decomp va=0x140ec88f0 symbol=FindGoalPoint_140EC88F0 status=cleaned name=FindGoalPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindGoalPoint_140EC88F0(NPC* self, Goal* goal, Vector* result, int* node)
{
    float range = goal->range < 120.f ? goal->range : 120.f;
    if (self->context->target && ((1u << self->navigator->mode) & 0xe1))
    {
        if (u8(self->flags >> 11) & 1)
            CalcAbsPosition_140D00790(self);
        Query* query = self->query;
        bool found = SearchPoint_140CA9370(query, &self->origin, GoalPosition_140E06830(goal), range, self->methods->GetLimit(self), result) != 0;
        *node = -1;
        return found;
    }
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
    Query* query = self->query;
    int index = SearchNode_140CA8950(query, &self->origin, GoalPosition_140E06830(goal), GoalPosition_140E06830(goal), range, self->methods->GetLimit(self));
    *node = index;
    if (index != -1)
    {
        Navigator* nav = self->navigator;
        int hull = nav->owner->hull;
        Vector position;
        GetNodePosition_140F29860(nav->network->At(index), &position, hull);
        result->x = position.x;
        result->y = position.y;
        result->z = position.z;
        return true;
    }
    float radius = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(range), _mm_set_ss(60.f)));
    query = self->query;
    return SearchFallback_140CA88B0(query, GoalPosition_140E06830(goal), radius, result);
}
