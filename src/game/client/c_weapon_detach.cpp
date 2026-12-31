#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
extern "C" Slot g_EntityList_141F33F58[];

static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Slot& slot = g_EntityList_141F33F58[handle & 0xffff];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

struct Entity
{
    byte head[0x18];
    byte network[0x8e4 - 0x18];
    u16 slot;
    byte pad[0x12ec - 0x8e6];
    bool detached;
    byte reserved[0x1300 - 0x12ed];
    unsigned owner;
};
struct Registry
{
    byte reserved[0x180030];
    volatile long count;
    Entity* entries[0x8000];
};
extern "C" Registry g_Registry_167F60940;
extern "C" void BaseDetach_14061E8E0(void*);
extern "C" void Update_140A38750(Entity*);
extern "C" void Refresh_140A3B740(Entity*);
extern "C" void OnDetach_140A39B20(Entity*, Entity*);
struct NetworkReceiver { byte* value; };
}

// @decomp va=0x140a5b850 symbol=Weapon_Detach_140A5B850 status=cleaned name=C_WeaponX::Detach subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_Detach_140A5B850(NetworkReceiver networkArg)
{
    byte* network = networkArg.value;
    BaseDetach_14061E8E0(network);
    Entity* weapon = reinterpret_cast<Entity*>(network - 0x18);
    Entity* base = reinterpret_cast<Entity*>(PointerOps::ThroughSimd(network) - 0x18);
    weapon->detached = true;
    if (base->slot == 0xffff)
    {
        int slot = _InterlockedExchangeAdd(&g_Registry_167F60940.count, 1);
        g_Registry_167F60940.entries[IndexOps::ThroughCarry(slot)] = base;
        base->slot = slot;
    }
    Update_140A38750(base);
    Refresh_140A3B740(base);
    Entity* previous = Resolve(weapon->owner);
    weapon->owner = ~0u;
    if (previous)
        OnDetach_140A39B20(base, previous);
}
