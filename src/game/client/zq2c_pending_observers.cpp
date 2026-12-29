// Register pending observers.
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
static FORCEINLINE s64 AllocationSize(s64 value)
{
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(value));
}

struct IMemAlloc
{
    virtual void  Reserved0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  Reserved2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  Reserved4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)Memory()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)Memory()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = AllocationSize((s64)(elem + 1)) - AllocationSize(m_Memory.m_nAllocationCount);
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        ++m_Size;
        return elem;
    }
};

struct Registration
{
    byte reserved[0x10];
    CUtlVector<void*> observers;
};

struct Node
{
    int left, right;
    byte reserved[8];
    void* key;
    Registration* registration;
};

extern "C"
{
    extern bool (*g_Less_142323380)(void* const*, void* const*);
    extern Node* g_Nodes_142323388;
    extern int g_Root_1423233A0;
    struct PendingObserver
    {
        void* key;
        void* observer;
        PendingObserver* next;
    };
    extern PendingObserver* g_PendingObservers_14D4150E8;
}

static DECOMP_NOINLINE Node* TreeLinks_140901340(void*, int index)
{
    static Node nil = {-1, -1};
    return index == -1 ? &nil : &g_Nodes_142323388[index];
}

}

// @decomp va=0x1406de580 symbol=AddPendingObservers_1406DE580 status=cleaned name=AddPendingObservers subsys=client_entities
extern "C" DECOMP_NOINLINE void AddPendingObservers_1406DE580()
{
    for (auto* pending = g_PendingObservers_14D4150E8; pending; pending = pending->next)
    {
        void* key = pending->key;
        void* observer = pending->observer;
        if (!key)
            continue;
        struct Lookup
        {
            void* key;
            Registration* registration;
        } lookup;
        lookup.key = key;
        int index = g_Root_1423233A0;
        if (index == -1)
            continue;
        ptrdiff_t previous;
        do
        {
            previous = index;
            if (g_Less_142323380(&lookup.key, &g_Nodes_142323388[index].key))
            {
                index = TreeLinks_140901340(nullptr, index)->left;
                continue;
            }
            if (!g_Less_142323380(&g_Nodes_142323388[previous].key, &lookup.key))
                goto found;
            index = TreeLinks_140901340(nullptr, index)->right;
        } while (index != -1);
        continue;

    found:
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(index)) != -1)
        {
            Registration* registration = g_Nodes_142323388[previous].registration;
            auto& vector = registration->observers;
            int found = -1;
            for (int i = 0; i < vector.m_Size; ++i)
            {
                if (vector.m_Memory.m_pMemory[i] == observer)
                {
                    found = i;
                    break;
                }
            }
            if (found >= 0)
                continue;
            const int slot = vector.AddToTail();
            vector.m_Memory.m_pMemory[slot] = observer;
        }
    }
}
