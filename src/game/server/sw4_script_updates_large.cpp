// Server script entity.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "vscript/script_instance.h"
using namespace ScriptBinding;

extern float GetFraction_140BF8FD0(void*);
extern void PushBool_141061CD0(VM*, int);
extern float* globals_14D4EC368;

// @decomp va=0x140e6cf30 symbol=ScriptEntity_140E6CF30 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E6CF30(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    PushBool_141061CD0(vm, GetFraction_140BF8FD0(receiver) < 1.0f);
    return Finish(vm, 1);
}

// @decomp va=0x140e6e4a0 symbol=ScriptEntity_140E6E4A0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E6E4A0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    float& time = *reinterpret_cast<float*>(static_cast<byte*>(receiver) + 0x6c2c);
    time = time > globals_14D4EC368[4] ? time : globals_14D4EC368[4];
    return Finish(vm, 0);
}
