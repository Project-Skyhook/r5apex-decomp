// Client script bindings testing AI types.
#include "vscript/script_instance.h"

namespace ScriptEntityTests
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;

extern "C" u8* g_aiData_16570C5C0;

static FORCEINLINE u32 AIType(u8* entity)
{
    s64 index = *reinterpret_cast<int*>(entity + 0x1a34);
    return *reinterpret_cast<u32*>(g_aiData_16570C5C0 + 0x1ac8 * index + 0xf8c);
}

}
using namespace ScriptEntityTests;

// @decomp va=0x1408f4b60 symbol=SQ_CheckAIType_1408F4B60 status=cleaned name=sub_1408f4b60 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_CheckAIType_1408F4B60(VM* vm)
{
    Value arg = vm->args[1];
    u8* entity = static_cast<u8*>(CastType(vm, &arg, &g_entityClass_141F30CF0));
    using IsAI = bool (*)(u8*);
    bool matches = entity && (*reinterpret_cast<IsAI**>(entity))[0x598 / 8](entity) &&
        (AIType(entity) - 9 <= 1);
    SQ_PushBool_141061CD0(vm, matches);
    return Finish(vm, 1);
}
