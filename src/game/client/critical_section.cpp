#include "tier0/platform.h"

extern "C" __declspec(dllimport) int InitializeCriticalSectionEx(void*, unsigned long, unsigned long);

// @decomp va=0x14091d200 symbol=InitializeSection_14091D200 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE int InitializeSection_14091D200(void* lock, unsigned long spin, unsigned long flags)
{
    return InitializeCriticalSectionEx(lock, spin, flags);
}
