// Source Engine vscript (codecs/miles): Miles_GetEntityId implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Entity { u8 reserved[0x30]; int id; };
struct Instance { u8 reserved[0x50]; Entity* entity; };
extern "C" int Raise_1410651E0(VM*, const char*);
extern "C" const char InvalidType_1415B5FB8[];
}

// @decomp va=0x141060950 symbol=Miles_GetEntityId_141060950 status=cleaned name=Miles_GetEntityId subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_GetEntityId_141060950(VM* vm)
{
    // The original error path rejoins the getter without a null check.
    Entity* entity = nullptr;
    if (!(vm->args->type & 0x408000))
        Raise_1410651E0(vm, InvalidType_1415B5FB8);
    else
        entity = reinterpret_cast<Instance*>(vm->args->object)->entity;

    Value result;
    result.object = nullptr;
    result.integer = entity->id;
    result.tag = 0x05000002;
    PushValue(vm, result);
    return 1;
}
