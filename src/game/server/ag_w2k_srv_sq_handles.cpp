// Server Squirrel handle predicate binding.
#include "vscript/script_instance.h"

namespace AgW2KSrvSqB2Exact
{
using namespace ScriptBinding;

struct ServerEntSlot
{
    u8* entity;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(ServerEntSlot) == 0x30, "ServerEntSlot size");

extern "C" ServerEntSlot g_serverSlots_14241F1A8[];

struct EntHandle
{
    u32 v;

    FORCEINLINE u8* Get() const
    {
        if (v == 0xffffffffu)
            return nullptr;
        ServerEntSlot& slot = g_serverSlots_14241F1A8[u16(v)];
        if (slot.serial == (v >> 16))
            return slot.entity;
        return nullptr;
    }
};

// @decomp va=0x140d17540 size=143 status=cleaned symbol=SQ_HasEntHandle3C4_140D17540 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_HasEntHandle3C4_140D17540(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* ent = static_cast<u8*>(receiver);
    bool valid = reinterpret_cast<EntHandle*>(ent + 0x3c4)->Get() != nullptr;
    SQ_PushBool_141061CD0(vm, valid);
    return Finish(vm, 1);
}
} // namespace AgW2KSrvSqB2Exact
