// Source Engine: Destroys a network string table container and releases its storage.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct StringTableContainer
{
    void* methods;
    byte reserved[8];
    void* storage;
    void* data;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->free(data);
            data = nullptr;
        }
        capacity = 0;
    }
};

extern "C" void* g_ContainerMethods_14132B8D8[];
extern "C" void* g_BaseMethods_14132B600[];
extern "C" void RemoveAllTables_14025EE00(StringTableContainer*);
}

// @decomp va=0x14025e130 symbol=DestroyStringTableContainer_14025E130 status=cleaned name=DestroyStringTableContainer subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyStringTableContainer_14025E130(StringTableContainer* __restrict self)
{
    self->methods = g_ContainerMethods_14132B8D8;
    RemoveAllTables_14025EE00(self);
    self->count = 0;
    self->Purge();
    self->Purge();
    self->methods = g_BaseMethods_14132B600;
}
