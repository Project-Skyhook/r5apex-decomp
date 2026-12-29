// Server script loot nearby pos and script loot nearby player.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
struct Vector { float x, y, z; };
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void GetSurvivalLoot_140C5B200(VM*, u8*, Vector);
extern "C" void CalcAbsolutePosition_140D00790(u8*);

static FORCEINLINE int ArgCount(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}
}

// @decomp va=0x140c7fae0 symbol=ScriptLootNearbyPos_140C7FAE0 status=cleaned name=ScriptLootNearbyPos subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptLootNearbyPos_140C7FAE0(VM* vm)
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
        GetSurvivalLoot_140C5B200(vm, nullptr, *pos);
        result = 1;
    }
    return Finish(vm, result);
}

// @decomp va=0x140c7fb70 symbol=ScriptLootNearbyPlayer_140C7FB70 status=cleaned name=ScriptLootNearbyPlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptLootNearbyPlayer_140C7FB70(VM* vm)
{
    int result;
    if (ArgCount(vm) != 5)
    {
        Error_1408DDB70("Wrong number of arguments for GetSurvivalLootNearbyPlayer. Needs entity player, float distToCheck, bool traceToPlayer, bool sortByDistToPlayer \n");
        result = -1;
    }
    else
    {
        u8* player;
        {
            Value arg = vm->args[1];
            player = arg.type == 0x01000001 ? nullptr :
                static_cast<u8*>(CastType(vm, &arg, &g_entityClass_1423A29D0));
        }
        if (u8(*reinterpret_cast<u32*>(player + 0x230) >> 11) & 1)
            CalcAbsolutePosition_140D00790(player);
        GetSurvivalLoot_140C5B200(vm, player, *reinterpret_cast<const Vector*>(player + 0x450));
        result = 1;
    }
    return Finish(vm, result);
}
