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
        void* pad178[(0x5b8 - 0x178) / 8];
        Panel* (*Up)(Panel*);
        Panel* (*Down)(Panel*);
        Panel* (*Left)(Panel*);
        Panel* (*Right)(Panel*);
        void (*NavigateTo)(Panel*);
        void (*NavigateFrom)(Panel*);
    }* methods;
    byte reserved[16];
    int direction;
};
extern "C" Panel* GetNavUp_1404D3930(Panel*);
extern "C" Panel* GetNavDown_1404D3A90(Panel*);
extern "C" byte g_ListType_14288DD18;
extern "C" Panel* GetNavLeft_1404D3BF0(Panel*, int);
extern "C" Panel* GetNavRight_1404D3E40(Panel*, int);
extern "C" Panel* g_NavigationParent_14D4108C8;
extern "C" bool g_DisableNavigation_14D4108BD;
extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_TargetType_14288DC30;
extern "C" void* DynamicCast_14119FA5C(void*, int, void*, void*, int);

// Keep the second virtual lookup independent of the first parent cast.
static FORCEINLINE Panel* GetListParent(Panel* panel)
{
    const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(panel));
    Panel* source = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(address));
    return source->methods->GetParent(panel);
}

template<int Direction>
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
        auto lookup = [](Panel* panel, int index)
        {
            if (Direction == 0)
                return GetNavUp_1404D3930(panel);
            if (Direction == 1)
                return GetNavDown_1404D3A90(panel);
            return Direction == 2 ? GetNavLeft_1404D3BF0(panel, index) : GetNavRight_1404D3E40(panel, index);
        };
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
        target->direction = Direction;
        target->methods->NavigateTo(target);
    }

checked:
    _ReadBarrier();
fallback:
    if (target)
        return target;
    if (DynamicCast_14119FA5C(self->methods->GetParent(self), 0,
        &g_PanelType_1428825B0, &g_TargetType_14288DC30, 0))
    {
        _ReadBarrier();
        goto forward;
    }
    _ReadBarrier();
    if (Direction < 2 && DynamicCast_14119FA5C(GetListParent(self), 0,
        &g_PanelType_1428825B0, &g_ListType_14288DD18, 0))
    {
        goto forward;
    }
    return target;

forward:
    {
        Panel* parent = self->methods->GetParent(self);
        if (Direction == 0)
            return parent->methods->Up(parent);
        if (Direction == 1)
            return parent->methods->Down(parent);
        return Direction == 2 ? parent->methods->Left(parent) : parent->methods->Right(parent);
    }
}
}

// @decomp va=0x1409491c0 symbol=HudNavigateUp_1409491C0 status=cleaned name=HudNavigateUp subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Panel* HudNavigateUp_1409491C0(Panel* self)
{
    return Navigate<0>(self);
}

// @decomp va=0x1409492d0 symbol=HudNavigateDown_1409492D0 status=cleaned name=HudNavigateDown subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Panel* HudNavigateDown_1409492D0(Panel* self)
{
    return Navigate<1>(self);
}

// @decomp va=0x1409493e0 symbol=HudNavigateLeft_1409493E0 status=cleaned name=HudNavigateLeft subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Panel* HudNavigateLeft_1409493E0(Panel* self)
{
    return Navigate<2>(self);
}

// @decomp va=0x1409494c0 symbol=HudNavigateRight_1409494C0 status=cleaned name=HudNavigateRight subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Panel* HudNavigateRight_1409494C0(Panel* self)
{
    return Navigate<3>(self);
}
