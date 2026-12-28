// @decomp-flags /d2scheduler-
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
}

extern "C" const char VTable_1413989B8[];
extern "C" const char VTable_141379F00[];
extern "C" __declspec(dllimport) int DestroyIcon(void*);

struct IconImage
{
    const char* vtable;
    void* icon;
    u8 reserved[0x10];
};

// @decomp va=0x140518dd0 symbol=CIconImage_ScalarDelete_140518DD0 status=matched name=CIconImage::`vector deleting destructor' subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CIconImage_ScalarDelete_140518DD0(IconImage* self, u32 flags)
{
    u64 table = Capture(reinterpret_cast<u64>(VTable_1413989B8));
    auto* storage = reinterpret_cast<IconImage*>(Capture(reinterpret_cast<u64>(self)));
    self->vtable = reinterpret_cast<const char*>(table);
    u64 mode = Capture(flags);
    DestroyIcon(self->icon);
    storage->vtable = VTable_141379F00;
    if (mode & 1)
        SizedDelete(storage, sizeof(IconImage));
    return storage;
}
