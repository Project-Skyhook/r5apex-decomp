#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Link
{
    int index;
    int value;
    Link* next;
    Link* previous;
};
struct LinkList
{
    float distance;
    int start;
    int end;
    void* cache;
    Link* first;
};
struct Path { byte pad[0x18]; LinkList links; };
struct Waypoint
{
    byte pad[0x10];
    int node;
    byte pad14[0x28 - 0x14];
    Waypoint* next;
};
struct Node
{
    byte pad[0x80];
    int index;
};
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;
    FORCEINLINE Node* At(int index) const
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct NPC { byte pad[0x594]; int team; };
struct Navigator
{
    void* methods;
    NPC* actor;
    byte pad[0x38 - 0x10];
    Network* network;
    Path* path;
};
struct Vector { float x, y, z; };
struct Region
{
    byte pad[8];
    Vector position;
    byte pad14[0x58 - 0x14];
    int teamValues[1];
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        Link* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Region** g_Regions_165DAD7F0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void FreeLink_14117FCF0(Link*, size_t);
extern "C" void ResetNavigationLinks_140F2A220(LinkList*, Link*, float, int, int);
}

// @decomp va=0x140f179c0 symbol=BuildNavigationLinks_140F179C0 status=cleaned name=BuildNavigationLinks subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void BuildNavigationLinks_140F179C0(Navigator* self, Waypoint* waypoint, unsigned flags)
{
    LinkList* list = &self->path->links;
    if (!list)
        return;
    Network* network = self->network;
    int team = 0;
    if (flags & 0x10000)
        team = self->actor->team;
    Vector* previous = nullptr;
    Link* head = nullptr;
    Link* tail = nullptr;
    float distance = 0;
    int index = -1;
    for (; waypoint; waypoint = waypoint->next)
    {
        if (waypoint->node == -1)
            continue;
        Node* node = network->At(waypoint->node);
        if (node->index == index)
            continue;
        index = node->index;
        Allocator* mem = g_Allocator_14D40B538;
        if (!mem)
            g_Allocator_14D40B538 = mem = GetAllocator_140462930();
        Link* link = mem->methods->Allocate(mem, sizeof(Link));
        link->index = node->index;
        Region* region = g_Regions_165DAD7F0[node->index];
        link->value = region->teamValues[team];
        link->next = nullptr;
        if (tail)
        {
            tail->next = link;
            link->previous = tail;
            float x = region->position.x - previous->x;
            float y = region->position.y - previous->y;
            float z = region->position.z - previous->z;
            distance += _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
        }
        else
        {
            head = link;
            link->previous = nullptr;
        }
        tail = link;
        previous = &region->position;
    }
    while (list->first)
    {
        Link* link = list->first;
        list->first = link->next;
        FreeLink_14117FCF0(link, sizeof(Link));
    }
    list->cache = nullptr;
    if (head && tail)
        ResetNavigationLinks_140F2A220(list, head, distance, head->index, tail->index);
}
