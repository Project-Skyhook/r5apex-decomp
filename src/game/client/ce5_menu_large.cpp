#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptUpdateMenu, ScriptSetMenuFlag, GetSelectedEntity, and 1 more.
// ---------------------------------------------------------------------------

namespace ClientScriptMenu
{
using namespace ScriptBinding;
struct Menu
{
    struct Methods
    {
        void* reserved[0x170 / 8];
        void* (*Type)(Menu*);
    }* methods;
    byte pad[0x3c9];
    bool flag;
    byte padding[0x16];
    void* child;
};

extern "C" Menu* GetMenu_1407861B0(Value*);
extern "C" void UpdateMenu_140786680(Menu*);
extern "C" void* g_MenuType_14D4DCFE8;

static FORCEINLINE bool IsMenu(Menu* menu)
{
    void* expected = g_MenuType_14D4DCFE8;
    return menu->methods->Type(menu) == expected;
}

// @decomp va=0x1407ada20 symbol=ScriptUpdateMenu_1407ADA20 status=cleaned name=ScriptUpdateMenu subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptUpdateMenu_1407ADA20(VM* vm)
{
    Value arg = vm->args[1];
    Menu* menu = GetMenu_1407861B0(arg.type == 0x1000001 ? nullptr : &arg);
    if (!menu)
        SQ_ReportError_1408DDB70("Not a menu");
    else if (!IsMenu(menu))
        SQ_ReportError_1408DDB70("Not a menu");
    else
        UpdateMenu_140786680(menu);
    return Finish(vm, 0);
}

// @decomp va=0x1407adc80 symbol=ScriptSetMenuFlag_1407ADC80 status=cleaned name=ScriptSetMenuFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSetMenuFlag_1407ADC80(VM* vm)
{
    int enabled = vm->args[2].integer;
    Value arg = vm->args[1];
    Menu* menu = GetMenu_1407861B0(arg.type == 0x1000001 ? nullptr : &arg);
    if (!menu)
        SQ_ReportError_1408DDB70("Not a menu");
    else if (!IsMenu(menu))
        SQ_ReportError_1408DDB70("Not a menu");
    else
        menu->flag = enabled != 0;
    return Finish(vm, 0);
}

extern "C" bool g_HasSelection_1422D08D5;
extern "C" int g_Selection_1422D08D0;
extern "C" void** g_EntityList_1421B3FA8;
extern "C" void PushEntity_1405A90B0(VM*, void*);

// @decomp va=0x1407af9f0 symbol=GetSelectedEntity_1407AF9F0 status=cleaned name=GetSelectedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int GetSelectedEntity_1407AF9F0(VM* vm)
{
    using Lookup = void* (*)(void*, int*);
    using Resolve = void* (*)(void*);
    void* entity;
    if (g_HasSelection_1422D08D5)
    {
        int handle = g_Selection_1422D08D0;
        void* entry = reinterpret_cast<Lookup>(g_EntityList_1421B3FA8[3])(&g_EntityList_1421B3FA8, &handle);
        if (entry)
            entity = (*static_cast<Resolve**>(entry))[6](entry);
        else
            entity = nullptr;
    }
    else
        entity = nullptr;
    PushEntity_1405A90B0(vm, entity);
    return Finish(vm, 1);
}

extern "C" u16 FindModel_140771020(const char*, const char*);
extern "C" void* g_Models_14D40B328;

// @decomp va=0x1407b2390 symbol=StreamModelIsResident_1407B2390 status=cleaned name=StreamModelIsResident subsys=client_entities
extern "C" DECOMP_NOINLINE int StreamModelIsResident_1407B2390(VM* vm)
{
    u16 model = FindModel_140771020("StreamModelIsResident", vm->args[1].stringObject + 0x40);
    using Query = bool (*)(void*, int);
    bool resident = model == 0xffff || (*static_cast<Query**>(g_Models_14D40B328))[16](g_Models_14D40B328, model);
    SQ_PushBool_141061CD0(vm, resident);
    return Finish(vm, 1);
}
}
