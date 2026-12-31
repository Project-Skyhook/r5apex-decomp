#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[37];
        void (*Update)(Panel*, int);
    }* methods;
    u8 reserved[0x90];
    u32 flags;
};
}

// @decomp va=0x1404c5090 size=29 status=cleaned name=Panel_UpdateFlags subsys=vgui_and_input symbol=Panel_UpdateFlags_1404C5090
extern "C" DECOMP_NOINLINE void Panel_UpdateFlags_1404C5090(Panel* self)
{
    self->flags |= 1;
    unsigned enable;
    _addcarry_u32(0, 1, 0, &enable);
    _ReadBarrier();
    self->flags &= ~0x40u;
    auto* panel = PointerOps::ThroughCarry(self);
    panel->methods->Update(panel, enable);
}
