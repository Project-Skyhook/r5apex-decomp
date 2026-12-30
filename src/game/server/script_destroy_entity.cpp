#include "vscript/script_instance.h"
using namespace ScriptBinding;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void UTIL_Remove_140E37010(void*);

// @decomp va=0x140d1ae70 symbol=SQ_DestroyEntity_140D1AE70 status=cleaned name=SQ_DestroyEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_DestroyEntity_140D1AE70(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* ent = static_cast<u8*>(receiver);
    using IsPlayer = bool (*)(u8*);
    if (reinterpret_cast<IsPlayer>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
        Warning_1408DDB70("Destroy called on player");
    u64 address;
    _addcarry_u64(0, 0, u64(ent), &address);
    UTIL_Remove_140E37010(reinterpret_cast<u8*>(address) + 0x40);
    return Finish(vm, 0);
}
