// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// CUtlMemory / CUtlVector growth and insertion helpers.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace ParticleOperators
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};



struct Description
{
    u16 name;
    byte reserved[14];
    byte params[1];
};
struct DescriptionList
{
    Description** data;
    size_t count;
};
struct StringTable
{
    byte reserved[24];
    const char** strings;
};
struct Operator
{
    struct Methods
    {
        void* reserved[48];
        void (*Init)(Operator*, Description*);
    }* methods;
};
struct Factory
{
    virtual const char* Name() = 0;
    virtual Operator* Create(byte*) = 0;
};
struct Category
{
    Factory** factories;
    byte pad[16];
    int last;
};
extern "C" Category* g_Categories_14D4E6D68;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void SummarizeParticleOperators_140B115A0(void*, int, const RecordVector<8>*);

// @decomp va=0x140b11360 symbol=CreateParticleOperators_140B11360 status=cleaned name=CreateParticleOperators subsys=particles
extern "C" DECOMP_NOINLINE void CreateParticleOperators_140B11360(void* summary, int category,
    StringTable* strings, DescriptionList* list, RecordVector<8>* output)
{
    Category& group = g_Categories_14D4E6D68[category];
    size_t count = list->count;
    for (size_t i = 0; i != count; ++i)
    {
        Description* desc = list->data[i];
        desc = reinterpret_cast<Description*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(desc))));
        const char* name = strings->strings[desc->name];
        size_t last = group.last;
        size_t j = 0;
        for (;;)
        {
            if (!Compare_140466D30(name, group.factories[j]->Name()))
            {
                Operator* op = group.factories[j]->Create(desc->params);
                op->methods->Init(op, desc);
                *reinterpret_cast<Operator**>(output->AddToTail()) = op;
                break;
            }
            if (j == last)
                break;
            ++j;
        }
    }
    SummarizeParticleOperators_140B115A0(summary, category, output);
}
}
