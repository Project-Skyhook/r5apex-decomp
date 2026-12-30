// @decomp-ltcg
#define KEYBOARD_BINDING_LOCAL
#include "keyboard_binding_column.h"
#undef KEYBOARD_BINDING_LOCAL

namespace
{
struct Input
{
    struct Methods
    {
        void* pad[0xC8 / 8];
        const char* (*ButtonName)(Input*, int);
    }* methods;
};

struct KeyBindings
{
    struct Methods
    {
        void* pad;
        const char* (*Command)(KeyBindings*, int, int);
    }* methods;
};

extern "C" Input* g_Input_14D40B380;
extern "C" KeyBindings* g_KeyBindings_14D415018;
extern "C" void ClearBindings_1409A0D50(Bindings*, bool);
extern "C" KeyValues* FindBinding_1409A0870(Bindings*, const char*);
extern "C" void ApplyBinding_1409A0AA0(Bindings*, KeyValues*, const char*, int, bool);
}

// @decomp va=0x1409a1370 symbol=PopulateBindings_1409A1370 status=cleaned name=KeyboardBindingsPanel::PopulateAll subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PopulateBindings_1409A1370(Bindings* self)
{
    ClearBindings_1409A0D50(self, false);
    for (int code = 0; code < 309; ++code)
    {
        if (static_cast<unsigned>(code - 115) <= 193)
            continue;
        const char* command = g_KeyBindings_14D415018->methods->Command(g_KeyBindings_14D415018, code, 0);
        if (!command)
            continue;
        KeyValues* item = FindBinding_1409A0870(self, command);
        if (!item)
            continue;

        const char* name = g_Input_14D40B380->methods->ButtonName(g_Input_14D40B380, code);
        bool freeSlot = false;
        for (unsigned j = 0; j < 2; ++j)
        {
            if (!*GetString_140474AE0(item, g_Columns_14131AB00[j], ""))
            {
                freeSlot = true;
                break;
            }
        }
        if (freeSlot)
        {
            int column = BindingColumn_1409A09D0(self, item, code);
            ApplyBinding_1409A0AA0(self, item, name, column, false);
        }
    }
}
