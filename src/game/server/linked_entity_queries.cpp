// Server linked entity chain flag setter and weapon event mapper.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace LinkedEntity
{
struct Entity;
struct Entry
{
    Entity* entity;
    u32 serial;
    u8 reserved[36];
};
static_assert(sizeof(Entry) == 48, "Entity list entry size");
extern "C" Entry g_Entries_14241F1A8[];

template<bool Capture>
static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != 0xffffffff)
    {
        Entry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == (handle >> 16))
        {
            if (!Capture)
                return entry.entity;
            u64 address;
            _addcarry_u64(0, reinterpret_cast<u64>(entry.entity), 0, &address);
            return reinterpret_cast<Entity*>(address);
        }
    }
    return nullptr;
}

struct Methods
{
    void* pad[49];
    Entity* (*next)(Entity*);
    void* pad2[281];
    u32* (*inventory)(Entity*);
};
struct Entity { Methods* methods; };
}
using namespace LinkedEntity;

// @decomp va=0x140ccb7c0 symbol=SetChainFlag status=cleaned name=SetChainFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetChainFlag(u8* entity)
{
    do
    {
        entity[0xcfc] = 1;
        Entity* linked = Resolve<true>(*reinterpret_cast<u32*>(entity + 0x310));
        if (!linked)
            break;
        entity = reinterpret_cast<u8*>(linked->methods->next(linked));
    } while (entity);
}

// @decomp va=0x140cd5ba0 symbol=MapWeaponEvent status=cleaned name=MapWeaponEvent subsys=server_and_world
extern "C" DECOMP_NOINLINE int MapWeaponEvent(Entity* self, void*, int event)
{
    Entity* weapon = Resolve<false>(self->methods->inventory(self)[17]);
    if (!weapon)
        return event;
    return (event == 44 || event == 46) ? 240 : event;
}
