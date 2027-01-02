// @decomp-flags /d2SSAOptimizer-
#include "vgui/panel_access.h"
#include "tier0/index_bits.h"

using namespace PanelAccess;

namespace
{
struct BroadcastPanel : Panel
{
    byte pad[0x218];
    void* message;
};
}

// @decomp va=0x1404a06a0 symbol=Panel_BroadcastMessage status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_BroadcastMessage(BroadcastPanel* self)
{
    if (!self->message)
        return;

    auto manager = g_Manager_14D40B358;
    auto methods = manager->methods;
    auto source = self->methods->Handle(self);
    auto dest = self->methods->Handle(self);
    methods->PostMessage(manager, dest, self->message, source);
    for (int i = 0; ; ++i)
    {
        auto* countManager = g_Manager_14D40B358;
        auto* countMethods = countManager->methods;
        const int children = countMethods->ChildCount(countManager, self->methods->Handle(self));
        if (i >= children)
            break;
        const int index = IndexOps::ThroughCarry(i);
        auto* childManager = g_Manager_14D40B358;
        auto* childMethods = childManager->methods;
        auto sender = self->methods->Handle(self);
        auto parent = self->methods->Handle(self);
        auto child = childMethods->Child(childManager, parent, index);
        _ReadBarrier();
        childMethods->PostMessage(childManager, child, self->message, sender);
    }
}
