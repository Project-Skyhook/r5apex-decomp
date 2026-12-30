#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" void Stringify_14109AED0(VM*, Value*, Value*);
extern "C" void RaiseError_1410833A0(VM*, const char*, ...);
extern "C" u32 FindEmbeddedRui_140722970(const char*);
extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x1407a59f0 symbol=Script_FindEmbeddedRui_1407A59F0 status=cleaned name=Script_FindEmbeddedRui subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_FindEmbeddedRui_1407A59F0(VM* vm)
{
    Value& slot = vm->args[1];
    const char* name = "";
    if (slot.type != 0x8000010)
    {
        Value tmp;
        tmp.tag = 0x1000001;
        tmp.object = nullptr;
        Stringify_14109AED0(vm, &slot, &tmp);
        RaiseError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", tmp.stringObject + 0x40);
        if ((tmp.type & 0x8000000) && --tmp.object->refs == 0)
            tmp.object->Release();
    }
    else
        name = slot.stringObject + 0x40;

    int status;
    u32 id = FindEmbeddedRui_140722970(name);
    if (id == ~0u)
    {
        Warning_1408DDB70("Could not find embedded rui for string \"%s\"\n", name);
        status = -1;
    }
    else
    {
        Value result;
        result.object = reinterpret_cast<RefCounted*>(u64(id));
        result.tag = 0x800;
        PushValue(vm, result);
        status = 1;
    }
    SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        SQ_HandleError_141055B50(shared->errorHandler, vm);
        return -1;
    }
    return status;
}
