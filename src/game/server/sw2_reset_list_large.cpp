// Server CEntityListSystem helper: reset entity list.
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
extern "C" Listener g_Listener_14239EB78;
extern "C" Vector<Listener*> g_Listeners_14279F208;
extern "C" void* Move_14119E100(void*, const void*, size_t);
}


struct ResetHook
{
    virtual void Reserved() = 0;
    virtual void Reset() = 0;
    ResetHook* next;
};
extern "C" ResetHook* g_Head_14D4ECC08;
extern "C" Vector<void*> g_Entities_165C56230;
extern "C" Listener g_Listener_1423A8840;
extern "C" void Reset_140D36900();

static FORCEINLINE void RemoveListener(Listener* listener)
{
    auto& list = g_Listeners_14279F208;
    int found = -1;
    for (int i = 0; i < list.count; ++i)
    {
        if (list.data[i] == listener)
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
}

static FORCEINLINE void Purge(Vector<void*>& entities)
{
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

// @decomp va=0x140d38310 symbol=ResetEntityList_140D38310 status=cleaned name=CEntityListSystem::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetEntityList_140D38310(void*)
{
    RemoveListener(&g_Listener_14239EB78);
    Purge(g_Listener_14239EB78.entities);
    Purge(g_Entities_165C56230);
    RemoveListener(&g_Listener_1423A8840);
    Reset_140D36900();
    for (auto hook = g_Head_14D4ECC08; hook; hook = hook->next)
        hook->Reset();
}
