// @decomp-flags /fp:precise
#include "vscript/script_instance.h"

namespace MovingDecoyScript
{
using namespace ScriptBinding;
struct Vec3 { float x, y, z; };

extern "C" void SQVM_PushEntObjNullGS(VM*, void*);
extern "C" void* SpawnMovingDecoy_140BD6B20(s32, void*, const Vec3*, const char*, const char*, s32, s32);

// The script entry passes the model in ECX and in the model slot on the stack.
// @decomp va=0x140e77810 size=179 status=cleaned symbol=SQ_SpawnMovingDecoy_140E77810 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SpawnMovingDecoy_140E77810(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    const Value& sequenceArg = args[5];
    s32 sequence = sequenceArg.type == 0x5000002u ? sequenceArg.integer : static_cast<s32>(sequenceArg.number);
    const Value& modelArg = args[4];
    s32 model = modelArg.type == 0x5000002u ? modelArg.integer : static_cast<s32>(modelArg.number);
    const char* b = args[3].stringObject + 0x40;
    const char* a = args[2].stringObject + 0x40;
    const Vec3* destination = reinterpret_cast<const Vec3*>(reinterpret_cast<const u8*>(&args[1]) + 4);
    void* decoy = SpawnMovingDecoy_140BD6B20(model, receiver, destination, a, b, model, sequence);
    SQVM_PushEntObjNullGS(vm, decoy);
    return Finish(vm, 1);
}
}
