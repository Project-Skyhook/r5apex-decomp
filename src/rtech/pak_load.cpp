#include <intrin.h>
#include <string.h>
#include "tier0/pointer_bits.h"
#include "pak_request.h"

using namespace PakRequests;

namespace
{
struct HandlePool
{
    unsigned head, tail, stride, capacity;
    byte* records;
    unsigned count;
};
extern "C" HandlePool g_Pool_167D40B50;
struct RequestQueue { u16 read, write; unsigned entries[512]; };
extern "C" RequestQueue g_Queue_167ED7C6C;
extern "C" char* CopyName_1401DBDC0(const char*, void*);

static FORCEINLINE unsigned Allocate(HandlePool& pool)
{
    unsigned long high;
    unsigned bits = _BitScanReverse(&high, pool.capacity - 1) ? high + 1 : 0;
    unsigned mask = (1u << (bits + 1)) - 1;
    unsigned head = pool.head;
    if (head == pool.capacity)
        return ~0u;
    unsigned next = *reinterpret_cast<unsigned*>(pool.records + pool.stride * head);
    unsigned handle = (next & ~mask) | head;
    pool.head = next & mask;
    pool.tail = pool.head == pool.capacity ? pool.capacity : pool.tail;
    ++pool.count;
    return handle;
}
}

// @decomp va=0x140441c60 symbol=LoadPak_140441C60 status=cleaned name=sub_140441c60 subsys=rendering
extern "C" DECOMP_NOINLINE unsigned LoadPak_140441C60(const char* name, void* allocator, int priority, bool async)
{
    AcquireLock();

    unsigned result;
    unsigned handle = Allocate(g_Pool_167D40B50);
    if (handle != ~0u)
    {
        result = handle;
        Request& request = g_Requests_167D40B70[handle & 511];
        request.job = 0;
        request.priority = priority;
        request.handle = handle;
        request.status = 1;
        request.index = 0;
        request.name = CopyName_1401DBDC0(name, allocator);
        request.allocator = allocator;
        request.owner = nullptr;
        memset(request.reserved, 0, sizeof(request.reserved));
        request.resource = nullptr;
        request.asset = -1;
        request.async = async;
        Slot* cursor = request.slots;
        for (int i = 0; i < 2; ++i)
        {
            request.slots[i].offsets[3] = request.slots[i].offsets[2] = request.slots[i].offsets[1] = request.slots[i].offsets[0] = -1;
            cursor->count = 0;
            cursor->data = nullptr;
            ++cursor;
        }
        request.extra = nullptr;
        auto* queueEntries = PointerOps::ThroughCarry(g_Queue_167ED7C6C.entries);
        _ReadWriteBarrier();
        const u32 queueIndex = g_Queue_167ED7C6C.write & 511;
        queueEntries[queueIndex] = handle;
        ++g_Queue_167ED7C6C.write;
    }
    else
        result = ~0u;

    ReleaseLock();
    return result;
}
