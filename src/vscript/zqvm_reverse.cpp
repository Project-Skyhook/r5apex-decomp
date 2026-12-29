#include "tier0/platform.h"
#include <intrin.h>

struct SQHashPair
{
    u64 key;
    u64 val;
};

extern "C" SQHashPair g_SQHandleToPtrTable_169689A60[0x2000];

// @decomp va=0x141098920 symbol=SQVM_LookupHandlePtr status=cleaned name=SQVM::LookupHandlePtr subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u64 SQVM_LookupHandlePtr(u64 handle)
{
    u64 key = _mm_cvtsi128_si64(_mm_cvtsi64_si128(handle));
    if (!key)
        return 0;
    u64 base = handle;
    u32 step = 0;
    u32 probe = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u32>(key))) & 0x1fff;
    u32 idx = static_cast<u64>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(probe)));
    while (g_SQHandleToPtrTable_169689A60[probe].key != key)
    {
        ++step;
        probe = static_cast<u32>(base + step) & 0x1fff;
        idx = probe;
    }
    return g_SQHandleToPtrTable_169689A60[idx].val;
}
