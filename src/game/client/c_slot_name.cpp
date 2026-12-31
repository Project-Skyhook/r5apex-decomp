// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" void Report_1408DDB70(const char*, ...);
extern "C" const char g_Empty_141324120[];

// @decomp va=0x14087a750 symbol=GetSlotName_14087A750 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetSlotName_14087A750(const byte* self, u32 index)
{
    if (index <= 1u)
    {
        uintptr_t offset = 0xb30;
        if (index == 1u)
        {
            _ReadBarrier();
            offset = 0xb70;
        }
        const uintptr_t address = offset + reinterpret_cast<uintptr_t>(self);
        if (address)
            return reinterpret_cast<const char*>(address);
    }
    Report_1408DDB70("Given index %d not in range [0,%d).\n", static_cast<s32>(index), 2);
    return g_Empty_141324120;
}
