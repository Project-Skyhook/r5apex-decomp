// Source Engine: Scalar/vector deleting destructors for shared client and weapon systems.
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

extern "C" const char VTable_1413EA028[];
extern "C" void DestroyObject_14083B410(void*);
extern "C" const char VTable_1414B1950[];
extern "C" void DestroyObject_140716530(void*);
extern "C" const char VTable_1415A5588[];

// @decomp va=0x1405aa6e0 symbol=CViewportClientSystem_ScalarDelete_1405AA6E0 status=cleaned name=CViewportClientSystem::`vector deleting destructor' subsys=physics
extern "C" DECOMP_NOINLINE void* CViewportClientSystem_ScalarDelete_1405AA6E0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1413EA028, DestroyObject_14083B410, 8);
}

// @decomp va=0x1405eb560 symbol=CPixelVisibilitySystem_ScalarDelete_1405EB560 status=cleaned name=CPixelVisibilitySystem::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* CPixelVisibilitySystem_ScalarDelete_1405EB560(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1413EA028, DestroyObject_14083B410, 0x18);
}

// @decomp va=0x14084c4c0 symbol=C_DataObjectAccessSystem_ScalarDelete_14084C4C0 status=cleaned name=C_DataObjectAccessSystem::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DataObjectAccessSystem_ScalarDelete_14084C4C0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1413EA028, DestroyObject_14083B410, 0x118);
}

// @decomp va=0x1409dc4a0 symbol=sub_1409dc4a0_ScalarDelete_1409DC4A0 status=cleaned name=WeaponSystem_ScalarDeleteA subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* sub_1409dc4a0_ScalarDelete_1409DC4A0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1414B1950, DestroyObject_140716530, 0xe0);
}

// @decomp va=0x140fa4850 symbol=sub_140fa4850_ScalarDelete_140FA4850 status=cleaned name=WeaponSystem_ScalarDeleteB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* sub_140fa4850_ScalarDelete_140FA4850(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1415A5588, DestroyObject_140716530, 0xe0);
}
