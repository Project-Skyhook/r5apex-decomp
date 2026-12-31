// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "tier0/pointer_bits.h"

namespace
{
struct Scheme;
struct Color
{
    u8 r, g, b, a;
};

struct Panel
{
    void** methods;
    byte pad[0xe0 - 8];
    Color color;
};
extern "C" void Panel_ApplySchemeSettings_1404C98C0(Panel*, Scheme*);
}

// @decomp va=0x140483790 symbol=AnalogBar_ApplySchemeSettings_140483790 status=cleaned name=AnalogBar::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnalogBar_ApplySchemeSettings_140483790(Panel* self, Scheme* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(self, scheme);
    const Color color = self->color;
    Color inverse;
    inverse.r = ~color.r;
    auto* panel = PointerOps::ThroughCarry(self);
    inverse.g = ~color.g;
    inverse.b = ~color.b;
    inverse.a = color.a;
    using SetColor = void (*)(Panel*, Color);
    reinterpret_cast<SetColor>(panel->methods[0x210 / 8])(self, inverse);
}
