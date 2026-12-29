// Source Engine vphysics: ClearResources implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Resource
{
    int size;
    void* data;
};
struct ResourceList
{
    Resource* items;
    byte storage[16];
    int count;

    FORCEINLINE void Clear()
    {
        Resource* end = items + count;
        for (Resource* item = items; item < end; ++item)
        {
            if (item->size)
            {
                void* data = item->data;
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateAllocator_140462930();
                g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
            }
        }
        count = 0;
    }
};
struct Texture
{
    byte state[0xb8];
    int count;
    ResourceList resources;
    ResourceList auxiliary;
};
}

// @decomp va=0x1405a1570 symbol=ClearResources_1405A1570 status=cleaned name=ClearResources subsys=physics
extern "C" DECOMP_NOINLINE void ClearResources_1405A1570(Texture* texture)
{
    texture->count = 0;
    texture->resources.Clear();
    texture->auxiliary.Clear();
}
