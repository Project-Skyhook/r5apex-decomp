// Source Engine vphysics: CPhysicsCollision::vfunc_7 (GetExtreme) implementation.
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
extern "C" void FindVertex_1405932C0(Node*, Trace*, const Vector&, float&, Vector&);
extern "C" Vector g_Origin_167215060;

struct Matrix
{
    float m[3][4];
};

struct Trace
{
    struct Methods { void (*ExtremePoint)(Trace*, const Vector&, Vector&); }* methods;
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
        methods = reinterpret_cast<Methods*>(g_TraceMethods_1413A9A78);
        if (allocation)
            InterlockedPushEntrySList(g_TracePool_1641FECF0, allocation - 16);
    }
};
}

// @decomp va=0x14058cb50 symbol=GetExtreme_14058CB50 status=cleaned name=CPhysicsCollision::vfunc_7 subsys=physics
extern "C" DECOMP_NOINLINE Vector* GetExtreme_14058CB50(void*, Vector* result, Collision* collision,
                                                     const Matrix& matrix, const Vector& direction)
{
    if (!collision)
    {
        *result = Vector{matrix.m[0][3], matrix.m[1][3], matrix.m[2][3]};
        return result;
    }

    Trace trace;
    InitTrace_140591E20(&trace, collision, &matrix);
    if (trace.SelectRoot())
    {
        Vector point;
        ExtremePoint_140592720(&trace, direction, point);
        *result = point;
    }
    else
    {
        Surface* surface = collision->methods->GetSurface(collision);
        float distance = -1000000.0f;
        Node* root = surface->Root();
        Vector best = {g_Origin_167215060.x, g_Origin_167215060.y, g_Origin_167215060.z};
        if (!root->child)
        {
            SelectLedge_140591C10(&trace, reinterpret_cast<byte*>(root) + root->ledge, root->index);
            Vector point;
            trace.methods->ExtremePoint(&trace, direction, point);
            float dot = point.x * direction.x + point.y * direction.y + point.z * direction.z;
            if (dot > -1000000.0f)
            {
                best.x = point.x;
                best.y = point.y;
                best.z = point.z;
            }
        }
        else
        {
            FindVertex_1405932C0(root + 1, &trace, direction, distance, best);
            auto next = reinterpret_cast<Node*>(reinterpret_cast<byte*>(root) + root->child);
            FindVertex_1405932C0(next, &trace, direction, distance, best);
        }
        *result = best;
    }
    return result;
}
