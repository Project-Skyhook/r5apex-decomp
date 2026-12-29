// Append a record and keep the highest value seen for each active target.
#include "tier0/platform.h"
#include <intrin.h>

namespace ImpactRecords
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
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
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail(void (*Init)(byte*))
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        T* p = &m_Memory.m_pMemory[elem];
        ++m_Size;
        Init(p->data);
        return elem;
    }
};

struct Target
{
    struct Methods { void* pad[7]; bool (*Valid)(Target*); }* methods;
};
struct Source
{
    struct Physics
    {
        struct Methods { void* pad[26]; float (*Strength)(Physics*); }* methods;
    };
    byte pad[0x230];
    u32 flags;
    byte gap[0x3b8 - 0x234];
    Physics* physics;
};
struct Record
{
    Source* source;
    Target* target;
    byte data[128];
    bool active;
};
struct Summary { byte pad[24]; Target* target; float strength; };
struct Owner { byte pad[0x110]; CUtlVector<Record> records; CUtlVector<Summary> summaries; };
extern "C" void Init_140C37840(byte*);
extern "C" void Copy_140D2A440(byte*, const void*);
extern "C" int Add_140D7A8A0(Owner*, Target*, float, const void*, const void*, bool);
}
using namespace ImpactRecords;

// @decomp va=0x140d7a600 symbol=AddRecord_140D7A600 status=cleaned name=PhysicsImpact_AddRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddRecord_140D7A600(Owner* self, Source* source, const void* data, Target* target, bool active, const void* a, const void* b)
{
    byte skip = (byte)source->flags;
    self = (Owner*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self));
    if (skip & 1)
        return;
    int index = self->records.AddToTail(Init_140C37840);
    Record& item = self->records.m_Memory.m_pMemory[index];
    item.source = source;
    Copy_140D2A440(item.data, data);
    item.active = active;
    item.target = target;
    if (target && target->methods->Valid(target))
    {
        if (item.active)
        {
            float strength = source->physics->methods->Strength(source->physics);
            int i = self->summaries.m_Size - 1;
            for (; i >= 0; --i)
                if (self->summaries.m_Memory.m_pMemory[i].target == target)
                    goto found;
        missing:
            Add_140D7A8A0(self, target, strength, a, b, true);
            return;
        found:
            if (i < 0)
                goto missing;
            if (strength > self->summaries.m_Memory.m_pMemory[i].strength)
                self->summaries.m_Memory.m_pMemory[i].strength = strength;
        }
    }
    else
        item.active = false;
}
