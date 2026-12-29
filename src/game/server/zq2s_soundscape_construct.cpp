#include <intrin.h>
// @decomp-flags /volatile:ms
// Initialize the server soundscape and register it once.

#include "tier0/platform.h"

namespace SoundscapeList
{
struct Entity
{
    void* table;
    char pad8[0x63c - 8];
    bool enabled;
    char pad63d[0xb10 - 0x63d];
    void* outputTable;
    int outputFlags;
    char padb1c[12];
    int handle;
    int count;
    char padb30[16];
    void* data;
    union
    {
        struct { int soundscape, index; };
        s64 soundscapeAndIndex;
    };
    char padb50[64];
    int proxy;
    short flags;
};

struct VectorAllocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void Reserved2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void Reserved4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc; // 0x14D40B538
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}


template <size_t ElemSize>
struct TailStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            s64 previous = nNewSize - 1;
            nAllocationCount = previous - previous % nGrowSize + nGrowSize;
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

struct Soundscapes : TailStorage<sizeof(Entity*)>
{
    int count;

    FORCEINLINE int Find(Entity* entity)
    {
        int limit = count;
        auto* memory = m_pMemory;
        if (limit <= 0)
            return -1;
        int i = 0;
        u64 offset = 0;
        do
        {
            if (*reinterpret_cast<Entity**>(memory + offset) == entity)
                return i;
            // Advance the element index and byte offset independently.
            i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(i + 1));
            offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + sizeof(Entity*);
        } while (i < limit);
        return -1;
    }

    FORCEINLINE int Append(Entity* entity)
    {
        s64 index = count;
        int required = count + 1;
        if (required - m_nAllocationCount > 0)
            EnsureCapacity(required);
        ++count;
        reinterpret_cast<Entity**>(m_pMemory)[index] = entity;
        return required;
    }
};

extern Soundscapes list_1427B6ED8;
extern byte vtable_1415653C8[], output_1414DA970[];
extern "C" Entity* ConstructEntity_140CE3770(void*, bool);
}
using namespace SoundscapeList;

// @decomp va=0x140e07bd0 symbol=ConstructSoundscape_140E07BD0 status=cleaned name=ConstructSoundscape subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* ConstructSoundscape_140E07BD0(Entity* self)
{
    ConstructEntity_140CE3770(self, true);
    volatile Entity& fields = *self;
    fields.enabled = false;
    fields.table = vtable_1415653C8;
    fields.outputFlags = 0;
    fields.handle = -1;
    fields.count = 0;
    fields.outputTable = output_1414DA970;
    fields.proxy = -1;
    fields.data = nullptr;
    fields.soundscapeAndIndex = -1;
    fields.flags = 0;

    // The soundscape list uses one-based indices.
    if (list_1427B6ED8.Find(self) == -1)
        fields.index = list_1427B6ED8.Append(self);
    return self;
}
