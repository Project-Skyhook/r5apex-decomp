#include "tier0/pointer_bits.h"
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" void Player_AssignLinkedEntity_140DBCDD0(void*, void*);
extern "C" void SetObserverMode_140DBCB00(u8*, s32);

// @decomp va=0x140e73240 symbol=Method_140E73240 name=StopObservingPlayerInFirstPerson status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int Method_140E73240(VM* vm)
{
    void* player;
    if (!SQ_GetReceiver_1410586E0(vm, PointerOps::ThroughSimd(&player)))
        return -1;
    Player_AssignLinkedEntity_140DBCDD0(player, nullptr);
    SetObserverMode_140DBCB00(static_cast<u8*>(player), 0);
    return Finish(vm, 0);
}
