#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Slot
{
    byte pad00[0x190];
    u16 handle;
    byte pad192[0x1];
    bool disabled;
    byte pad194[0x614];
    u64 reserved;
};
struct Movie { Slot slots[10]; };
struct API
{
    struct Methods
    {
        void* pad00[60];
        bool (*Pending)(API*, u16);
        bool (*Busy)(API*, u16);
    }* methods;
};
extern "C" API* g_Api_14D40B2F0;
}

// @decomp va=0x1402b1520 symbol=Bik_IsHandleReady status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool Bik_IsHandleReady(Movie* self, u32 index)
{
    Slot* slot = self->slots + index;

    u16 handle = slot->handle;
    if (handle == 0xffff || self->slots[index].disabled)
        return false;
    auto api = g_Api_14D40B2F0;
    if (api->methods->Busy(api, handle))
        return false;
    api = g_Api_14D40B2F0;
    if (api->methods->Pending(api, slot->handle))
        return false;
    _ReadBarrier();
    return true;
}
