// Source Engine game/shared: ScriptWeaponOwnerFlag implementation.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
#include <intrin.h>

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x1410271e0 symbol=ScriptWeaponOwnerFlag_1410271E0 status=cleaned name=ScriptWeaponOwnerFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeaponOwnerFlag_1410271E0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Entity* player = Resolve(*reinterpret_cast<u32*>(static_cast<byte*>(receiver) + 0x11f0));
    SQ_PushBool_141061CD0(vm, player ? (reinterpret_cast<byte*>(player)[0x234] >> 3) & 1 : 0);
    if (!vm->shared->hasError)
        return 1;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
