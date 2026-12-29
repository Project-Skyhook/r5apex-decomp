// VGUI text control toggle, key filter, and tooltip helpers
#include "tier0/platform.h"
namespace TextMethods
{
struct Panel { void** methods; };
struct Tooltip : Panel { byte state[0x30]; byte flags; };
extern void BaseKey_140499E40(Panel*, int);
}
using namespace TextMethods;

// @decomp va=0x140501d50 symbol=Text_Toggle status=cleaned name=Text_Toggle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Text_Toggle(Panel* self)
{
    auto methods = self->methods;
    bool current = reinterpret_cast<bool (*)(Panel*)>(methods[287])(self);
    reinterpret_cast<void (*)(Panel*, bool)>(methods[321])(self, !current);
}

// @decomp va=0x140501de0 symbol=Text_FilterKey status=cleaned name=Text_FilterKey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Text_FilterKey(Panel* self, int code)
{
    if (code != 64)
        BaseKey_140499E40(self, code);
}

// @decomp va=0x140501ec0 symbol=BaseTooltip_Show status=cleaned name=vgui::BaseTooltip::vfunc_3 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BaseTooltip_Show(Tooltip* self)
{
    auto methods = self->methods;
    self->flags |= 1;
    reinterpret_cast<void (*)(Tooltip*)>(methods[5])(self);
}

// @decomp va=0x140503b90 symbol=TreeNodeText_InvalidateParent status=cleaned name=vgui::TreeNodeText::vfunc_330 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNodeText_InvalidateParent(Panel* self)
{
    auto parent = reinterpret_cast<Panel* (*)(Panel*)>(self->methods[46])(self);
    reinterpret_cast<void (*)(Panel*, bool, bool)>(parent->methods[72])(parent, false, false);
}
