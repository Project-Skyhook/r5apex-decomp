#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyList.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Create_140462930();
struct Storage
{
    void* memory;
    s64 capacity, growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = Create_140462930();
                g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct List
{
    Storage elements;
    Storage heads;
    byte reserved[0x18];
    u16* owners;
};
extern "C" void ClearSets_1406B38B0(List*);
extern "C" void ClearHeads_1406B7A60(Storage*);
}

// @decomp va=0x14069b460 symbol=DestroyList_14069B460 status=cleaned name=DestroyList subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyList_14069B460(List* self)
{
    ClearSets_1406B38B0(self);
    if (self->owners)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = Create_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, self->owners);
    }
    ClearHeads_1406B7A60(&self->heads);
    self->heads.Purge();
    self->elements.Purge();
}
