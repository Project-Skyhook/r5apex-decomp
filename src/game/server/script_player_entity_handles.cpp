// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"
#include "game/server/entity_handle_lookup.h"
#include "game/server/weapon_clip_network.h"
#include "tier0/index_bits.h"

using namespace ScriptBinding;

namespace
{
struct Entity
{
    byte pad[8];
    u32 handle;
    byte reserved[0x58 - 12];
    short index;
};
extern "C" SQTypeTag g_EntityType_1423A29D0;

static FORCEINLINE Entity* Lookup(u32 handle)
{
    const u32 index = IndexOps::ThroughSimd(handle);
    if (index == 0xffffffff)
        return nullptr;
    const ServerHandles::Entry& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(index)];
    return slot.serial == (handle >> 16) ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}

template<int offset>
static FORCEINLINE int SetEntity(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value value = vm->args[1];
    Entity* target = static_cast<Entity*>(CastType(value.tagLane, &value, &g_EntityType_1423A29D0));
    Entity* self = static_cast<Entity*>(receiver);
    u32& handle = *reinterpret_cast<u32*>(reinterpret_cast<byte*>(self) + offset);
    Entity* current = Lookup(handle);
    if (current != target)
    {
        NetworkScript::MarkNetworkChange(reinterpret_cast<const u8*>(&self->index));
        if (target)
            handle = target->handle;
        else
            handle = 0xffffffff;
    }
    return Finish(vm, 0);
}
}

// @decomp va=0x140e79ba0 size=240 symbol=Method_140E79BA0 name=Script_SetHardpointEntity status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int Method_140E79BA0(VM* vm)
{
    return SetEntity<0x6364>(vm);
}

// @decomp va=0x140e79e40 size=240 symbol=Method_140E79E40 name=IgnoreEntityForMovementUntilNotTouching status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int Method_140E79E40(VM* vm)
{
    return SetEntity<0x6c38>(vm);
}

// @decomp va=0x141022090 size=240 symbol=SetEntityHandle_141022090 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SetEntityHandle_141022090(VM* vm)
{
    return SetEntity<0x1588>(vm);
}
