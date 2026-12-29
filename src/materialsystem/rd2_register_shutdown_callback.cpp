// Source Engine materialsystem: RegisterShutdownCallback implementation.
#include "tier0/platform.h"
#include <functional>
#include <new>
#include <string.h>

namespace
{
using Callback = std::function<void()>;
struct Registration
{
    int priority;
    // Initialize the storage before constructing the callback.
    Callback callback = (memset(this, 0, sizeof(Registration)), Callback{});
    Registration* next;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Registration* g_ShutdownCallbacks_14D40B2B0;
}

// @decomp va=0x14043ac50 symbol=RegisterShutdownCallback_14043AC50 status=cleaned name=RegisterShutdownCallback subsys=rendering
extern "C" DECOMP_NOINLINE void RegisterShutdownCallback_14043AC50(void*, Callback callback)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_Allocator_14D40B538 = allocator;
    }

    void* memory = allocator->Allocate(sizeof(Registration));
    Registration* node = memory ? new (memory) Registration : nullptr;
    node->priority = 5000;
    node->callback = callback;
    node->next = nullptr;

    Registration** link = &g_ShutdownCallbacks_14D40B2B0;
    while (link)
    {
        Registration* existing = *link;
        if (!existing || existing->priority > node->priority)
        {
            if (existing)
                node->next = existing;
            *link = node;
            break;
        }
        link = &existing->next;
    }
}

