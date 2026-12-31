#include "game/client/menu_lookup.h"
#include "tier0/platform.h"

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
struct ScriptObject;
extern "C" void* g_MenuPanel_14D4DCFE8;
extern "C" void Warning_1408DDB70(const char*, ...);

struct MenuList
{
    Menu** data;
    u8 reserved[16];
    int count;
};
extern "C" MenuList g_Pending_16453B130;
extern "C" bool IsBusy_14092B0E0(void*);
extern "C" s32 AddPendingMenu_1401E97E0(MenuList*, Menu* const*);
extern "C" void Close_140786720(Menu*);
}

// @decomp va=0x140786cd0 symbol=QueueCurrentMenu_140786CD0 status=cleaned name=QueueCurrentMenu subsys=client_entities
extern "C" DECOMP_NOINLINE void QueueCurrentMenu_140786CD0(ScriptObject* arg)
{
    auto* menu = static_cast<Menu*>(FindMenu_1407861B0(arg));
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
    {
        Menu* current;
        *static_cast<Menu* volatile*>(&current) = menu;
        if (IsBusy_14092B0E0(g_MenuPanel_14D4DCFE8))
        {
            int index = -1;
            for (int i = 0; i < g_Pending_16453B130.count; ++i)
            {
                if (g_Pending_16453B130.data[i] == menu)
                {
                    index = i;
                    break;
                }
            }
            if (index == -1)
                AddPendingMenu_1401E97E0(&g_Pending_16453B130, &current);
            return;
        }
    }
    return Close_140786720(menu);
}
