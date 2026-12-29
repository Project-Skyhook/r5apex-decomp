// @decomp-flags /d2SSAOptimizer-
// Server script bindings querying entity vectors and weapon positions.
#include "vscript/script_instance.h"
#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;
using namespace ScriptBinding;

extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" Position* Query_140C01DF0(Position*, void*, float, float, float, float, float, float, float, float);
extern "C" Position* Resolve_140BE1970(void*, Position*, bool);

// @decomp va=0x140c8c830 symbol=SQ_QueryEntityVector_140C8C830 status=cleaned name=SQ_QueryEntityVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryEntityVector_140C8C830(VM* vm)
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
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    Position temp;
    Position pos = *Query_140C01DF0(&temp, entity, a, b, c, d, e, f, g, h);
    VectorValue& result = reinterpret_cast<VectorValue&>(arg);
    result.type = 0x40000;
    result.x = pos.x;
    result.y = pos.y;
    result.z = pos.z;
    return Push(vm, arg);
}

// @decomp va=0x140e7a660 symbol=SQ_GetWeaponPosition_140E7A660 status=cleaned name=SQ_GetWeaponPosition subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetWeaponPosition_140E7A660(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    u8* weapon = static_cast<u8*>(receiver);
    u8* data = *reinterpret_cast<u8**>(weapon + 0x6578);
    if (!data)
        data = weapon + 0x639c;
    Position& pos = reinterpret_cast<Position&>(arg);
    float x, y, z;
    if (data[0x18a])
    {
        Position& overridePos = *reinterpret_cast<Position*>(data + 0x190);
        x = overridePos.x;
        y = overridePos.y;
        z = overridePos.z;
    }
    else
    {
        Resolve_140BE1970(receiver, &pos, true);
        x = pos.x;
        y = pos.y;
        z = pos.z;
    }
    VectorValue& result = reinterpret_cast<VectorValue&>(arg);
    result.type = 0x40000;
    result.x = x;
    result.y = y;
    result.z = z;
    return Push(vm, arg);
}
