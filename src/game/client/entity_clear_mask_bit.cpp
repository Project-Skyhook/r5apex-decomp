#include "tier0/platform.h"
#include <intrin.h>
#include <cassert>

namespace
{
struct Entity
{
    u8 pad[0x8bc];
    u32 maskBits8BC;
};

struct MaskListener
{
    using OnClearFn = void (*)(MaskListener*, Entity*);
    OnClearFn* methods;
};

struct ListenerTable
{
    u8 pad[0x18];
    MaskListener* listeners[32];
};

extern "C" ListenerTable g_listeners_142322cd0;
}

// @decomp va=0x14084c500 symbol=Ent_ClearMaskBitAndNotify_14084C500 status=cleaned name=sub_14084c500 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent_ClearMaskBitAndNotify_14084C500(Entity* self, s32 bit)
{
    // Callers pass a bit index in the 32-bit entity mask.
    assert(static_cast<u32>(bit) < 32);
    return [=]() mutable -> void
    {
        u32 mask = self->maskBits8BC;
        if ((mask & (1u << bit)) != 0)
        {
            bool hasListener;
            if (static_cast<u32>(bit) <= 31)
            {
                if (!g_listeners_142322cd0.listeners[bit])
                    goto clear;
                hasListener = true;
            }
            else
                hasListener = false;
            _ReadWriteBarrier();
            if (hasListener)
            {
                MaskListener* listener = g_listeners_142322cd0.listeners[bit];
                listener->methods[3](listener, self);
                mask = self->maskBits8BC;
            }
        clear:
            self->maskBits8BC = mask & ~(1u << bit);
        }
    }();
}
