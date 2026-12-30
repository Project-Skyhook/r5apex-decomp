#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    struct Methods
    {
        void* pad[40];
        bool (*IsPopup)(Panel*);
        void* pad148[5];
        Panel* (*GetParent)(Panel*);
        void* pad178[(0x5c8 - 0x178) / 8];
        Panel* (*Left)(Panel*);
        Panel* (*Right)(Panel*);
        void (*NavigateTo)(Panel*);
        void (*NavigateFrom)(Panel*);
    }* methods;
    byte reserved[16];
    int direction;
};
extern "C" Panel* GetNavLeft_1404D3BF0(Panel*, int);
extern "C" Panel* GetNavRight_1404D3E40(Panel*, int);
extern "C" Panel* g_NavigationParent_14D4108C8;
extern "C" bool g_DisableNavigation_14D4108BD;
extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_TargetType_14288DC30;
extern "C" void* DynamicCast_14119FA5C(void*, int, void*, void*, int);

template<bool Left>
static FORCEINLINE Panel* Navigate(Panel* self)
{
    Panel* target;
    if (g_DisableNavigation_14D4108BD)
    {
        target = nullptr;
        goto fallback;
    }
    else
    {
        auto lookup = Left ? GetNavLeft_1404D3BF0 : GetNavRight_1404D3E40;
        target = lookup(self, 0);
        if (!self->methods->IsPopup(self) && !target)
        {
            if (!g_NavigationParent_14D4108C8)
                goto checked;
            target = lookup(g_NavigationParent_14D4108C8, 0);
        }
        if (!target)
            goto fallback;
        self->methods->NavigateFrom(self);
        target->direction = Left ? 2 : 3;
        target->methods->NavigateTo(target);
    }

checked:
    _ReadBarrier();
fallback:
    if (!target && DynamicCast_14119FA5C(self->methods->GetParent(self), 0, &g_PanelType_1428825B0, &g_TargetType_14288DC30, 0))
    {
        Panel* parent = self->methods->GetParent(self);
        return Left ? parent->methods->Left(parent) : parent->methods->Right(parent);
    }
    return target;
}
}

// @decomp va=0x1409493e0 symbol=HudNavigateLeft_1409493E0 status=cleaned name=HudNavigateLeft subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Panel* HudNavigateLeft_1409493E0(Panel* self)
{
    return Navigate<true>(self);
}

// @decomp va=0x1409494c0 symbol=HudNavigateRight_1409494C0 status=cleaned name=HudNavigateRight subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Panel* HudNavigateRight_1409494C0(Panel* self)
{
    return Navigate<false>(self);
}
