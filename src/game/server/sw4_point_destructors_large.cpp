// Server destroy point template and destroy player move constraint.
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
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" void DestroyBase_140CE49C0(void*);
extern "C" void Delete_1401B3280(void*, size_t);

static FORCEINLINE void Release(byte* self, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, self);
        }
        else
            Delete_1401B3280(self, size);
    }
}
}

// @decomp va=0x140e609b0 symbol=DestroyPointTemplate_140E609B0 status=cleaned name=CPointTemplate::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyPointTemplate_140E609B0(byte* self, unsigned flags)
{
    DestroyOutput_140D0D0C0(self + 0xbd0);
    reinterpret_cast<Vector*>(self + 0xbb0)->Shutdown();
    reinterpret_cast<Vector*>(self + 0xb90)->Shutdown();
    DestroyBase_140CE49C0(self);
    Release(self, flags, 0xc00);
    return self;
}

// @decomp va=0x140e60b90 symbol=DestroyPlayerMoveConstraint_140E60B90 status=cleaned name=CPointPlayerMoveConstraint::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyPlayerMoveConstraint_140E60B90(byte* self, unsigned flags)
{
    DestroyOutput_140D0D0C0(self + 0xb40);
    reinterpret_cast<Vector*>(self + 0xb20)->Shutdown();
    DestroyBase_140CE49C0(self);
    Release(self, flags, 0xb70);
    return self;
}
