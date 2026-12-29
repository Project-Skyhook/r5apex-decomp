// Client script binding querying a boolean property on a menu panel.
#include "vscript/script_numeric.h"

namespace SqMenuBool
{
using namespace ScriptNumeric;

struct SubPanel
{
    void** vtbl;
    bool Query()
    {
        return reinterpret_cast<bool (*)(SubPanel*)>(vtbl[0x138 / 8])(this);
    }
};

struct MenuPanel
{
    u8 pad00[0x3e8];
    SubPanel* sub;
};

extern "C" MenuPanel* FindMenu_1407861B0(Value*);
extern "C" void SQ_PushBool_141061CD0(VM*, bool);
}
using namespace SqMenuBool;

// @decomp va=0x1407ac330 symbol=SQ_MenuQueryBool_1407AC330 status=cleaned name=sub_1407ac330 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_MenuQueryBool_1407AC330(VM* vm)
{
    Value first = vm->args[1];
    MenuPanel* menu = FindMenu_1407861B0(first.type == 0x01000001 ? nullptr : &first);
    bool value;
    if (!menu)
        value = false;
    else if (!menu->sub)
        value = false;
    else
        value = menu->sub->Query();
    SQ_PushBool_141061CD0(vm, value);
    if (!vm->shared->hasError)
        return 1;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
