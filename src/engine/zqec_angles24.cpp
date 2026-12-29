// Engine core: normalizes and processes entity angle updates.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Sample { float yaw, time; };

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Sample* m_pMemory;           // +0x00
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
            m_pMemory = (Sample*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Sample*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

struct Client
{
    byte pad[0x2f4];
    float time;
    byte other[0x18cbc - 0x2f8];
    int frame;
    byte reserved[0x18d28 - 0x18cc0];
    TailVector<8> samples;
    float yaw;
};
struct Message
{
    byte pad[0x20];
    bool relative;
    float angles[3];
    int sequence, flags;
};
struct View
{
    struct Methods
    {
        void* slots[56];
        void (*Set)(View*, float*, int, int, int, int);
    }* methods;
};
extern "C" View g_View_1417304E8;
}

// @decomp va=0x14028e600 symbol=ProcessAngles_14028E600 status=cleaned name=ProcessAngles subsys=engine_core
extern "C" bool ProcessAngles_14028E600(Client* __restrict client, Message* msg)
{
    for (int i = 0; i < 3; ++i)
        if (msg->angles[i] > 180.f)
            msg->angles[i] -= 360.f;
    if (msg->relative)
    {
        client->yaw += msg->angles[1];
        Sample sample = { client->yaw, client->time };
        _ReadWriteBarrier();
        int index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(client->samples.m_Size));
        client->samples.ReserveTail(index, 1);
        Sample* dest = client->samples.m_Memory.m_pMemory;
        ++client->samples.m_Size;
        dest[index] = sample;
    }
    else
        g_View_1417304E8.methods->Set(&g_View_1417304E8, msg->angles, 0, msg->sequence, client->frame + 1, msg->flags);
    return true;
}
