// Source Engine vphysics: CreatePair implementation.
#include "tier0/platform.h"
#include <new>
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
        void* slot2;
        void* (*Realloc)(Allocator*, void*, size_t);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Triangle;
struct Vertex
{
    byte reserved[24];
    void* data;
};
struct Edge
{
    Vertex* vertex;
    Triangle* owner;
    Edge *next, *prev;
    byte reserved[24];
    void* data;
    void* tail;

    FORCEINLINE void Init(Edge* forward, Edge* backward, Vertex* point, Triangle* face)
    {
        next = forward;
        prev = backward;
        vertex = point;
        owner = face;
    }
};
extern "C" void* g_TriangleMethods_14139B348[];

struct Triangle
{
    void** methods;
    void* reserved;
    void *next, *prev;
    Triangle* opposite;
    void* link;
    byte flags, state;
    void* data;
    Edge edges[3];
    byte tail[40];

    Triangle()
    {
        methods = g_TriangleMethods_14139B348;
        opposite = nullptr;
        link = next = prev = nullptr;
        flags = state = 0;
        data = nullptr;
        memset(edges, 0, sizeof(edges));
    }

    FORCEINLINE void Bind()
    {
        Edge* edge = edges;
        for (int i = 0; i < 3; ++i)
        {
            edge->data = edge->vertex->data;
            edge = edge->next;
        }
    }
};

static FORCEINLINE Triangle* Create()
{
    auto mem = Memory();
    void* storage = mem->methods->Alloc(mem, sizeof(Triangle));
    return storage ? new (storage) Triangle : nullptr;
}

extern "C" void Link_140550630(Triangle*);
extern "C" void Update_14054E940(Triangle*);
}

// @decomp va=0x140550750 symbol=CreatePair_140550750 status=cleaned name=CreatePair subsys=physics
extern "C" DECOMP_NOINLINE Triangle* CreatePair_140550750(Vertex* a, Vertex* b, Vertex* c)
{
    Triangle* front = Create();
    Triangle* back = Create();
    auto f0 = &front->edges[0];
    auto f1 = &front->edges[1];
    auto f2 = &front->edges[2];
    auto r0 = &back->edges[0];
    auto r1 = &back->edges[1];
    auto r2 = &back->edges[2];
    f0->Init(f1, f2, a, front);
    f1->Init(f2, f0, b, front);
    f2->Init(f0, f1, c, front);
    back->edges[0].next = r2;
    back->edges[0].prev = r1;
    r0->vertex = b;
    back->edges[0].owner = back;
    r1->Init(r0, r2, c, back);
    r2->Init(r1, r0, a, back);
    front->opposite = back;
    back->opposite = front;
    Link_140550630(front);
    Link_140550630(back);
    Update_14054E940(front);
    Update_14054E940(back);
    front->Bind();
    back->Bind();
    return front;
}
