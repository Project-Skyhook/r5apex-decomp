// Source Engine gameui: OptionPanel_SetActiveOption implementation.
#include "tier0/platform.h"

namespace
{
struct DragTarget
{
    struct Methods
    {
        void* reserved;
        void (*OnDragEvent)(DragTarget*, int);
    }* methods;
};

struct OptionPanel
{
    byte reserved[0x150];
    DragTarget* dragTargets[2];
    byte reserved2[0x348];
    int activeOption;
};
}

// @decomp va=0x140948b50 symbol=OptionPanel_SetActiveOption_140948B50 status=cleaned name=OptionPanel_SetActiveOption subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void OptionPanel_SetActiveOption_140948B50(OptionPanel* panel, int option)
{
    if (panel->activeOption == option)
        return;
    panel->activeOption = option;
    auto targets = panel->dragTargets;
    auto remaining = sizeof(panel->dragTargets) / sizeof(panel->dragTargets[0]);
    do
    {
        auto target = *targets;
        if (target)
            target->methods->OnDragEvent(target, 3);
        ++targets;
    } while (--remaining);
}
