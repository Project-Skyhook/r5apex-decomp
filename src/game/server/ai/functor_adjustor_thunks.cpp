// Server functor destructor adjustor thunks.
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
struct CDualVTableObj_GR;

extern "C" CDualVTableObj_GR* CMemberFunctor3_ScalarDeletingDtor(CDualVTableObj_GR* self, u32 flags); // 0x140e7da50

// @decomp va=0x140e80e34 symbol=CMemberFunctor3_AdjustDtor_140e80e34 status=cleaned name=CMemberFunctor3::AdjustDtor subsys=ai_and_nav
extern "C" DECOMP_NOINLINE CDualVTableObj_GR* CMemberFunctor3_AdjustDtor_140e80e34(void* self, u32 flags)
{
    return CMemberFunctor3_ScalarDeletingDtor(AdjustThis<CDualVTableObj_GR>(self, 0x10), flags);
}

extern "C" CDualVTableObj_GR* CFunctor3_ScalarDeletingDtor(CDualVTableObj_GR* self, u32 flags);

// @decomp va=0x140d88b34 size=9 symbol=CFunctor3_AdjustDtor_140D88B34 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE CDualVTableObj_GR* CFunctor3_AdjustDtor_140D88B34(void* self, u32 flags)
{
    return CFunctor3_ScalarDeletingDtor(AdjustThis<CDualVTableObj_GR>(self, 0x10), flags);
}
