#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Button
{
    struct Methods
    {
        void* slots[282];
        bool (*HasBorder)(Button*);
        void* slots2[29];
        void (*SetBorder)(Button*, void*);
    }* methods;
};
struct MenuBar
{
    struct Methods
    {
        void* slots[26];
        int (*GetScheme)(MenuBar*);
    }* methods;
    byte reserved[0x278];
    Button** buttons;
    byte reserved2[0x10];
    int buttonCount;
};
struct Scheme
{
    struct Methods
    {
        void* slots[2];
        void* (*GetBorder)(Scheme*, const char*);
    }* methods;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*Resolve)(SchemeManager*, int);
    }* methods;
};
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
}

// @decomp va=0x1404bb090 symbol=MenuBar_UpdateButtonBorders_1404BB090 status=cleaned name=vgui::MenuBar::vfunc_135 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuBar_UpdateButtonBorders_1404BB090(MenuBar* menu)
{
    auto manager = g_SchemeManager_14D40B3A8;
    auto methods = manager->methods;
    auto scheme = methods->Resolve(manager, menu->methods->GetScheme(menu));
    unsigned __int64 menuLateBits;
    _addcarry_u64(0, reinterpret_cast<unsigned __int64>(menu), 0, &menuLateBits);
    menu = reinterpret_cast<MenuBar*>(menuLateBits);
    for (int i = 0; i < menu->buttonCount; ++i)
    {
        if (!menu->buttons[i]->methods->HasBorder(menu->buttons[i]))
        {
            auto button = menu->buttons[i];
            button->methods->SetBorder(button, nullptr);
        }
        else
        {
            auto button = menu->buttons[i];
            auto buttonMethods = button->methods;
            auto border = scheme->methods->GetBorder(scheme, "ButtonBorder");
            buttonMethods->SetBorder(button, border);
        }
    }
}
