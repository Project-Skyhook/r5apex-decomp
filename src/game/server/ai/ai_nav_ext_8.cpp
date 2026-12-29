// Server AI CAI_Navigator helpers: discard pending waypoints, rebuild pending waypoints, and destroy navigator.
#include "tier0/platform.h"

namespace
{
struct Waypoint
{
    Waypoint* freeNext;
    byte reserved[0x24 - 8];
    unsigned type;
    Waypoint* next;
    Waypoint* previous;
};
extern "C" int g_nLinkedPoolCount;
extern "C" Waypoint* g_pLinkedPoolFreeList;

// Keep the chain release definition visible for register allocation in its callers.
DECOMP_NOINLINE void ReleaseWaypointChain(Waypoint* head)
{
    while (head)
    {
        Waypoint* node = head;
        head = node->next;
        if (head)
            head->previous = node->previous;
        if (node->previous)
            node->previous->next = node->next;
        --g_nLinkedPoolCount;
        node->freeNext = g_pLinkedPoolFreeList;
        g_pLinkedPoolFreeList = node;
    }
}

struct Path
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(Path*, unsigned);
    }* methods;
    byte pad[8];
    Waypoint* head;
};
struct Link
{
    void* data;
    Link* next;
    byte reserved[8];
};
struct Navigator
{
    struct Methods
    {
        void* reserved[11];
        bool (*BuildWaypoints)(Navigator*, Waypoint**);
    }* methods;
    void* actor;
    void* secondaryMethods;
    byte pad[0x40 - 0x18];
    Path* path;
    byte tail[0x58 - 0x48];
    Link* linkTail;
    Link* linkHead;
    Waypoint** pending;
    float updatedAt;
    byte reserved[0x160 - 0x74];
};
struct DebugSetting
{
    byte pad[0x6c];
    int value;
};
struct Globals
{
    byte pad[0x10];
    float time;
};
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" DebugSetting* g_debug_1427C2BA8;
extern "C" Globals* g_globals_14D4EC368;
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Navigator::Methods g_navigatorMethods_141597900;
extern "C" byte g_secondaryMethods_14159AE08[];
extern "C" Navigator::Methods g_baseMethods_141510548;
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void FreeSized_1401B3280(void*, size_t);
}

// @decomp va=0x140f1a030 symbol=DiscardPendingWaypoints_140F1A030 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DiscardPendingWaypoints_140F1A030(Navigator* navigator)
{
    Waypoint** pending = navigator->pending;
    if (pending && *pending && (((*pending)->type - 1) & ~2u))
    {
        ReleaseWaypointChain(*pending);
        *pending = nullptr;
    }
}

// @decomp va=0x140f1a070 symbol=RebuildPendingWaypoints_140F1A070 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RebuildPendingWaypoints_140F1A070(Navigator* navigator)
{
    Waypoint** pending = navigator->pending;
    navigator->updatedAt = -1.0f;
    ReleaseWaypointChain(*pending);
    *pending = nullptr;

    Waypoint* waypoint = navigator->path->head;
    if (waypoint && (!((waypoint->type - 1) & ~2u) || g_debug_1427C2BA8->value))
    {
        if (navigator->methods->BuildWaypoints(navigator, navigator->pending))
            navigator->updatedAt = g_globals_14D4EC368->time;
    }
}

// @decomp va=0x140f0d7c0 symbol=DestroyNavigator_140F0D7C0 status=cleaned name=CAI_Navigator::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Navigator* DestroyNavigator_140F0D7C0(Navigator* navigator, unsigned flags)
{
    navigator->methods = &g_navigatorMethods_141597900;
    navigator->secondaryMethods = g_secondaryMethods_14159AE08;
    Path* path = navigator->path;
    if (path)
        path->methods->Destroy(path, 1);

    Waypoint** pending = navigator->pending;
    ReleaseWaypointChain(*pending);
    *pending = nullptr;
    Delete_14117FCF0(navigator->pending, sizeof(Waypoint*));

    while (navigator->linkHead)
    {
        Link* link = navigator->linkHead;
        navigator->linkHead = link->next;
        Delete_14117FCF0(link, sizeof(Link));
    }
    navigator->linkTail = nullptr;
    navigator->methods = &g_baseMethods_141510548;
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, navigator);
        }
        else
            FreeSized_1401B3280(navigator, sizeof(Navigator));
    }
    return navigator;
}
