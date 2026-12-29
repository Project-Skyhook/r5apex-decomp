// Server CPhysSaveRestoreBlockHandler destructor adjustor thunk.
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

extern "C" void* ScalarDeletingDtor_140bd5670(void* self, u32 flags); // 0x140bd5670

// @decomp va=0x140c929a4 symbol=CPhysSaveRestoreBlockHandler_AdjustDtor_140c929a4 status=cleaned name=CPhysSaveRestoreBlockHandler::AdjustDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPhysSaveRestoreBlockHandler_AdjustDtor_140c929a4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140bd5670(AdjustThis<void>(self, 0x8), flags);
}
