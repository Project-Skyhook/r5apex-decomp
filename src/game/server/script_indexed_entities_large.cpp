// Server script indexed entity lookup helpers.
#include "vscript/script_instance.h"

namespace ServerIndexedEntity
{
using namespace ScriptBinding;
struct Slot
{
    void* entity;
    u32 serial;
    u8 reserved[0x24];
};
extern Slot g_entities[]; // 0x14241f1a8
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void PushEntity_140B38440(VM*, void*);

template<int Offset, int Count>
static FORCEINLINE void* Lookup(void* receiver, int index)
{
    if (static_cast<unsigned>(index) <= Count - 1)
    {
        u32 handle = reinterpret_cast<const u32*>(static_cast<u8*>(receiver) + Offset)[index];
        if (handle != 0xffffffff)
        {
            Slot& slot = g_entities[static_cast<u16>(handle)];
            if (slot.serial == handle >> 16)
                return slot.entity;
        }
    }
    else
        ScriptError_1408DDB70("Given index %d is not in range [0,%d).\n", index, Count);
    return nullptr;
}

template<int Offset, int Count>
static FORCEINLINE int GetEntity(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    PushEntity_140B38440(vm, Lookup<Offset, Count>(receiver, index));
    return Finish(vm, 1);
}
}

using namespace ServerIndexedEntity;

// @decomp va=0x140c8ae40 symbol=SQ_GetIndexedEntity_140C8AE40 status=cleaned name=SQ_GetIndexedEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetIndexedEntity_140C8AE40(VM* vm)
{
    return GetEntity<0xb18, 8>(vm);
}

// @decomp va=0x140c8b9a0 symbol=SQ_GetIndexedEntity_140C8B9A0 status=cleaned name=SQ_GetIndexedEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetIndexedEntity_140C8B9A0(VM* vm)
{
    return GetEntity<0xcb8, 13>(vm);
}
