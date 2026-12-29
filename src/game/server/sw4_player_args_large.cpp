// Server script play first and third person animation, set prediction enabled, and script set kill replay inflictor e handle.
#include "vscript/script_instance.h"

namespace PlayerCallbacks
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern void PlayAnimations_140DDBD40(void*, const char*, const char*);
struct Engine;
struct Methods
{
    void* pad[0x128 / 8];
    void (*SetInflictor)(Engine*, int, int);
    void* rest[(0x218 - 0x130) / 8];
    void (*SetPrediction)(Engine*, int, bool);
};
struct Engine { Methods* methods; };
extern Engine* engine_14D4EC388;
}
using namespace PlayerCallbacks;

// @decomp va=0x140e61280 symbol=ScriptPlayFirstAndThirdPersonAnimation_140E61280 status=cleaned name=ScriptPlayFirstAndThirdPersonAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptPlayFirstAndThirdPersonAnimation_140E61280(VM* vm)
{
    Value* args = vm->args;
    const char* third = args[3].stringObject + 0x40;
    const char* first = args[2].stringObject + 0x40;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PlayAnimations_140DDBD40(entity, first, third);
    return Finish(vm, 0);
}

// @decomp va=0x140e701c0 symbol=SetPredictionEnabled_140E701C0 status=cleaned name=SetPredictionEnabled subsys=server_and_world
extern "C" DECOMP_NOINLINE int SetPredictionEnabled_140E701C0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    bool enabled = vm->args[1].integer != 0;
    short index = *reinterpret_cast<short*>(static_cast<byte*>(receiver) + 0x58);
    engine_14D4EC388->methods->SetPrediction(engine_14D4EC388, index != -1 ? index : 0, enabled);
    return Finish(vm, 0);
}

// @decomp va=0x140e702b0 symbol=Script_SetKillReplayInflictorEHandle_140E702B0 status=cleaned name=Script_SetKillReplayInflictorEHandle subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetKillReplayInflictorEHandle_140E702B0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int handle = arg.type == 0x5000002 ? arg.integer : int(arg.number);
    int index = *reinterpret_cast<u16*>(static_cast<byte*>(receiver) + 0x58);
    engine_14D4EC388->methods->SetInflictor(engine_14D4EC388, index, handle);
    return Finish(vm, 0);
}
