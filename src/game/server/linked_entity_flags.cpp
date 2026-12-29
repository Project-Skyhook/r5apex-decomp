// Server linked entity flag enable and disable helpers.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace LinkedEntityFlag
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


struct Slot
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Slot g_slots_14241F1A8[];

static FORCEINLINE u8* Resolve(u32 handle)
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
using namespace LinkedEntityFlag;

// @decomp va=0x140d6e150 symbol=DisableLinkedFlag_140D6E150 status=cleaned name=DisableLinkedFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisableLinkedFlag_140D6E150(u8* entity)
{
    if (entity[0xb10] != 0)
    {
        NetworkStateChanged(entity);
        entity[0xb10] = 0;
        _ReadWriteBarrier();
        u8* linked = Resolve(*reinterpret_cast<u32*>(entity + 0xd14));
        u32& flags = *reinterpret_cast<u32*>(linked + 0xb30);
        if ((linked[0xb30] & 1) != 0)
        {
            u32 current = flags;
            u32 next = current & ~1u;
            if (current != next)
            {
                NetworkStateChanged(linked);
                flags = next;
            }
        }
    }
}

// @decomp va=0x140d6e210 symbol=EnableLinkedFlag_140D6E210 status=cleaned name=EnableLinkedFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnableLinkedFlag_140D6E210(u8* entity)
{
    if (entity[0xb10] == 0)
    {
        NetworkStateChanged(entity);
        entity[0xb10] = 1;
        _ReadWriteBarrier();
        u8* linked = Resolve(*reinterpret_cast<u32*>(entity + 0xd14));
        u32& flags = *reinterpret_cast<u32*>(linked + 0xb30);
        if ((linked[0xb30] & 1) == 0)
        {
            u32 current = flags;
            u32 next = current | 1u;
            if (current != next)
            {
                NetworkStateChanged(linked);
                flags = next;
            }
        }
    }
}
