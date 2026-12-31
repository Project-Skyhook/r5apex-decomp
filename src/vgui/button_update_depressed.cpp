#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<size_t FlagOffset>
struct ButtonLayout
{
    struct Methods
    {
        void* pad00[63];
        bool (*IsEnabled)(ButtonLayout*);
    }* methods;
    byte pad08[FlagOffset - sizeof(void*)];
    u16 flags;
};

using Button = ButtonLayout<0x320>;
using URLButton = ButtonLayout<0x31e>;
static_assert(offsetof(Button, flags) == 0x320, "Button flags offset");
static_assert(offsetof(URLButton, flags) == 0x31e, "URL button flags offset");

template<class T>
static FORCEINLINE void UpdateDepressed(T* button)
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
}

// @decomp va=0x140497cc0 symbol=Button_UpdateDepressed status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_UpdateDepressed(Button* button)
{
    UpdateDepressed(button);
}

// @decomp va=0x1409258d0 symbol=URLButton_UpdateDepressed_1409258D0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_UpdateDepressed_1409258D0(URLButton* button)
{
    UpdateDepressed(button);
}
