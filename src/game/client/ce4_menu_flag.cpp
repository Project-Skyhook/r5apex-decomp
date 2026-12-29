#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SetMenuFlag.
// ---------------------------------------------------------------------------

namespace
{
struct Menu;
struct MenuMethods
{
    void* reserved[0x170 / 8];
    void* (*GetType)(Menu*);
};

struct Menu
{
    MenuMethods* methods;
    byte padding[0x3d1 - sizeof(MenuMethods*)];
    bool flag;
};

extern "C" Menu* GetMenu_1407861B0(ScriptBinding::Value*);
extern "C" void* g_MenuType_14D4DCFE8;
}

// @decomp va=0x140786a40 symbol=SetMenuFlag_140786A40 status=cleaned name=SetMenuFlag subsys=client_entities
extern "C" DECOMP_NOINLINE void SetMenuFlag_140786A40(ScriptBinding::Value* value, bool enabled)
{
    auto* menu = GetMenu_1407861B0(value);
    if (!menu)
        return ScriptBinding::SQ_ReportError_1408DDB70("Not a menu");
    auto* expectedType = g_MenuType_14D4DCFE8;
    if (menu->methods->GetType(menu) != expectedType)
        return ScriptBinding::SQ_ReportError_1408DDB70("Not a menu");
    menu->flag = enabled;
}