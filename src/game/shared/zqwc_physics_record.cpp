// Physics record vector growth and insertion.

#include "tier0/platform.h"

namespace PhysicsRecords
{

struct Vec3
{
    f32 x, y, z;
};

struct PhysicsRecord
{
    u32 first;
    Vec3 second;
    u32 third;
    Vec3 fourth;

    FORCEINLINE PhysicsRecord& operator=(const PhysicsRecord& source)
    {
        first = source.first;
        second = source.second;
        third = source.third;
        fourth = source.fourth;
        return *this;
    }
};
static_assert(sizeof(PhysicsRecord) == 32, "Physics record size");

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" void* UtlRealloc_140461330(void* p, size_t sz);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlMemorySized
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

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
            if (UseDirectRealloc)
                m_pMemory = (u8*)UtlRealloc_140461330(m_pMemory, m_nAllocationCount * ElemSize);
            else
                m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlVectorSized
{
    CUtlMemorySized<ElemSize, UseDirectRealloc> m_Memory; // +0x00
    s32 m_Size;                                           // +0x18

    FORCEINLINE s32 AddToTailRecord(const PhysicsRecord* src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        PhysicsRecord* data = reinterpret_cast<PhysicsRecord*>(m_Memory.m_pMemory);
        m_Size++;
        data[elem] = *src;
        return elem;
    }
};

}
using namespace PhysicsRecords;

// @decomp va=0x140aa6dd0 symbol=AppendPhysicsRecord_140AA6DD0 status=cleaned name=AppendPhysicsRecord subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 AppendPhysicsRecord_140AA6DD0(CUtlVectorSized<32, true>* self, const PhysicsRecord* src) { return self->AddToTailRecord(src); }


