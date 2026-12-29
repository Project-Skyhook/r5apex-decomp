// Panel navigation parent-forwarding virtual method
#include "tier0/platform.h"

struct PanelInterface { void** methods; };

// @decomp va=0x1409409d0 symbol=Panel_PassNavigationToParent_Forward status=cleaned name=Panel_PassNavigationToParent::vfunc_189 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Panel_PassNavigationToParent_Forward(PanelInterface* self, void* panel)
{
    using GetParent = PanelInterface* (*)(PanelInterface*);
    using Navigate = void (*)(PanelInterface*, void*);
    auto* parent = reinterpret_cast<GetParent>(self->methods[0x170 / 8])(self);
    reinterpret_cast<Navigate>(parent->methods[0x5e8 / 8])(parent, panel);
}
