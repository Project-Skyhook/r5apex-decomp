// CIconImage scalar/vector deleting destructor
#include "tier0/platform.h"

extern void SizedDelete(void*, size_t); // 0x14117fcf0

extern "C" const char VTable_1413989B8[];
extern "C" const char VTable_141379F00[];
extern "C" __declspec(dllimport) int DestroyIcon(void*);

struct IconImage
{
    const char* vtable;
    void* icon;
    u8 reserved[0x10];
};

// @decomp va=0x140518dd0 symbol=CIconImage_ScalarDelete_140518DD0 status=cleaned name=CIconImage::`vector deleting destructor' subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CIconImage_ScalarDelete_140518DD0(IconImage* self, u32 flags)
{
    self->vtable = VTable_1413989B8;
    DestroyIcon(self->icon);
    self->vtable = VTable_141379F00;
    if (flags & 1)
        SizedDelete(self, sizeof(IconImage));
    return self;
}
