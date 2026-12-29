#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void Reserved2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void Reserved4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" IMemAlloc* g_Allocator_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

template<typename T>
struct UtlMem
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* a = g_Allocator_14D40B538;
                if (!a)
                {
                    a = CreateGlobalMemAlloc_140462930();
                    g_Allocator_14D40B538 = a;
                }
                a->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct Tree
{
    void* root;
    UtlMem<byte> storage;
    byte reserved[0x10];
};

struct CacheVector
{
    UtlMem<byte> storage;
    int count;
    int padding;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
        storage.Purge();
    }
};

struct ModelCacheResources
{
    const void* methods;
    Tree tree;
    byte lock[0x38];
    CacheVector pending;
    CacheVector objects;
    byte reserved[8];
    CacheVector handles;
};

extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void TreeFreeValues_1401E99F0(Tree*);
extern "C" void PurgeTree_1401E9BB0(Tree*);
extern "C" const byte g_ResourceMethods_141324A78[];
}

// @decomp va=0x1401e39b0 symbol=DestroyModelCacheResources_1401E39B0 status=cleaned name=DestroyModelCacheResources subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyModelCacheResources_1401E39B0(ModelCacheResources* __restrict resources)
{
    resources->handles.Purge();
    resources = reinterpret_cast<ModelCacheResources*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(resources))));
    resources->objects.Purge();
    resources->pending.Purge();
    DeleteCriticalSection(resources->lock);
    TreeFreeValues_1401E99F0(&resources->tree);
    PurgeTree_1401E9BB0(&resources->tree);
    PurgeTree_1401E9BB0(&resources->tree);
    resources->tree.storage.Purge();
    resources->methods = g_ResourceMethods_141324A78;
}
