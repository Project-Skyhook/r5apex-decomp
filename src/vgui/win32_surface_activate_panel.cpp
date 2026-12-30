#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-

namespace
{
struct Panel
{
    struct Methods
    {
        void* pad00[2];
        void** (*GetWindow)(Panel*);
        void* pad18[42];
        Panel* (*GetParent)(Panel*);
    }* methods;
};
extern "C" __declspec(dllimport) void* SetActiveWindow(void*);
}

// @decomp va=0x140516e70 symbol=Win32Surface_ActivateParentWindow status=cleaned subsys=vgui_and_input
extern "C" void Win32Surface_ActivateParentWindow(void*, Panel* panel)
{
    while (panel)
    {
        if (PointerOps::ThroughCarry(panel)->methods->GetWindow(panel))
            break;
        panel = panel->methods->GetParent(panel);
    }

    if (panel && panel->methods->GetWindow(panel))
        SetActiveWindow(*panel->methods->GetWindow(panel));
}
