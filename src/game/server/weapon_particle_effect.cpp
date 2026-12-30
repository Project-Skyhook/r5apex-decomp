// @decomp-ltcg
#include "vscript/script_instance.h"
#include "weapon_clip_network.h"

using namespace ScriptBinding;
namespace
{
struct Entity
{
    void** vtable;
    u32 handle;
    u8 pad[0xb2c - 12];
    u32 effect;
};

struct Slot
{
    Entity* entity;
    u32 serial;
    u8 pad[0x24];
};

extern "C" SQTypeTag g_EntityType_1423A29D0;
extern "C" Slot g_EntityList_14241F1A8[];
extern "C" void DevWarning_8ddb70(const char*, ...);

static FORCEINLINE Entity* Lookup(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_EntityList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}
}

// @decomp va=0x140fe1880 size=245 symbol=SQ_SetParticleEffectEntity_140FE1880 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_SetParticleEffectEntity_140FE1880(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u64 address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&g_EntityType_1423A29D0)));
    Value arg = vm->args[1];
    Entity* target = static_cast<Entity*>(CastType(arg.tagLane, &arg, reinterpret_cast<SQTypeTag*>(address)));
    Entity* entity = static_cast<Entity*>(receiver);
    if (!target)
        DevWarning_8ddb70("Invalid entity; must specify a particle effect.");
    else if (Lookup(entity->effect) != target)
    {
        NetworkScript::MarkNetworkChange(reinterpret_cast<u8*>(entity) + 0x58);
        entity->effect = target->handle;
    }
    return Finish(vm, 0);
}
