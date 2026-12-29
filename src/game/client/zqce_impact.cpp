// Squirrel binding dispatching client impact effects for a receiver entity and hit arguments.
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
extern "C" SQTypeTag g_EntityTag_141F30CF0;
extern "C" void DispatchImpactEffects_1407D6EB0(void*, void*, Vector*, Vector*, Vector*, int, int, int, int, void*, int);

static FORCEINLINE int ReadInt(Value& value)
{
    return value.type == 0x5000002 ? value.integer : static_cast<int>(value.number);
}

static FORCEINLINE Vector* ReadVector(Value& value)
{
    return reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&value) + 4);
}
}

// @decomp va=0x1406a7900 symbol=ScriptDispatchImpactEffects_1406A7900 status=cleaned name=ScriptDispatchImpactEffects subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptDispatchImpactEffects_1406A7900(VM* vm)
{
    void* self;
    if (!SQ_GetReceiver_1410586E0(vm, &self))
        return -1;

    int last = ReadInt(vm->args[10]);
    Value arg = vm->args[9];
    void* other = CastType(arg.tagLane, &arg, &g_EntityTag_141F30CF0);
    Value* args = vm->args;
    int eighth;
    if (args[8].type == 0x5000002)
        eighth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(args[8].integer));
    else
        eighth = static_cast<int>(args[8].number);
    int seventh = ReadInt(args[7]);
    int sixth = ReadInt(args[6]);
    int fifth = ReadInt(args[5]);
    arg = args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_EntityTag_141F30CF0);
    DispatchImpactEffects_1407D6EB0(self, entity, ReadVector(args[2]), ReadVector(args[3]),
        ReadVector(args[4]), fifth, sixth, seventh, eighth, other, last);
    return Finish(vm, 0);
}
