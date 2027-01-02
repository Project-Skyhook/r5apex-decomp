#include <intrin.h>
#include <algorithm>
#include <functional>
#include "tier0/platform.h"

namespace
{
struct HeapOutput
{
    u64** end;
    u64** limit;
    u64** begin;
};
struct Request
{
    byte state;
    byte flags;
    byte reserved[6];
    unsigned time;
    unsigned size;
};
struct RequestPool
{
    byte reserved0[0x2c];
    unsigned currentTime;
    byte reserved1[0x10];
    Request slots[0x6000];
    byte reserved2[0x198030];
    u16 ready[0x6000];
    size_t count;
};
static_assert(offsetof(RequestPool, slots) == 0x40, "Request slot table");
static_assert(offsetof(RequestPool, ready) == 0x1f8070, "Ready request table");
static_assert(offsetof(RequestPool, count) == 0x204070, "Ready request count");

extern "C" RequestPool g_RequestPool_1660AD140;
}

// @decomp va=0x1401ec170 symbol=GatherReadyRequests_1401EC170 status=cleaned name=GatherReadyRequests subsys=engine_core
extern "C" DECOMP_NOINLINE void GatherReadyRequests_1401EC170(u64*, HeapOutput* output)
{
    RequestPool& pool = g_RequestPool_1660AD140;
    ptrdiff_t processed = 0;
    if (!pool.count)
        return;
    ptrdiff_t cursor = 0;
    do
    {
        const u16 index = pool.ready[cursor];
        const Request& request = pool.slots[index];
        const unsigned age = pool.currentTime - request.time;
        if (age >= 4)
        {
            const unsigned priority = age < 0x3fff ? age : 0x3fff;
            const u64 flags = (static_cast<u64>(request.flags) << 62) ^ (u64(1) << 62);
            const u64 encoded = (static_cast<u64>(priority) << 48) |
                (static_cast<u64>(request.size) << 16) | flags | index;

            u64* end = *output->end;
            u64* limit = *output->limit;

            if (end < limit)
            {
                *end = encoded;
                ++*output->end;
                std::push_heap(*output->begin, *output->end, std::greater<u64>{});
            }
            else if (encoded > **output->begin)
            {
                u64* begin = *output->begin;
                std::pop_heap(begin, *output->limit, std::greater<u64>{});
                (*output->limit)[-1] = encoded;
                std::push_heap(*output->begin, *output->limit, std::greater<u64>{});
            }
        }
        const bool same = index == pool.ready[cursor];
        const int nextProcessed = static_cast<int>(processed) + 1;
        const int processedResult = !same ? static_cast<int>(processed) : nextProcessed;
        processed = processedResult;
        _ReadBarrier();
        if (same) ++cursor;
    } while (static_cast<size_t>(processed) != pool.count);
}
