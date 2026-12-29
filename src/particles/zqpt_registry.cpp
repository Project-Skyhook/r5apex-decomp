// Particles: clears lookup trees and destroys a particle registry.
#include "tier0/platform.h"
#include <stddef.h>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static Allocator* g_pMemAlloc_14D40B538;
extern "C" byte g_Methods_1414F5000[];
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);

struct Storage
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void ReleaseStorage()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->Free(data);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct Vector : Storage
{
    int count;
    FORCEINLINE void Destroy()
    {
        count = 0;
        ReleaseStorage();
        ReleaseStorage();
    }
};

struct Tree
{
    void* compare;
    Storage storage;
    u16 root, count, firstFree, last;
    void* entries;

    FORCEINLINE void Purge()
    {
        firstFree = 0xffff;
        storage.ReleaseStorage();
        last = 0xffff;
        storage.ReleaseStorage();
    }
};

extern "C" void TreeRemoveAll_140C7C840(Tree*);
extern "C" void TreeRemoveAll_140C7C780(Tree*);
extern "C" void TreeRemoveAll_140C7C6C0(Tree*);
extern "C" void TreeRemoveAll_140C7C550(Tree*);

struct Registry
{
    void* reserved;
    void* methods;
    byte pad10[8];
    Vector items;
    byte pad38[8];
    Tree first;
    byte pad70[8];
    Tree second, third, fourth;
    byte pad108[16];
    byte mutex[40];
};
}

// @decomp va=0x140bd56b0 symbol=DestroyRegistry_140BD56B0 status=cleaned name=DestroyRegistry subsys=particles
extern "C" DECOMP_NOINLINE void DestroyRegistry_140BD56B0(Registry* self)
{
    DeleteCriticalSection(self->mutex);
    Tree* pFourth = (Tree*)((byte*)self + offsetof(Registry, fourth));
    TreeRemoveAll_140C7C840(pFourth);
    pFourth->Purge();
    Tree* pThird = (Tree*)((byte*)self + offsetof(Registry, third));
    TreeRemoveAll_140C7C780(pThird);
    pThird->Purge();
    Tree* pSecond = (Tree*)((byte*)self + offsetof(Registry, second));
    TreeRemoveAll_140C7C6C0(pSecond);
    pSecond->Purge();
    Tree* pFirst = (Tree*)((byte*)self + offsetof(Registry, first));
    TreeRemoveAll_140C7C550(pFirst);
    pFirst->Purge();
    self->items.Destroy();
    self->methods = g_Methods_1414F5000;
}
