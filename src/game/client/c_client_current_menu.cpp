#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizerCFG- /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Menu
{
    struct Methods
    {
        void* reserved[0x138 / 8];
        bool (*IsVisible)(Menu*);
        void* padding[6];
        void* (*GetPanel)(Menu*);
    }* methods;
};
extern "C" Menu* GetMenu_1407861B0(void*);
extern "C" void* g_MenuPanel_14D4DCFE8;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void SelectMenu_140786680(Menu*);
}

// @decomp va=0x1407870d0 symbol=CheckCurrentMenu_1407870D0 status=cleaned name=CheckCurrentMenu subsys=client_entities
extern "C" DECOMP_NOINLINE void CheckCurrentMenu_1407870D0(void* value)
{
    Menu* menu = GetMenu_1407861B0(value);
    if (!menu)
    {
        Warning_1408DDB70("Not a menu");
        return;
    }
    void* panel = g_MenuPanel_14D4DCFE8;
    if (menu->methods->GetPanel(menu) != panel)
    {
        Warning_1408DDB70("Not a menu");
        return;
    }
    SelectMenu_140786680(menu);
}

namespace
{
struct MenuList { Menu** data; u8 reserved[16]; int count; };
extern "C" MenuList g_Pending_16453B130;
extern "C" bool IsBusy_14092B0E0(void*);
extern "C" void RemoveMenu_1407868B0(Menu*);
}

// @decomp va=0x140786d80 symbol=RemoveCurrentMenu_140786D80 status=cleaned name=RemoveCurrentMenu subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveCurrentMenu_140786D80(void* value)
{
    Menu* menu = GetMenu_1407861B0(value);
    if (!menu)
    {
        Warning_1408DDB70("Not a menu");
        return;
    }
    void* panel = g_MenuPanel_14D4DCFE8;
    if (menu->methods->GetPanel(menu) != panel)
    {
        Warning_1408DDB70("Not a menu");
        return;
    }
    if (!IsBusy_14092B0E0(g_MenuPanel_14D4DCFE8) ||
        menu->methods->IsVisible(menu))
    {
        RemoveMenu_1407868B0(menu);
        return;
    }
    auto& pending = g_Pending_16453B130;
    for (int i = 0; i < pending.count; ++i)
    {
        if (PointerOps::ThroughSimd(pending.data)[i] == menu)
        {
            if (i != -1 && pending.count > 0)
            {
                if (i != pending.count - 1)
                    pending.data[i] = pending.data[pending.count - 1];
                --pending.count;
            }
            return;
        }
    }
}
