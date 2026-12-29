// Server script StatusEffect_Stop handler.
#include "vscript/script_instance.h"

namespace ScriptStatusEffect
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;

extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" bool Stop_140C33EC0(void*, int);
}
using namespace ScriptStatusEffect;

// @decomp va=0x140c87620 symbol=SQ_StatusEffect_Stop_140C87620 status=cleaned name=SQ_StatusEffect_Stop subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_StatusEffect_Stop_140C87620(VM* vm)
{
    Value* args = vm->args;
    int index = args[2].type == 0x05000002 ? args[2].integer : int(args[2].number);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    bool result;
    if (!entity)
    {
        ReportError_1408DDB70("%s passed = null ent", "StatusEffect_Stop");
        result = false;
    }
    else if (index == -1)
        result = false;
    else
        result = Stop_140C33EC0(entity, index);
    SQ_PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}
