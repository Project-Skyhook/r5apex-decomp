// Source Engine filesystem: CleanupProxies implementation.
#include "tier0/platform.h"

namespace
{
struct Material
{
    byte pad[0x30];
    int count;
    byte pad34[0x24];
    void** proxies;
};

struct Factory
{
    struct Methods
    {
        void* create;
        void (*destroy)(Factory*, void*);
    }* ops;
};
struct System
{
    struct Methods
    {
        void* unused[90];
        Factory* (*getFactory)(System*);
    }* ops;
};

extern "C" System g_MaterialSystem_1635A6540;
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* ops;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

}

// @decomp va=0x1403abee0 symbol=CleanupProxies_1403ABEE0 status=cleaned name=CleanupProxies subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CleanupProxies_1403ABEE0(Material* self)
{
    if (!self->count)
        return;
    auto* factory = g_MaterialSystem_1635A6540.ops->getFactory(&g_MaterialSystem_1635A6540);
    if (!factory)
        return;

    for (int i = self->count - 1; i >= 0; --i)
        factory->ops->destroy(factory, self->proxies[i]);

    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    allocator->ops->free(allocator, self->proxies);
    self->proxies = nullptr;
    self->count = 0;
}
