// Particles: allocates a particle object and registers it in the tracking vector.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace ParticleFactory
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

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" void* Resize_140461330(void*, size_t);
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
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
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

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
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
        size_t bytes = m_nAllocationCount * ElemSize;
        u8* memory = m_pMemory;
        if (memory)
            m_pMemory = (u8*)Resize_140461330(memory, bytes);
        else
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(bytes);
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
            m_Memory.Grow(need);
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};




extern "C" RecordVector<8> g_Objects_165DB2540;
extern "C" byte g_Table_14159C5F0[];
struct Object
{
    void* methods;
    void* owner;
    u64 data[3];
    int count;

    static void* operator new(size_t bytes) noexcept
    {
        return VectorAllocatorInstance()->Alloc(bytes);
    }

    Object()
    {
        methods = g_Table_14159C5F0;
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
        count = 0;
    }
};

// @decomp va=0x140f63990 symbol=CreateParticleObject_140F63990 status=cleaned name=CreateParticleObject subsys=particles
extern "C" DECOMP_NOINLINE Object* CreateParticleObject_140F63990(void* owner)
{
    if (!owner)
        return nullptr;
    Object* object = new Object;
    *reinterpret_cast<Object**>(g_Objects_165DB2540.AddToTail()) = object;
    object->owner = owner;
    using Activate = void(*)(Object*, int);
    (*reinterpret_cast<Activate**>(object))[6](object, 1);
    return object;
}
}
