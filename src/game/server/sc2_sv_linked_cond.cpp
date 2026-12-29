// Server script binding: checks whether a linked entity satisfies a predicate.
#include "tier0/platform.h"

namespace ServerLinkedPredicate
{
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 gap[8];
    int hasError;
};
struct VM
{
    u8 reserved[0x60];
    SharedState* shared;
};
struct EntityEntry
{
    void* entity;
    u32 serial;
    u8 reserved[0x24];
};
extern "C" EntityEntry g_entities_14241F1A8[65536];
extern "C" bool GetEntity_1410586E0(VM* vm, u8** entity);
extern "C" void* Query_140FD89F0(void* entity);
extern "C" void PushBool_141061CD0(VM* vm, int value);
extern "C" bool PopPendingError_141055B50(void* handler, VM* vm);
}
using namespace ServerLinkedPredicate;

// @decomp va=0x140e711b0 symbol=SQ_HasLinkedCondition_140E711B0 status=cleaned name=sub_140e711b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_HasLinkedCondition_140E711B0(VM* vm)
{
    u8* owner;
    if (!GetEntity_1410586E0(vm, &owner))
        return -1;
    const u32 handle = *reinterpret_cast<const u32*>(owner + 0x67d4);
    bool result;
    if (handle != 0xffffffffu && g_entities_14241F1A8[static_cast<u16>(handle)].serial == (handle >> 16) && g_entities_14241F1A8[static_cast<u16>(handle)].entity)
        result = Query_140FD89F0(g_entities_14241F1A8[static_cast<u16>(handle)].entity) != nullptr;
    else
        result = false;
    PushBool_141061CD0(vm, result);
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    PopPendingError_141055B50(shared->errorHandler, vm);
    return -1;
}
