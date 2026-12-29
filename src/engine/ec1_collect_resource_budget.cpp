// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine engine: CollectResourceRequestsWithinBudget implementation.
#include <algorithm>
#include <functional>
#include <malloc.h>
#include <xmmintrin.h>
#include "tier0/platform.h"

namespace
{
struct ConsoleValue
{
    byte reserved[0x68];
    float real;
    int integer;
};
struct HeapOutput
{
    u64** end;
    u64** limit;
    u64** begin;
};

extern "C" ConsoleValue* g_JobScale_14172E938;
extern "C" ConsoleValue* g_MinJobScale_14172E618;
extern "C" ConsoleValue* g_BudgetOverride_14172E898;
extern "C" ConsoleValue* g_DefaultBudget_14172E758;
extern "C" int g_QueueMode_14C1DF3A4;
extern "C" u64 g_RequestPoolAvailable_1660AD140;
extern "C" byte g_RequestLock_15FA44BC0[];
extern "C" float QuantizeBudget_1411BB900(float);
extern "C" void GatherReadyRequests_1401EC170(u64*, HeapOutput*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}

// @decomp va=0x1401eb9e0 symbol=CollectResourceRequestsWithinBudget_1401EB9E0 status=cleaned name=CollectResourceRequestsWithinBudget subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t CollectResourceRequestsWithinBudget_1401EB9E0(u16* requests, u64* begin)
{
    AcquireSRWLockExclusive(g_RequestLock_15FA44BC0);
    int megs;
    if (g_QueueMode_14C1DF3A4 > 0 && g_BudgetOverride_14172E898->integer >= 0)
        megs = g_BudgetOverride_14172E898->integer;
    else
        megs = g_DefaultBudget_14172E758->integer;

    const float scale = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(g_JobScale_14172E938->real),
        _mm_set_ss(g_MinJobScale_14172E618->real)));
    const u64 budget = static_cast<u64>(QuantizeBudget_1411BB900(static_cast<float>(static_cast<u64>(megs) << 20) * scale));
    begin = static_cast<u64*>(_alloca(32 * sizeof(u64)));
    u64* end = begin;
    u64* limit = begin + 32;
    HeapOutput view{&end, &limit, &begin};
    GatherReadyRequests_1401EC170(begin, &view);
    std::sort_heap(begin, end, std::greater<u64>{});

    u16* output = requests;
    u64 bytes = 0;
    for (u64* item = begin; item != end; ++item)
    {
        const u64 request = *item;
        if (static_cast<s64>(request) >= 0 && g_RequestPoolAvailable_1660AD140 <= bytes + budget)
            break;
        *output++ = static_cast<u16>(request);
        bytes += static_cast<u32>(request >> 16);
    }
    ReleaseSRWLockExclusive(g_RequestLock_15FA44BC0);
    return output - requests;
}


