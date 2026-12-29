// @decomp-flags /d2SSAOptimizer-
// Win32 TSF IME edit session refcount and text store bounds helpers
#include "tier0/platform.h"

// @decomp va=0x14039bd10 symbol=ImeEditSession_AddReference status=cleaned name=ImeEditSession::AddRef subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 ImeEditSession_AddReference(u8* self)
{
    return ++*reinterpret_cast<u32*>(self + 0x14);
}

struct Bounds { int left, top, right, bottom; };

// @decomp va=0x14039cfb0 symbol=ImeTextStore_GetBounds status=cleaned name=ImeTextStore::vfunc_5 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ImeTextStore_GetBounds(void*, Bounds* bounds)
{
    if (bounds)
        *bounds = {0, 0, 1, 1};
    return 0;
}
