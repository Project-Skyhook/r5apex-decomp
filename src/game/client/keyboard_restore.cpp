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
        void* pad[0xD0 / 8];
        int (*ButtonCode)(Input*, const char*);
    }* methods;
};

extern "C" Input* g_Input_14D40B380;
extern "C" void ClearBindings_1409A0D50(Bindings*, bool);
extern "C" void LoadBindings_1409A1990(Bindings*, const char*, bool);
extern "C" KeyValues* FindBinding_1409A0870(Bindings*, const char*);
extern "C" void ApplyBinding_1409A0AA0(Bindings*, KeyValues*, const char*, int, bool);

FORCEINLINE void BindKey(Bindings* self, const char* command, const char* name)
{
    if (KeyValues* item = FindBinding_1409A0870(self, command))
    {
        int code = g_Input_14D40B380->methods->ButtonCode(g_Input_14D40B380, name);
        int column = BindingColumn_1409A09D0(self, item, code);
        ApplyBinding_1409A0AA0(self, item, name, column, true);
    }
}
}

// @decomp va=0x1409a18b0 symbol=RestoreBindings_1409A18B0 status=cleaned name=KeyboardBindingsPanel::RestoreDefaults subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RestoreBindings_1409A18B0(Bindings* self)
{
    ClearBindings_1409A0D50(self, true);
    LoadBindings_1409A1990(self, "cfg/config_default_pc.cfg", true);
    BindKey(self, "toggleconsole", "`");
    BindKey(self, "cancelselect", "ESCAPE");
}
