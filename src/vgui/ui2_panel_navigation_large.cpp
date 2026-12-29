// Source Engine vgui: NavigateUp, NavigateDown, NavigateLeft, and NavigateRight helpers.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[40];
        bool (*IsPopup)(Panel*);
        void* reserved[146];
        void (*NavigateTo)(Panel*);
        void (*NavigateFrom)(Panel*);
    }* methods;
    byte pad[16];
    int direction;
};
extern "C" bool g_DisableNavigation_14D4108BD;
extern "C" Panel* g_NavigationParent_14D4108C8;
}

extern "C" Panel* GetNavUp_1404D3930(Panel*);

// @decomp va=0x1404d3220 symbol=NavigateUp_1404D3220 status=cleaned name=NavigateUp subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* NavigateUp_1404D3220(Panel* self)
{
    if (g_DisableNavigation_14D4108BD)
        return nullptr;
    Panel* target = GetNavUp_1404D3930(self);
    if (!self->methods->IsPopup(self) && !target && g_NavigationParent_14D4108C8)
        target = GetNavUp_1404D3930(g_NavigationParent_14D4108C8);
    if (target)
    {
        self->methods->NavigateFrom(self);
        target->direction = 0;
        target->methods->NavigateTo(target);
    }
    return target;
}

extern "C" Panel* GetNavDown_1404D3A90(Panel*);

// @decomp va=0x1404d32b0 symbol=NavigateDown_1404D32B0 status=cleaned name=NavigateDown subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* NavigateDown_1404D32B0(Panel* self)
{
    if (g_DisableNavigation_14D4108BD)
        return nullptr;
    Panel* target = GetNavDown_1404D3A90(self);
    if (!self->methods->IsPopup(self) && !target && g_NavigationParent_14D4108C8)
        target = GetNavDown_1404D3A90(g_NavigationParent_14D4108C8);
    if (target)
    {
        self->methods->NavigateFrom(self);
        target->direction = 1;
        target->methods->NavigateTo(target);
    }
    return target;
}

extern "C" Panel* GetNavLeft_1404D3BF0(Panel*, int);

// @decomp va=0x1404d3340 symbol=NavigateLeft_1404D3340 status=cleaned name=NavigateLeft subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* NavigateLeft_1404D3340(Panel* self)
{
    if (g_DisableNavigation_14D4108BD)
        return nullptr;
    Panel* target = GetNavLeft_1404D3BF0(self, 0);
    if (!self->methods->IsPopup(self) && !target && g_NavigationParent_14D4108C8)
        target = GetNavLeft_1404D3BF0(g_NavigationParent_14D4108C8, 0);
    if (target)
    {
        self->methods->NavigateFrom(self);
        target->direction = 2;
        target->methods->NavigateTo(target);
    }
    return target;
}

extern "C" Panel* GetNavRight_1404D3E40(Panel*, int);

// @decomp va=0x1404d33d0 symbol=NavigateRight_1404D33D0 status=cleaned name=NavigateRight subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* NavigateRight_1404D33D0(Panel* self)
{
    if (g_DisableNavigation_14D4108BD)
        return nullptr;
    Panel* target = GetNavRight_1404D3E40(self, 0);
    if (!self->methods->IsPopup(self) && !target && g_NavigationParent_14D4108C8)
        target = GetNavRight_1404D3E40(g_NavigationParent_14D4108C8, 0);
    if (target)
    {
        self->methods->NavigateFrom(self);
        target->direction = 3;
        target->methods->NavigateTo(target);
    }
    return target;
}
