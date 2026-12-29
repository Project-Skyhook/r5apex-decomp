// Server script entity string-pair dispatch helpers.
// @decomp-flags /fp:precise
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" float Entity_StringPair_140B4C980(void*, const char*, const char*);

// @decomp va=0x140d21cb0 symbol=ScriptEntity_StringPair_140D21CB0 status=cleaned name=ScriptEntity_StringPair subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_StringPair_140D21CB0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value* args = vm->args;
    const char* second = args[2].stringObject + 0x40;
    const char* first = args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = Entity_StringPair_140B4C980(entity, first, second);
    return Push(vm, result);
}

extern "C" float Entity_StringPair_140B4C860(void*, const char*, const char*);

// @decomp va=0x140d21d70 symbol=ScriptEntity_StringPair_140D21D70 status=cleaned name=ScriptEntity_StringPair subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_StringPair_140D21D70(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value* args = vm->args;
    const char* second = args[2].stringObject + 0x40;
    const char* first = args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = Entity_StringPair_140B4C860(entity, first, second);
    return Push(vm, result);
}
