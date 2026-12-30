#include <intrin.h>
#include "vscript/script_instance.h"

using namespace ScriptBinding;

namespace
{
struct CollisionProperty
{
    byte pad[0x28];
    u32 flags;
};
extern "C" void SetCollisionFlag_140B72A90(CollisionProperty*, u32);

template<u32 bit>
static FORCEINLINE int SetCollisionBit(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    // Read the argument base before reloading the native receiver.
    Value* args = vm->args;
    _ReadBarrier();
    CollisionProperty* prop = reinterpret_cast<CollisionProperty*>(
        static_cast<byte*>(static_cast<void* volatile&>(receiver)) + 0x328);
    u32 flags = prop->flags;
    if (!args[1].integer)
        flags |= bit;
    else
        flags &= ~bit;
    SetCollisionFlag_140B72A90(prop, flags);
    return Finish(vm, 0);
}
}

// @decomp va=0x140d150e0 size=112 symbol=SQ_SetSolidFlag_140D150E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetSolidFlag_140D150E0(VM* vm)
{
    return SetCollisionBit<0x40>(vm);
}

// @decomp va=0x140d189b0 size=114 symbol=SQ_SetSolidFlag_140D189B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetSolidFlag_140D189B0(VM* vm)
{
    return SetCollisionBit<0x1000>(vm);
}
