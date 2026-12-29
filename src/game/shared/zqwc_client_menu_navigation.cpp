#include "tier0/platform.h"

namespace WeaponMenu
{
struct Panel;
union Method
{
    bool (*check)(Panel*);
    Panel* (*child)(Panel*);
    const char* (*name)(Panel*);
    void (*navigate)(Panel*);
    void (*action)(Panel*, int);
};
struct Panel
{
    Method* methods;
    byte pad[0x10];
    int direction;
    byte extra[0x3c1-0x1c];
    bool disabled;
};
struct Input { void (**methods)(Input*, bool); };
struct Sound { void (**methods)(Sound*, const char*); };
struct Focus { void* (**methods)(Focus*); };
struct Registry { Panel* (**methods)(Registry*, void*, const char*); };

extern "C" Input g_Input_1422D0710;
extern "C" Sound* g_Sound_14D40B3B0;
extern "C" Focus* g_Focus_14D40B3B8;
extern "C" Registry* g_Registry_14D40B358;
extern "C" int g_Handled_14D410874;
extern "C" Panel* g_Parent_14D4108C8;
extern "C" void BaseKey_1404C72B0(Panel*, int);
extern "C" unsigned Key_1402298B0(int);
extern "C" void Back_1407A0010(int);
extern "C" void ResetIdle_1407A1700();
extern "C" Panel* GetNavUp_1404D3930(Panel*);
extern "C" Panel* GetNavDown_1404D3A90(Panel*);
extern "C" Panel* GetNavLeft_1404D3BF0(Panel*, int);
extern "C" Panel* GetNavRight_1404D3E40(Panel*, int);

// @decomp va=0x140a24310 symbol=MenuNavigation_140A24310 status=cleaned name=MenuNavigation subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MenuNavigation_140A24310(Panel* self, int button)
{
    BaseKey_1404C72B0(self, button);
    int key = Key_1402298B0(button);
    if (unsigned(key) <= 107)
        g_Input_1422D0710.methods[0x240/8](&g_Input_1422D0710, false);
    else if (key >= 115 && key <= 308)
        g_Input_1422D0710.methods[0x240/8](&g_Input_1422D0710, true);

    int direction;
    switch (key)
    {
    case 70:
    case 116:
        g_Sound_14D40B3B0->methods[0x338/8](g_Sound_14D40B3B0, "UI_Menu_Back");
        Back_1407A0010(4);
        ResetIdle_1407A1700();
        return;
    case 88: case 243: direction = 0; break;
    case 90: case 245: direction = 1; break;
    case 89: case 246: direction = 2; break;
    case 91: case 244: direction = 3; break;
    default: return;
    }
    if (self->disabled || g_Handled_14D410874)
        return;
    void* focus = g_Focus_14D40B3B8->methods[4](g_Focus_14D40B3B8);
    Registry* registry = g_Registry_14D40B358;
    Panel* panel = registry->methods[0x270/8](registry, focus, self->methods[0x100/8].name(self));
    if (panel && (GetNavUp_1404D3930(panel) || GetNavDown_1404D3A90(panel) ||
        GetNavLeft_1404D3BF0(panel, 0) || GetNavRight_1404D3E40(panel, 0)))
        return;
    g_Handled_14D410874 = 1;
    Panel* parent = g_Parent_14D4108C8;
    if (parent && parent->methods[0x920/8].check(parent))
    {
        parent->direction = direction;
        parent->methods[0x5d8/8].navigate(parent);
        return;
    }
    if (!parent || (!parent->methods[0x140/8].check(parent) && !g_Parent_14D4108C8->methods[0x920/8].check(g_Parent_14D4108C8)))
        parent = self->methods[0x668/8].child(self);
    if (parent)
        parent->methods[0x78/8].action(parent, 0);
}
}
