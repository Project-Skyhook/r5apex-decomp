// Server script helper to clear a networked entity handle.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptNetworkHandles
{
struct Value
{
    u32 type, extra;
    union { int integer; float number; void* object; };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
};

struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

static FORCEINLINE int Finish(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}

struct Entity
{
    void* vtable;
    u32 handle;
};

struct Slot
{
    Entity* entity;
    u32 serial;
    u8 reserved[0x24];
};
static_assert(sizeof(Slot) == 48, "Entity slot size");
extern "C" Slot g_slots_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
}
using namespace ScriptNetworkHandles;

// @decomp va=0x140d17fc0 symbol=SQ_ClearNetHandle_140D17FC0 status=cleaned name=SQ_ClearNetHandle subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetHandle_140D17FC0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x620);
    if (Resolve(field))
    {
        NetworkStateChanged(entity);
        field = 0xffffffff;
    }
    return Finish(vm);
}
