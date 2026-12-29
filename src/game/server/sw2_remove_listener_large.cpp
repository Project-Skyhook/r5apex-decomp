// Server CEntityListSystem helper: remove entity listener.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
static IMemAlloc* g_pMemAlloc;
}
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

namespace
{
template<class T>
struct Vector
{
    T* data;
    s64 capacity;
    s64 grow;
    int count;
};
struct Listener
{
    void* vtable;
    Vector<void*> entities;
};
extern "C" Listener g_Listener_1423C9FD8;
extern "C" Vector<Listener*> g_Listeners_14279F208;
extern "C" void* Move_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140d38230 symbol=RemoveEntityListener_140D38230 status=cleaned name=CEntityListSystem::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveEntityListener_140D38230(void*)
{
    auto& list = g_Listeners_14279F208;
    int found = -1;
    for (int i = 0; i < list.count; ++i)
    {
        if (list.data[i] == &g_Listener_1423C9FD8)
        {
            found = i;
            break;
        }
    }
    if (found != -1)
    {
        s64 tail = list.count - found - 1;
        if (tail > 0)
            Move_14119E100(list.data + found, list.data + (found + 1), tail * sizeof(Listener*));
        --list.count;
    }
    auto& entities = g_Listener_1423C9FD8.entities;
    entities.count = 0;
    if (entities.grow >= 0)
    {
        if (entities.data)
        {
            MemAlloc()->Free(entities.data);
            entities.data = nullptr;
        }
        entities.capacity = 0;
    }
}
