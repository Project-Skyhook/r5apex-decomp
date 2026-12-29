// Server destroy managed entity arrays.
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
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    int count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Purge()
    {
        count = 0;
        PurgeStorage();
    }

    FORCEINLINE void Shutdown()
    {
        Purge();
        PurgeStorage();
    }
};
extern "C" Vector arrays_165C56A00;
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x140e5de60 symbol=DestroyManagedEntityArrays_140E5DE60 status=cleaned name=DestroyManagedEntityArrays subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyManagedEntityArrays_140E5DE60()
{
    for (int i = 0; i < arrays_165C56A00.count; ++i)
    {
        auto list = static_cast<Vector**>(arrays_165C56A00.elements)[i];
        if (!list)
            continue;
        list->Shutdown();
        Delete_14117FCF0(list, sizeof(Vector));
    }
    arrays_165C56A00.Purge();
}
