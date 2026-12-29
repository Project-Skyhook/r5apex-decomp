// Source Engine vgui: Frame_Activate implementation.
#include "tier0/platform.h"

namespace
{
struct Frame
{
    struct Methods
    {
        void* (*Handle)(Frame*);
        void* slots0[37];
        void (*SetVisible)(Frame*, bool);
        bool (*IsVisible)(Frame*);
        void* slots1[22];
        void (*SetEnabled)(Frame*, bool);
        void* slots2[203];
        void (*ActivateExisting)(Frame*);
        void* slots3[14];
        bool (*ShouldActivate)(Frame*);
        void (*OnActivated)(Frame*);
    }* methods;
    byte reserved[0x394];
    s8 state;
};
struct Surface
{
    struct Methods
    {
        void* slots0[59];
        void (*SetMinimized)(Surface*, void*, bool);
        void* slots1[18];
        bool (*SupportsFeature)(Surface*, int);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[41];
        void (*MoveToFront)(PanelManager*, void*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" PanelManager* g_PanelManager_14D40B358;
}

// @decomp va=0x1404a5130 symbol=Frame_Activate_1404A5130 status=cleaned name=Frame_Activate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_Activate_1404A5130(Frame* frame)
{
    if ((frame->methods->IsVisible(frame) && !frame->methods->ShouldActivate(frame)) ||
        !g_Surface_14D40B3B0->methods->SupportsFeature(g_Surface_14D40B3B0, 5))
    {
        frame->methods->ActivateExisting(frame);
        return;
    }

    auto manager = g_PanelManager_14D40B358;
    auto managerMethods = manager->methods;
    managerMethods->MoveToFront(manager, frame->methods->Handle(frame));
    auto surface = g_Surface_14D40B3B0;
    auto surfaceMethods = surface->methods;
    surfaceMethods->SetMinimized(surface, frame->methods->Handle(frame), true);
    frame->methods->SetVisible(frame, true);
    frame->methods->SetEnabled(frame, true);
    if (frame->state < 0)
        frame->state &= 0x3f;
    frame->methods->OnActivated(frame);
}

