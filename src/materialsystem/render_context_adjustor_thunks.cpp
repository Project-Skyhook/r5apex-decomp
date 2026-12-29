#include "tier0/platform.h"
#include <intrin.h>

// Secondary interfaces forward the deleting destructor to the owning object.
template<class T>
static FORCEINLINE T* AdjustThis(void* self, u64 offset)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), offset, &base);
    return reinterpret_cast<T*>(base);
}

extern "C" void* ScalarDeletingDtor_1403d2400(void* self, u32 flags); // 0x1403d2400

// @decomp va=0x1403d4eec symbol=CMatRenderContextBase_AdjustDtor_1403d4eec status=cleaned name=CMatRenderContextBase::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void* CMatRenderContextBase_AdjustDtor_1403d4eec(void* self, u32 flags)
{
    return ScalarDeletingDtor_1403d2400(AdjustThis<void>(self, 0x8), flags);
}

extern "C" void* ScalarDeletingDtor_1403d2db0(void* self, u32 flags); // 0x1403d2db0

// @decomp va=0x1403d4ef8 symbol=CMatRenderContext_AdjustDtor_1403d4ef8 status=cleaned name=CMatRenderContext::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void* CMatRenderContext_AdjustDtor_1403d4ef8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1403d2db0(AdjustThis<void>(self, 0x8), flags);
}
