// @decomp-flags /Od /d2EnsureCallScopeForDebugging-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size);
extern "C" void DestroyObject_1404EF9C0(void* self);

// @decomp va=0x1404ef980 symbol=vgui_TextEntry_ScalarDelete status=cleaned name=vgui::TextEntry::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_TextEntry_ScalarDelete(void* self, unsigned flags)
{
    DestroyObject_1404EF9C0(self);
    if (flags & 1)
        SizedDelete(self, 0x768);
    return self;
}
