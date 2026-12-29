// @decomp-flags /fp:precise
// Source Engine: Adds and removes client/server grapple target entity references.
#include "tier0/platform.h"
#include <intrin.h>

namespace GrappleTargets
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


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

extern "C" u8* g_client_14D4D9700;
struct List
{
    u8* targets[512];
    s64 count;
};

extern "C" List g_clientList_16570C680;
extern "C" List g_serverList_165E4A660;
extern "C" const char* Name_1407DC230(u8*);
extern "C" const char* Name_140B61E30(u8*);
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE s64 Find(u8** targets, s64 count, u8* entity)
{
    for (s64 i = 0; i < count; ++i)
        if (targets[i] == entity)
            return i;
    return -1;
}

static FORCEINLINE void FastRemove(u8** targets, s64& count, s64 index)
{
    if (count > 0)
    {
        if (index != count - 1)
            targets[index] = targets[count - 1];
        --count;
    }
}

static FORCEINLINE void Remove(u8** targets, s64& count, u8* entity)
{
    int index = int(Find(targets, count, entity));
    if (index >= 0)
        FastRemove(targets, count, index);
}
}
using namespace GrappleTargets;

// @decomp va=0x1409d9100 symbol=RemoveGrappleTarget_1409D9100 status=cleaned name=RemoveClientGrappleTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RemoveGrappleTarget_1409D9100(u8* entity)
{
    if (!entity)
        return Warning_1408DDB70("No entity given\n");
    if (g_client_14D4D9700 && *reinterpret_cast<int*>(g_client_14D4D9700 + 0x34) > 0 && !entity[0x520])
        return Warning_1408DDB70("Client script can only call this on client-only entities.\n");
    auto& flags = *reinterpret_cast<u32*>(entity + 0x58);
    if (!(flags & 0x20000))
        return Warning_1408DDB70("Entity %s is not a grapple auto-aim target.\n", Name_1407DC230(entity));
    Remove(g_clientList_16570C680.targets, g_clientList_16570C680.count, entity);
    flags &= ~0x20000u;
}

// @decomp va=0x140fa0ad0 symbol=AddGrappleTarget_140FA0AD0 status=cleaned name=AddServerGrappleTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AddGrappleTarget_140FA0AD0(u8* entity)
{
    if (!entity)
        return Warning_1408DDB70("No entity given\n");
    auto& flags = *reinterpret_cast<u32*>(entity + 0x230);
    if ((flags & 0x20000))
        return Warning_1408DDB70("Entity %s is already a grapple auto-aim target.\n", Name_140B61E30(entity));
    flags |= 0x20000;
    Set(entity, 0xd8, *reinterpret_cast<u32*>(entity + 0xd8) | 0x1000u);
    auto index = g_serverList_165E4A660.count++;
    g_serverList_165E4A660.targets[index] = entity;
}

// @decomp va=0x140fa0b80 symbol=RemoveGrappleTarget_140FA0B80 status=cleaned name=RemoveServerGrappleTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RemoveGrappleTarget_140FA0B80(u8* entity)
{
    if (!entity)
        return Warning_1408DDB70("No entity given\n");
    auto& flags = *reinterpret_cast<u32*>(entity + 0x230);
    if (!(flags & 0x20000))
        return Warning_1408DDB70("Entity %s is not a grapple auto-aim target.\n", Name_140B61E30(entity));
    Remove(g_serverList_165E4A660.targets, g_serverList_165E4A660.count, entity);
    flags &= ~0x20000u;
    Set(entity, 0xd8, *reinterpret_cast<u32*>(entity + 0xd8) & ~0x1000u);
}
