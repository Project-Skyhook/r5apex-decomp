// IVP point hash table scalar deleting destructors
#include "tier0/platform.h"
#include <intrin.h>

extern void SizedDelete(void*, size_t); // 0x14117fcf0

namespace
{
// Keep the vtable address, deletion flags and return pointer in separate
// registers as the destructor starts. MSVC folds the zero add into a move.
static FORCEINLINE u64 Capture(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

static FORCEINLINE void* DestroyInstance(void* self, u32 flags, const char* vtable,
                                         void (*destroy)(void*), size_t size)
{
    u64 table = Capture(reinterpret_cast<u64>(vtable));
    u64 mode = Capture(flags);
    *static_cast<const char**>(self) = reinterpret_cast<const char*>(table);
    void* storage = reinterpret_cast<void*>(Capture(reinterpret_cast<u64>(self)));
    destroy(self);
    if (mode & 1)
        SizedDelete(storage, size);
    return storage;
}
}

extern "C" const char VTable_14139B170[];
extern "C" void DestroyObject_14058A400(void*);
extern "C" const char VTable_14139B188[];
extern "C" const char VTable_14139B1A0[];

// @decomp va=0x14054cfb0 symbol=IVP_point_hash_ScalarDelete_14054CFB0 status=cleaned name=IVP_point_hash::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_point_hash_ScalarDelete_14054CFB0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_14139B170, DestroyObject_14058A400, 0x18);
}

// @decomp va=0x14054e770 symbol=IVP_I_FPoint_VHash_ScalarDelete_14054E770 status=cleaned name=IVP_I_FPoint_VHash::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_I_FPoint_VHash_ScalarDelete_14054E770(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_14139B188, DestroyObject_14058A400, 0x18);
}

// @decomp va=0x14054e7d0 symbol=IVP_I_Point_VHash_ScalarDelete_14054E7D0 status=cleaned name=IVP_I_Point_VHash::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_I_Point_VHash_ScalarDelete_14054E7D0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_14139B1A0, DestroyObject_14058A400, 0x18);
}
