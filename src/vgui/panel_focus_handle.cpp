#include "tier0/platform.h"
#include "vgui/panel_dispatch.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* reserved[20];
        void* (*Focus)(Panel*);
        void* slots[42];
        bool (*IsBlocked)(Panel*);
    };
    Methods* methods;
    byte pad[0x280];
    struct Navigation
    {
        struct VTable
        {
            void* reserved[8];
            Panel* (*Target)(Navigation*);
        }* methods;
    } nav;
};
}

// @decomp va=0x14049fa40 symbol=Panel_GetFocusHandle status=cleaned name=Panel::GetFocusHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_GetFocusHandle(Panel* self)
{
    Panel* target = self->nav.methods->Target(&self->nav);

    auto* selected = PanelDispatch::Receiver(target);
    if (target == self || !target)
        return nullptr;

    auto methods = target->methods;
    if (methods->IsBlocked(selected))
        return nullptr;
    _ReadBarrier();
    void* focus = selected->methods->Focus(selected);
    if (focus)
        return focus;
    return selected->methods->Handle(selected);
}
