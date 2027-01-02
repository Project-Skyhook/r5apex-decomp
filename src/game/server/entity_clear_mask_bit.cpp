#include "tier0/platform.h"
#include <intrin.h>
#include <cassert>

namespace
{
struct Entity
{
    u8 pad[0x22c];
    u32 maskBits22C;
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

extern "C" ListenerTable g_listeners_14238dc70;
}

// @decomp va=0x140bcc1d0 symbol=Ent_ClearMaskBitAndNotify_140BCC1D0 status=cleaned name=sub_140bcc1d0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_ClearMaskBitAndNotify_140BCC1D0(Entity* self, s32 bit)
{
    // Callers pass a bit index in the 32-bit entity mask.
    assert(static_cast<u32>(bit) < 32);
    return [=]() mutable -> void
    {
        u32 mask = self->maskBits22C;
        if ((mask & (1u << bit)) != 0)
        {
            bool hasListener;
            if (static_cast<u32>(bit) <= 31)
            {
                if (!g_listeners_14238dc70.listeners[bit])
                    goto clear;
                hasListener = true;
            }
            else
                hasListener = false;
            _ReadWriteBarrier();
            if (hasListener)
            {
                MaskListener* listener = g_listeners_14238dc70.listeners[bit];
                listener->methods[3](listener, self);
                mask = self->maskBits22C;
            }
        clear:
            self->maskBits22C = mask & ~(1u << bit);
        }
    }();
}
