// Source Engine vphysics: DestroyPartSet implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Part
{
    virtual ~Part();
    byte state[0x70];
};
template<class T>
struct Array
{
    T* base;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (base)
        {
            Memory();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, base);
            base = nullptr;
        }
        capacity = 0;
    }
    FORCEINLINE void Clear()
    {
        count = 0;
        Purge();
        Purge();
    }
};

struct PartSet
{
    void** methods;
    byte data[0x68];
    Array<Part> parts;
    Array<int> indices;
    void** innerMethods;
};

extern "C" void* g_PartSetMethods_1413A9998[];
extern "C" void* g_InnerMethods_1413A9128[];
extern "C" void* g_BaseMethods_1413A9938[];
extern "C" void ReleaseData_1404800A0(void*);
}

// @decomp va=0x14058fb10 symbol=DestroyPartSet_14058FB10 status=cleaned name=DestroyPartSet subsys=physics
extern "C" DECOMP_NOINLINE void DestroyPartSet_14058FB10(PartSet* self)
{
    self->methods = g_PartSetMethods_1413A9998;
    self->innerMethods = g_InnerMethods_1413A9128;
    self->indices.Clear();
    for (s64 i = self->parts.count - 1; i >= 0; --i)
        self->parts.base[i].~Part();
    self->parts.Clear();
    ReleaseData_1404800A0(self->data);
    self->methods = g_BaseMethods_1413A9938;
}
