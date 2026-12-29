// @decomp-flags /d2SSAOptimizer-
// Client script bindings querying entity vectors and weapon positions.
#include "vscript/script_instance.h"
#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;
using namespace ScriptBinding;

extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" Position* Query_1408747A0(Position*, void*, float, float, float, float, float, float, float, float);

// @decomp va=0x1408fdef0 symbol=SQ_QueryEntityVector_1408FDEF0 status=cleaned name=sub_1408fdef0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryEntityVector_1408FDEF0(VM* vm)
{
    Value* args = vm->args;
    float h = FloatArg(args[9]);
    float g = FloatArg(args[8]);
    float f = FloatArg(args[7]);
    float e = FloatArg(args[6]);
    float d = FloatArg(args[5]);
    float c = FloatArg(args[4]);
    float b = FloatArg(args[3]);
    float a = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    Position temp;
    Position pos = *Query_1408747A0(&temp, entity, a, b, c, d, e, f, g, h);
    VectorValue& result = reinterpret_cast<VectorValue&>(arg);
    result.type = 0x40000;
    result.x = pos.x;
    result.y = pos.y;
    result.z = pos.z;
    return Push(vm, arg);
}
