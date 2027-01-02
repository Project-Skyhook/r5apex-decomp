#include "tier0/platform.h"
struct Win32Surface { void** vtable; void** featureMethods; };

// @decomp va=0x140519270 subsys=vgui_and_input status=cleaned symbol=Win32Surface_SupportsFeature_140519270
extern "C" DECOMP_NOINLINE bool Win32Surface_SupportsFeature_140519270(Win32Surface* self, s32 featInput) {
    switch (featInput) {
    case 3:
    case 4:
    case 5:
    case 7:
        return true;
    case 1:
    case 2:
    case 6: {
        using BoolFn = bool (__fastcall*)(void*, int);
        return reinterpret_cast<BoolFn>(self->featureMethods[0xA0 / 8])(&self->featureMethods, featInput);
    }
    default:
        return false;
    }
}
