// Source Engine vphysics: CPhysicsCollision::vfunc_8 (CollideBounds) implementation.
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Node
{
    int child;
    int ledge;
    byte reserved[19];
    byte index;
};

struct Surface
{
    byte pad[0x20];
    int root;

    FORCEINLINE Node* Root()
    {
        return reinterpret_cast<Node*>(reinterpret_cast<byte*>(this) + root);
    }
};

struct Collision
{
    struct Methods
    {
        void* slots[12];
        Surface* (*GetSurface)(Collision*);
    }* methods;
};

struct Vector
{
    float x, y, z;
};
struct Trace;

extern "C" void* g_TraceMethods_1413A9A78[];
extern "C" byte g_TracePool_1641FECF0[];
extern "C" __declspec(dllimport) void* InterlockedPushEntrySList(void*, void*);
extern "C" void InitTrace_140591E20(Trace*, Collision*, const void*);
extern "C" void SelectLedge_140591C10(Trace*, byte*, int);
extern "C" void ExtremePoint_140592720(Trace*, const Vector&, Vector&);
extern "C" void CollectBounds_140592FC0(Vector&, Vector&, Node*, Trace*);
extern "C" Vector g_MinX_141F0E710, g_MinY_141F0E720, g_MinZ_141F0E730;
extern "C" Vector g_MaxX_141F0E700, g_MaxY_141F0E740, g_MaxZ_141F0E750;

struct Trace
{
    void** methods;
    byte prefix[16];
    Surface* surface;
    void* part;
    byte* ledge;
    byte* allocation;
    byte storage[0x6c0 - 0x38];

    FORCEINLINE bool SelectRoot()
    {
        Node* root = surface->Root();
        if (!root->child)
        {
            SelectLedge_140591C10(this, reinterpret_cast<byte*>(root) + root->ledge, root->index);
            return true;
        }
        ledge = nullptr;
        part = nullptr;
        return false;
    }

    FORCEINLINE ~Trace()
    {
        methods = g_TraceMethods_1413A9A78;
        if (allocation)
            InterlockedPushEntrySList(g_TracePool_1641FECF0, allocation - 16);
    }
};
}

// @decomp va=0x14058c980 symbol=CollideBounds_14058C980 status=cleaned name=CPhysicsCollision::vfunc_8 subsys=physics
extern "C" DECOMP_NOINLINE void CollideBounds_14058C980(void*, Vector& mins, Vector& maxs,
                                                     Collision* collision, const void* transform)
{
    Trace trace;
    InitTrace_140591E20(&trace, collision, transform);
    if (trace.SelectRoot())
    {
        Vector point;
        ExtremePoint_140592720(&trace, g_MinX_141F0E710, point);
        mins.x = point.x;
        ExtremePoint_140592720(&trace, g_MinY_141F0E720, point);
        mins.y = point.y;
        ExtremePoint_140592720(&trace, g_MinZ_141F0E730, point);
        mins.z = point.z;
        ExtremePoint_140592720(&trace, g_MaxX_141F0E700, point);
        maxs.x = point.x;
        ExtremePoint_140592720(&trace, g_MaxY_141F0E740, point);
        maxs.y = point.y;
        ExtremePoint_140592720(&trace, g_MaxZ_141F0E750, point);
        maxs.z = point.z;
    }
    else
    {
        Node* root = collision->methods->GetSurface(collision)->Root();
        mins.x = mins.y = mins.z = FLT_MAX;
        maxs.x = maxs.y = maxs.z = -FLT_MAX;
        CollectBounds_140592FC0(mins, maxs, root, &trace);
    }
}
