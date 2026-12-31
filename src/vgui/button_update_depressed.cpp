#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Button
{
    struct Methods
    {
        void* pad00[63];
        bool (*IsEnabled)(Button*);
    }* methods;
    byte pad08[0x318];
    u16 flags;
};
}

// @decomp va=0x140497cc0 symbol=Button_UpdateDepressed status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_UpdateDepressed(Button* button)
{
    bool enabled = PointerOps::ThroughCarry(button)->methods->IsEnabled(PointerOps::ThroughCarry(button));
    u16 flags = button->flags;
    bool down;
    if (!enabled)
        down = false;
    else if ((byte(flags >> 2) & 1) != 0)
        down = true;
    else
        down = (byte(flags) & 0x81) == 0x81;
    const u16 cleared = flags & u16(0xfffd);
    flags |= u16(2);
    if (!down)
        flags = cleared;
    button->flags = flags;
}
