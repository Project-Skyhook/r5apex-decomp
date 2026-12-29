// Source Engine engine: ClearLumpPointerVector implementation.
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
struct PointerVector
{
    void** entries;
    byte reserved[16];
    int count;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x1402248b0 symbol=ClearLumpPointerVector_1402248B0 status=cleaned name=ClearLumpPointerVector subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearLumpPointerVector_1402248B0(PointerVector* vector)
{
    ptrdiff_t index = vector->count - 1;
    if (index >= 0)
    {
        do
        {
            void* data = vector->entries[index];
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
        } while (--index >= 0);
    }
    vector->count = 0;
}
