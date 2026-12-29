// Reuses or allocates and initializes a CNetChan under the channel critical section.
#include <cstring>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Channel;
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
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Channel** m_pMemory;           // +0x00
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
        if (m_pMemory)
        {
            m_pMemory = (Channel**)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Channel**)VectorAllocatorInstance()->Alloc(nBytes);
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
            m_Memory.EnsureCapacity(_mm_cvtsi128_si64(_mm_cvtsi64_si128(need)));
    }

};

static TailVector<8> g_Channels_160697C40;
extern "C" void* g_Sockets_1666ED2E0[];
extern "C" byte g_ChannelLock_160697C60[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Channel* Find_140264920(int, const void*);
extern "C" void Reset_14025EF70(Channel*, bool);
extern "C" Channel* Init_14025F350(void*);
extern "C" void RemoveSocket_1402647B0(void**);
extern "C" void Setup_14025F8B0(Channel*, int, const void*, const char*, void*);
}

// @decomp va=0x140264c90 symbol=CreateChannel_140264C90 status=cleaned name=NET_CreateNetChannel subsys=engine_core
extern "C" Channel* CreateChannel_140264C90(int socket, const void* addr, const char* name, void* handler, bool force)
{
    Channel* channel;
    if (!force && addr && (channel = Find_140264920(socket, addr)) != nullptr)
        Reset_14025EF70(channel, true);
    else
    {
        void* mem = VectorAllocatorInstance()->Alloc(0x1ac8);
        channel = mem ? Init_14025F350(mem) : nullptr;
        EnterCriticalSection(g_ChannelLock_160697C60);
        auto& list = g_Channels_160697C40;
        int index = list.m_Size;
        list.ReserveTail(index, 1);
        Channel** data = list.m_Memory.m_pMemory;
        ++list.m_Size;
        data[index] = channel;
        LeaveCriticalSection(g_ChannelLock_160697C60);
    }
    if (socket < 4 && g_Sockets_1666ED2E0[socket])
        RemoveSocket_1402647B0(&g_Sockets_1666ED2E0[socket]);
    Setup_14025F8B0(channel, socket, addr, name, handler);
    return channel;
}
