// Server destroy vector owner.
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
struct VectorOwner
{
    void* methods;
    Vector vectors[3];
};
extern "C" byte g_Methods_1414DA7E0[];
extern "C" byte g_Methods_1414D92F8[];
extern "C" void Unregister_140BBF470(void*);
}

// @decomp va=0x140d76fa0 symbol=DestroyVectorOwner_140D76FA0 status=cleaned name=DestroyVectorOwner subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140D76FA0(VectorOwner* self)
{
    self->vectors[2].Shutdown();
    self->vectors[1].Shutdown();
    self->vectors[0].Shutdown();
    self->methods = g_Methods_1414DA7E0;
    Unregister_140BBF470(self);
    self->methods = g_Methods_1414D92F8;
    Unregister_140BBF470(self);
}
