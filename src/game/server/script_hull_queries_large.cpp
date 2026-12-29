// Server script bindings querying hull bounds and AI network counts.
#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;

struct HullPosition
{
    Position point;
    u8 reserved[0x40 - sizeof(Position)];
};

extern "C" HullPosition g_maxs_1427C2878[];
extern "C" HullPosition g_mins_1427C286C[];
extern "C" Position g_zero_167215060;
extern "C" u8* g_network_14D4ECF30;
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140d25220 symbol=SQ_HullMaxs_140D25220 status=cleaned name=SQ_HullMaxs subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_HullMaxs_140D25220(VM* vm)
{
    int index = IntegerArg(vm->args[1]);
    Position point;
    if (unsigned(index) <= 6)
        point = g_maxs_1427C2878[index].point;
    else
    {
        Error_1408DDB70("Invalid hull type %d", index);
        point = g_zero_167215060;
    }
    return PushVectorResult(vm, &point);
}

// @decomp va=0x140d25320 symbol=SQ_HullMins_140D25320 status=cleaned name=SQ_HullMins subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_HullMins_140D25320(VM* vm)
{
    int index = IntegerArg(vm->args[1]);
    Position point;
    if (unsigned(index) <= 6)
        point = g_mins_1427C286C[index].point;
    else
    {
        Error_1408DDB70("Invalid hull type %d", index);
        point = g_zero_167215060;
    }
    return PushVectorResult(vm, &point);
}

// @decomp va=0x140d25600 symbol=SQ_AINetworkCount_140D25600 status=cleaned name=SQ_AINetworkCount_140D25600 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_AINetworkCount_140D25600(VM* vm)
{
    int count;
    if (!g_network_14D4ECF30)
    {
        Error_1408DDB70("AIN is not loaded yet");
        count = 0;
    }
    else
        count = *reinterpret_cast<int*>(g_network_14D4ECF30 + 0x9c);
    Value result;
    result.object = nullptr;
    result.integer = count;
    result.tag = 0x05000002;
    return Push(vm, result);
}

// @decomp va=0x140d257b0 symbol=SQ_AINetworkCount_140D257B0 status=cleaned name=SQ_AINetworkCount_140D257B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_AINetworkCount_140D257B0(VM* vm)
{
    int count;
    if (!g_network_14D4ECF30)
    {
        Error_1408DDB70("AI Node Network not loaded. Calling this function is not valid at this time, please defer it");
        count = 0;
    }
    else
        count = *reinterpret_cast<int*>(g_network_14D4ECF30 + 0x1050);
    Value result;
    result.object = nullptr;
    result.integer = count;
    result.tag = 0x05000002;
    return Push(vm, result);
}
