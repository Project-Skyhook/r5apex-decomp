// Collect the hierarchy breadth-first and capture absolute positions.
#include <string.h>
#include "tier0/platform.h"
#include <intrin.h>

namespace PositionList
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

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(m_Memory.m_nAllocationCount + need);
        ++m_Size;
        return elem;
    }
};

struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte gap[0x314 - 0x234];
    u32 child, sibling;
    byte gap2[0x450 - 0x31c];
    Vector origin, angles;
};
struct Entry { Entity* value; u32 serial; byte pad[36]; };
extern "C" Entry entries_14241F1A8[];
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& e = entries_14241F1A8[u16(handle)];
    Entity* value = e.serial == handle >> 16 ? e.value : nullptr;
    return value;
}
struct Snapshot { Entity* entity; Vector origin; };
extern "C" CUtlVector<Snapshot> positions_1423CADC8;
extern "C" int NewEntry_1401B4970(CUtlVector<Snapshot>*);
}
using namespace PositionList;

// @decomp va=0x140d7f6a0 symbol=Gather_140D7F6A0 status=cleaned name=EntityHierarchy_GatherPositions subsys=server_and_world
extern "C" DECOMP_NOINLINE void Gather_140D7F6A0(void*, Entity* entity)
{
    if (!entity)
        return;
    int index = NewEntry_1401B4970(&positions_1423CADC8);
    positions_1423CADC8.m_Memory.m_pMemory[index].entity = entity;
    int i = 0;
    for (;;)
    {
        for (Entity* child = Resolve(entity->child); child; child = Resolve(child->sibling))
        {
            int slot = positions_1423CADC8.AddToTail();
            positions_1423CADC8.m_Memory.m_pMemory[slot].entity = child;
        }
        if (++i >= positions_1423CADC8.m_Size)
            break;
        entity = positions_1423CADC8.m_Memory.m_pMemory[i].entity;
    }
    for (int j = 0; j < positions_1423CADC8.m_Size; ++j)
    {
        Entity* current = positions_1423CADC8.m_Memory.m_pMemory[j].entity;
        if (u8(current->flags >> 11) & 1)
            CalcAbsPosition_140D00790(current);
        positions_1423CADC8.m_Memory.m_pMemory[j].origin = current->origin;
    }
}
