#include "vscript/script_instance.h"
#include <intrin.h>

namespace ServerLinkedEntity
{
using namespace ScriptBinding;
struct Entity;
struct Player
{
    byte pad[0x5DB4];
    u32 linked;
};

struct Slot
{
    Entity* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Slot g_entitySlots_14241F1A8[];
extern "C" Entity* SecondaryEntity_140BE79D0(Player*);
extern "C" void PushEntity_140B38440(VM*, Entity*);

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        u64 index;
        _addcarry_u64(0, 0, u16(handle), &index);
        const Slot& slot = g_entitySlots_14241F1A8[index];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}

// @decomp va=0x140e78910 symbol=SQ_GetLinkedEntity_140E78910 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140E78910(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto* player = static_cast<Player*>(receiver);
    Entity* entity = Resolve(player->linked);
    if (!entity)
        entity = SecondaryEntity_140BE79D0(reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(player)))));
    PushEntity_140B38440(vm, entity);
    return Finish(vm, 1);
}
}
