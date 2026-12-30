#include "tier0/platform.h"
#include <intrin.h>

extern "C" void* sub_1403b9d30_ScalarDelete_1403B9D30(void* self, unsigned flags);
extern "C" void* CMaterialSystem_ScalarDelete_1403BB2D0(void* self, unsigned flags);

static FORCEINLINE void* OwnerFromInterface(void* iface)
{
    u64 owner;
    _subborrow_u64(0, reinterpret_cast<u64>(iface), 8, &owner);
    return reinterpret_cast<void*>(owner);
}

// @decomp va=0x1403cc458 symbol=QueuedRenderContext_AdjustDelete status=cleaned
extern "C" DECOMP_NOINLINE void* QueuedRenderContext_AdjustDelete(void* iface, unsigned flags)
{
    return sub_1403b9d30_ScalarDelete_1403B9D30(OwnerFromInterface(iface), flags);
}

// @decomp va=0x1403cc514 symbol=MaterialSystem_AdjustDelete status=cleaned
extern "C" DECOMP_NOINLINE void* MaterialSystem_AdjustDelete(void* iface, unsigned flags)
{
    return CMaterialSystem_ScalarDelete_1403BB2D0(OwnerFromInterface(iface), flags);
}
