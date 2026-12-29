#include "tier0/platform.h"
#include <intrin.h>
namespace
{
struct Vector { float x, y, z; };
struct Node { byte pad[0x80]; int region; };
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
        if (count == 0)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Links { float distance; int start; int end; };
struct Navigator { byte pad[0x48]; Links links; };
struct Entity;
struct Pathfinder
{
    void* methods;
    Entity* owner;
    byte pad[0x18];
    Network* network;
    byte pad30[0x128 - 0x30];
    byte context[0x20];
    byte settings[0x20];
};
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45c[0x5c28 - 0x45c];
    Navigator* navigator;
    void* reserved;
    Pathfinder* pathfinder;
};
extern "C" Network* g_Network_14D4ECF30;
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" const Vector* GetPosition_140B38600(Entity*);
extern "C" int FindNode_140F1B700(Network*, Entity*, const Vector*, bool, void*);
extern "C" bool BuildRoute_140F2AD80(int, int, void*, void*, Links*, void*, int);
static FORCEINLINE const Vector* Position(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    return &entity->origin;
}
static FORCEINLINE float Distance(const Vector* a, const Vector* b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
}
}

// @decomp va=0x140f2a2a0 symbol=EstimateRouteLength_140F2A2A0 status=cleaned name=EstimateRouteLength subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float EstimateRouteLength_140F2A2A0(Entity* self, const Vector* goal)
{
    Pathfinder* finder = self->pathfinder;
    int source = FindNode_140F1B700(finder->network, finder->owner, Position(finder->owner), true, nullptr);
    if (source == -1)
        return Distance(goal, Position(self));
    int target = FindNode_140F1B700(finder->network, finder->owner, goal, true, nullptr);
    if (target == -1)
    {
        const Vector* pos = Position(self);
        float y = goal->y;
        float x = goal->x;
        float z = goal->z;
        z -= pos->z;
        x -= pos->x;
        y -= pos->y;
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    }
    int start = g_Network_14D4ECF30->At(source)->region;
    int end = g_Network_14D4ECF30->At(target)->region;
    Links* links = &self->navigator->links;
    if (links->start == start && links->end == end)
        return links->distance;
    if (start != -1 && end != -1 &&
        BuildRoute_140F2AD80(start, end, finder->context, finder->settings, links, nullptr, 0))
        return links->distance;
    return Distance(goal, GetPosition_140B38600(self));
}
