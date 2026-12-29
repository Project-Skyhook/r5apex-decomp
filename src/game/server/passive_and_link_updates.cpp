// Server player passive ability and linked entity update helpers.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerNetworkChanges
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" void UpdateLinks_140E04580(u8*);
extern "C" void Warn_1408DDB70(const char*, ...);

static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

}
using namespace ServerNetworkChanges;

// @decomp va=0x140dd5740 symbol=AddPassive_140DD5740 status=cleaned name=AddPassive subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddPassive_140DD5740(u8* entity, unsigned passive)
{
    if (passive > 127)
        Warn_1408DDB70("Passive %d out of max range [0-%d)\n", passive, 128);
    u64 mask = 1ull << (passive & 63);
    u64& flags = reinterpret_cast<u64*>(entity + 0x5ff0)[u64(passive) >> 6];
    if ((flags & mask) == 0)
    {
        flags |= mask;
        NetworkStateChanged(entity);
    }
}

// @decomp va=0x140dd57d0 symbol=RemovePassive_140DD57D0 status=cleaned name=RemovePassive subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemovePassive_140DD57D0(u8* entity, unsigned passive)
{
    if (passive > 127)
        Warn_1408DDB70("Passive %d out of max range [0-%d)\n", passive, 128);
    u64 mask = 1ull << (passive & 63);
    u64& flags = reinterpret_cast<u64*>(entity + 0x5ff0)[u64(passive) >> 6];
    if ((flags & mask) != 0)
    {
        flags -= mask;
        NetworkStateChanged(entity);
    }
}

// @decomp va=0x140e03900 symbol=SetLinkedEntity_140E03900 status=cleaned name=SetLinkedEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLinkedEntity_140E03900(u8* entity, u8* linked, u16 index)
{
    NetworkStateChanged(entity);
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0xc90) = linked ? *reinterpret_cast<u32*>(linked + 8) : 0xffffffff;
    _ReadWriteBarrier();
    *reinterpret_cast<u16*>(entity + 0xc9c) = index;
    UpdateLinks_140E04580(entity);
}

// @decomp va=0x140e03980 symbol=SetLinkedEntity_140E03980 status=cleaned name=SetLinkedEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLinkedEntity_140E03980(u8* entity, u8* linked, u16 index)
{
    NetworkStateChanged(entity);
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0xc94) = linked ? *reinterpret_cast<u32*>(linked + 8) : 0xffffffff;
    _ReadWriteBarrier();
    *reinterpret_cast<u16*>(entity + 0xc9e) = index;
    UpdateLinks_140E04580(entity);
}
