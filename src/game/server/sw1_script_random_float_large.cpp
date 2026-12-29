// Server sq random float and sq random float range.
#include "vscript/script_numeric.h"

namespace ServerRandomFloat
{
using namespace ScriptNumeric;

struct Stream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(Stream*, float, float);
    }* methods;
};
extern Stream g_random; // 0x14241d000

static FORCEINLINE float ReadFloat(const Value& arg)
{
    float value;
    if (arg.type & 0x04000000)
        value = arg.type == 0x05000002 ? float(arg.integer) : arg.number;
    return value;
}

static FORCEINLINE int PushRandom(VM* vm, float low, float high)
{
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = g_random.methods->RandomFloat(&g_random, low, high);
    return Push(vm, result);
}
}
using namespace ServerRandomFloat;

// @decomp va=0x140c80ba0 symbol=SQ_RandomFloat_140C80BA0 status=cleaned name=SQ_RandomFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_RandomFloat_140C80BA0(VM* vm)
{
    float high = ReadFloat(vm->args[1]);
    return PushRandom(vm, 0, high);
}

// @decomp va=0x140c80c70 symbol=SQ_RandomFloatRange_140C80C70 status=cleaned name=SQ_RandomFloatRange subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_RandomFloatRange_140C80C70(VM* vm)
{
    float low = ReadFloat(vm->args[1]);
    float high = ReadFloat(vm->args[2]);
    return PushRandom(vm, low, high);
}
