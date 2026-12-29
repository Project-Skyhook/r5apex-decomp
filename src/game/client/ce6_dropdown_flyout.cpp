#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DropDown_GetFlyoutMenu.
// ---------------------------------------------------------------------------

namespace
{
struct Key;
struct Panel;
struct FlyoutMenu;

struct Button
{
    struct Methods
    {
        void* reserved[317];
        Key* (*GetCommand)(Button*);
    }* methods;
};

struct DropDown
{
    byte pad[0x2d8];
    Button* button;
    byte reserved[8];
    FlyoutMenu* menu;
};

extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" Panel* FindChild_1404C4E20(DropDown*, const char*);
extern "C" FlyoutMenu* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_FlyoutMenuType_14288DDB8[];
}

// @decomp va=0x14093af70 symbol=DropDown_GetFlyoutMenu status=cleaned name=DropDown_GetFlyoutMenu subsys=client_entities
extern "C" DECOMP_NOINLINE FlyoutMenu* DropDown_GetFlyoutMenu(DropDown* panel)
{
    if (!panel->menu)
    {
        if (panel->button && panel->button->methods->GetCommand(panel->button))
        {
            Key* key = panel->button->methods->GetCommand(panel->button);
            const char* command = GetString_140474AE0(key, "command", nullptr);
            panel->menu = DynamicCast_14119FA5C(
                FindChild_1404C4E20(panel, command), 0, g_PanelType_1428825B0, g_FlyoutMenuType_14288DDB8, 0);
        }
    }
    return panel->menu;
}
