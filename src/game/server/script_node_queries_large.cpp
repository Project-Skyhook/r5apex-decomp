// Server script bindings querying AI navigation node positions and counts.
#include "game/shared/script_vector_getters.h"

namespace ScriptNodeQueries
{
using namespace ScriptVector;
struct Node
{
    Position position;
    u8 reserved[8];
};
struct Network
{
    u8 reserved[0x1048];
    Node* nodes;
    int count;
};
extern "C" Network* g_network_14D4ECF30;
extern "C" Position g_zero_167215060;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int Query_140CB5540(const Position*, int, int);
extern "C" int Query_140CB5420(const Position*, const Position*, float, float, float, float, int, int);
extern "C" int Query_140CB51C0(const Position*);
}
using namespace ScriptNodeQueries;

// @decomp va=0x140d25860 symbol=SQ_GetScriptNodePosition_140D25860 status=cleaned name=SQ_GetScriptNodePosition subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetScriptNodePosition_140D25860(VM* vm)
{
    int index = IntegerArg(vm->args[1]);
    Position point;
    if (index >= 0 && index < g_network_14D4ECF30->count)
        point = g_network_14D4ECF30->nodes[index].position;
    else
    {
        Error_1408DDB70("%d is not a valid index into the array of AI Script Nodes. Must be in interval [ 0, %d )",
            index, g_network_14D4ECF30->count);
        point = g_zero_167215060;
    }
    return PushVectorResult(vm, &point);
}

// @decomp va=0x140d25980 symbol=SQ_QueryNodes_140D25980 status=cleaned name=SQ_QueryNodes_140D25980 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryNodes_140D25980(VM* vm)
{
    Value* args = vm->args;
    int value3 = IntegerArg(args[3]);
    int value2 = IntegerArg(args[2]);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Query_140CB5540(VectorArg(args[1]), value2, value3);
    return Push(vm, result);
}

// @decomp va=0x140d25a40 symbol=SQ_QueryNodes_140D25A40 status=cleaned name=SQ_QueryNodes_140D25A40 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryNodes_140D25A40(VM* vm)
{
    Value* args = vm->args;
    int value8 = IntegerArg(args[8]);
    int value7 = IntegerArg(args[7]);
    float value6 = FloatArg(args[6]);
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Query_140CB5420(VectorArg(args[1]), VectorArg(args[2]), value3, value4, value5,
        value6, value7, value8);
    return Push(vm, result);
}

// @decomp va=0x140d25b90 symbol=SQ_QueryNodes_140D25B90 status=cleaned name=SQ_QueryNodes_140D25B90 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryNodes_140D25B90(VM* vm)
{
    Value* args = vm->args;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Query_140CB51C0(VectorArg(args[1]));
    return Push(vm, result);
}
