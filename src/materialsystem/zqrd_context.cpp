// Rendering: copies render context state and backing arrays.
// @decomp-ltcg
#include <string.h>

#include "tier0/platform.h"

namespace
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void OutOfMem_140464c60(const char*, ...);

template<class T>
struct Stack
{
    T* data;
    s64 capacity;
    s64 growth;
    int count;
    T* elements;

    FORCEINLINE void Reserve(s64 requested)
    {
        if (capacity < requested)
        {
            if (growth < 0)
                OutOfMem_140464c60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", requested, capacity);
            capacity = requested;
            if (data)
                data = static_cast<T*>(VectorAllocatorInstance()->Realloc(data, capacity * sizeof(T)));
            else
            {
                size_t bytes = capacity * sizeof(T);
                data = static_cast<T*>(VectorAllocatorInstance()->Alloc(bytes));
            }
        }
        elements = data;
    }
};
struct State { byte data[160]; };
struct Plane { float values[4]; };
struct Context
{
    byte prefix[0x18];
    void* target;
    int mode;
    void* material;
    byte parameters[32];
    byte reserved[8];
    Stack<State> states;
    Stack<Plane> planes;
    byte padding[0x50];
    byte active : 1;
    byte reservedFlag : 1;
    byte clipping : 1;
};
extern "C" int PushState_1403D4C30(Stack<State>*, const State*);
extern "C" int PushPlane_1403D4DC0(Stack<Plane>*, const Plane*);
}

// @decomp va=0x1403d2590 symbol=CopyContext_1403D2590 status=cleaned name=CopyContext subsys=rendering
extern "C" DECOMP_NOINLINE void CopyContext_1403D2590(Context* dst, const Context* src)
{
    dst->target = src->target;
    dst->mode = src->mode;
    dst->material = src->material;
    memcpy(dst->parameters, src->parameters, sizeof(dst->parameters));
    dst->active = src->active;
    *reinterpret_cast<volatile int*>(&dst->states.count) = 0;
    dst->states.Reserve(src->states.count);
    for (int i = 0; i < src->states.count; ++i)
        PushState_1403D4C30(&dst->states, &src->states.data[i]);
    dst->planes.count = 0;
    dst->planes.Reserve(src->planes.count);
    for (int i = 0; i < src->planes.count; ++i)
        PushPlane_1403D4DC0(&dst->planes, &src->planes.data[i]);
    dst->clipping = src->clipping;
}
