#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Menu
{
    struct Methods
    {
        void* reserved[0x170 / 8];
        void* (*GetPanel)(Menu*);
    }* methods;
};
extern "C" Menu* GetMenu_1407861B0();
extern "C" void* g_MenuPanel_14D4DCFE8;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void SelectMenu_140786680(Menu*);
}

// @decomp va=0x1407870d0 symbol=CheckCurrentMenu_1407870D0 status=cleaned name=CheckCurrentMenu subsys=client_entities
extern "C" DECOMP_NOINLINE void CheckCurrentMenu_1407870D0()
{
    Menu* menu = GetMenu_1407861B0();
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
