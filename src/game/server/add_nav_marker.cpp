// @decomp-ltcg
#include "mathlib/vector.h"
#include "tier0/memalloc.h"

namespace
{
struct Item
{
    Vector origin;
    float radius;
    int type;
    int handle;
};
template <typename T, s64 InitCount>
struct MarkerStorage {
    T* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize) {
        if (nGrowSize) {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        } else {
            if (!nAllocationCount) {
                nAllocationCount = InitCount;
            }
            while (nAllocationCount < nNewSize) {
                nAllocationCount *= 2;
            }
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow(s64 num) {
        if (m_nGrowSize < 0) {
            return;
        }
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested) {
            if (nNew == 0 && nAllocationRequested < 0) {
                nNew = -1;
            } else {
                while (nNew < nAllocationRequested) {
                    nNew = (nNew + nAllocationRequested) / 2;
                }
            }
        }
        m_nAllocCount = nNew;
        if (m_pMemory) {
            m_pMemory = static_cast<T*>(MemAlloc_Get()->ReallocImpl(m_pMemory, m_nAllocCount * static_cast<s64>(sizeof(T))));
        } else {
            size_t nBytes = m_nAllocCount * static_cast<s64>(sizeof(T));
            m_pMemory = static_cast<T*>(MemAlloc_Get()->AllocImpl(nBytes));
        }
    }
};

template <typename T, s64 InitCount = 4>
struct MarkerList {
    MarkerStorage<T, InitCount> m_Memory;
    s32 m_Size;
    u32 pad1C;

    FORCEINLINE s32 AddUninitialized() {
        const s32 idx = m_Size;
        s64 need = static_cast<s64>(idx + 1) - m_Memory.m_nAllocCount;
        if (need > 0) {
            m_Memory.Grow(static_cast<s64>(idx + 1));
        }
        m_Size++;
        return idx;
    }

};

struct Owner
{
    byte reserved[64];
    MarkerList<Item,2> list;
};
static_assert(sizeof(Item) == 0x18, "Navigation marker size");
struct Entity
{
    void* methods;
    int handle;
};
}

// @decomp va=0x140f344b0 size=392 symbol=AddNavMarker_140F344B0 status=cleaned name=AddNavMarker subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AddNavMarker_140F344B0(Owner* owner, const Vector& position, float radius, const Entity* entity)
{
    Item marker;
    marker.origin = position;
    marker.radius = radius;
    marker.type = 3;
    marker.handle = entity ? entity->handle : -1;
    const int index = owner->list.AddUninitialized();
    Item& item = owner->list.m_Memory.m_pMemory[index];
    item.origin = marker.origin;
    item.radius = marker.radius;
    item.type = marker.type;
    // Store the entity handle after all other marker fields.
    static_cast<volatile Item&>(item).handle = marker.handle;
}
