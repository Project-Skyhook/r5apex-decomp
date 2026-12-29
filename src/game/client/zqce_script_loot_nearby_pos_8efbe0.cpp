// Client script loot nearby pos and script loot nearby player.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
struct Vector { float x, y, z; };
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void GetSurvivalLoot_1408CB560(VM*, u8*, Vector);

static FORCEINLINE int ArgCount(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}
}

// @decomp va=0x1408efbe0 symbol=ScriptLootNearbyPos_1408EFBE0 status=cleaned name=sub_1408efbe0 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptLootNearbyPos_1408EFBE0(VM* vm)
{
    int result;
    if (ArgCount(vm) != 5)
    {
        Error_1408DDB70("Wrong number of arguments for GetSurvivalLootNearbyPos. Needs vector pos, float distToCheck, bool traceToPos, bool sortByDistToPos \n");
        result = -1;
    }
    else
    {
        const Value& arg = vm->args[1];
        const Vector* pos = arg.type == 0x40000 ? reinterpret_cast<const Vector*>(&arg.type + 1) : nullptr;
        GetSurvivalLoot_1408CB560(vm, nullptr, *pos);
        result = 1;
    }
    return Finish(vm, result);
}
