// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Button;
struct Panel;
struct FlyoutMenu
{
    struct Table { void* slots[0x138 / 8]; bool (*Visible)(FlyoutMenu*); }* methods;
};

struct DropDown
{
    byte pad[0x2d8];
    Button* button;
    byte reserved[8];
    FlyoutMenu* menu;
    char option[0x108];
    void (*opened)(DropDown*, FlyoutMenu*);
};

extern "C" void* SelectOption_14093D530(FlyoutMenu*, const char*);
extern "C" void OpenFlyout_14093BA40(FlyoutMenu*, Button*, void*);
extern "C" void CloseFlyout_14093BD40(FlyoutMenu*, Button*);
extern "C" void SendCommand_14093AB20(DropDown*, const char*);
extern "C" Panel* FindChild_1404C4E20(DropDown*, const char*);
extern "C" FlyoutMenu* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_FlyoutMenuType_14288DDB8[];
}

// @decomp va=0x14093ae70 symbol=ToggleFlyout_14093AE70 status=cleaned name=ToggleFlyout subsys=client_entities
extern "C" DECOMP_NOINLINE void ToggleFlyout_14093AE70(DropDown* panel, const char* command)
{
    if (command)
    {
        panel->menu = DynamicCast_14119FA5C(FindChild_1404C4E20(panel, command),
            0, g_PanelType_1428825B0, g_FlyoutMenuType_14288DDB8, 0);
    }
    if (panel->menu)
    {
        if (!panel->menu->methods->Visible(panel->menu))
        {
            const char* name = panel->option[0] ? panel->option : nullptr;
            void* selected = SelectOption_14093D530(panel->menu, name);
            OpenFlyout_14093BA40(panel->menu, panel->button, selected);
            if (panel->opened)
                panel->opened(panel, panel->menu);
        }
        else
            CloseFlyout_14093BD40(panel->menu, panel->button);
    }
    else if (command)
        SendCommand_14093AB20(panel, command);
}
