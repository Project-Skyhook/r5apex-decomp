// Source Engine: Resolves linked entity handles across client, server, AI, and door objects.
#include <intrin.h>
#include "tier0/platform.h"

namespace HandleQueries
{
template<size_t Stride>
struct Entry
{
    void* entity;
    u32 serial;
    u8 reserved[Stride - 12];
};

extern Entry<32> client[65536]; // 0x141f33f58
extern Entry<48> server[65536]; // 0x14241f1a8

template<size_t Stride>
static FORCEINLINE void* Resolve(u32 handle, Entry<Stride>* list)
{
    if (handle != 0xffffffffu)
    {
        const auto& slot = list[static_cast<u16>(handle)];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}
}

using namespace HandleQueries;

// @decomp va=0x1405fad40 symbol=BoneFollower_QueryLinkedEntity status=cleaned name=C_BoneFollower::vfunc_209 subsys=client_entities
extern "C" DECOMP_NOINLINE bool BoneFollower_QueryLinkedEntity(const u8* self)
{
    u32 handle;
    _addcarry_u32(0, *reinterpret_cast<const u32*>(self + 0x43c), 0, &handle);
    auto* entity = Resolve(handle, client);
    if (!entity)
        return false;
    using Query = bool (*)(void*);
    return (*reinterpret_cast<Query**>(entity))[209](entity);
}

// @decomp va=0x140628e70 symbol=ViewModel_QueryLinkedEntity status=cleaned name=C_BaseViewModel::vfunc_125 subsys=client_entities
extern "C" DECOMP_NOINLINE int ViewModel_QueryLinkedEntity(const u8* self)
{
    u32 handle;
    _addcarry_u32(0, *reinterpret_cast<const u32*>(self + 0x16d8), 0, &handle);
    auto* entity = Resolve(handle, client);
    if (!entity)
        return 0;
    using Query = int (*)(void*);
    return (*reinterpret_cast<Query**>(entity))[170](entity);
}

// @decomp va=0x140b38a90 symbol=Server_GetIndexedHandleEntity status=cleaned name=Server_GetIndexedHandleEntity subsys=particles
extern "C" DECOMP_NOINLINE void* Server_GetIndexedHandleEntity(const u8* self, int index)
{
    return Resolve(reinterpret_cast<const u32*>(self + 0x44)[index], server);
}

// @decomp va=0x140b533c0 symbol=Server_GetPrimaryHandleEntity status=cleaned name=Server_GetPrimaryHandleEntity subsys=particles
extern "C" DECOMP_NOINLINE void* Server_GetPrimaryHandleEntity(const u8* self, int index)
{
    if (static_cast<unsigned>(index) >= 9)
        return nullptr;
    u32 handle;
    _addcarry_u32(0, reinterpret_cast<const u32*>(self + 8)[index], 0, &handle);
    if (handle == ~0u)
        return nullptr;
    u32 serial = handle >> 16;
    u32 indexBits = u16(handle);
    auto* entry = server + indexBits;
    if (entry->serial == serial)
        return entry->entity;
    return nullptr;
}

// @decomp va=0x140b53400 symbol=Server_GetSecondaryHandleEntity status=cleaned name=Server_GetSecondaryHandleEntity subsys=particles
extern "C" DECOMP_NOINLINE void* Server_GetSecondaryHandleEntity(const u8* self, int index)
{
    if (static_cast<unsigned>(index) >= 6)
        return nullptr;
    u32 handle;
    _addcarry_u32(0, reinterpret_cast<const u32*>(self + 0x2c)[index], 0, &handle);
    if (handle == ~0u)
        return nullptr;
    u32 serial = handle >> 16;
    u32 indexBits = u16(handle);
    auto* entry = server + indexBits;
    if (entry->serial == serial)
        return entry->entity;
    return nullptr;
}

// @decomp va=0x140ca4370 symbol=Server_GetFirstHandleEntity status=cleaned name=Server_GetFirstHandleEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Server_GetFirstHandleEntity(const u8* self)
{
    if (*reinterpret_cast<const s64*>(self + 0x50) > 0)
    {
        u32 handle = *reinterpret_cast<const u32*>(self + 0x10);
        if (handle != 0xffffffffu && server[u16(handle)].serial == (handle >> 16))
            return server[u16(handle)].entity;
    }
    return nullptr;
}

// @decomp va=0x140ebf3f0 symbol=AI_GetPrimaryLinkedEntity status=cleaned name=AI_GetPrimaryLinkedEntity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* AI_GetPrimaryLinkedEntity(const u8* self)
{
    const auto* links = *reinterpret_cast<const u8* const*>(self + 0x5b48);
    return Resolve(*reinterpret_cast<const u32*>(links + 0x14), server);
}

// @decomp va=0x140ebf430 symbol=AI_GetSecondaryLinkedEntity status=cleaned name=AI_GetSecondaryLinkedEntity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* AI_GetSecondaryLinkedEntity(const u8* self)
{
    const auto* links = *reinterpret_cast<const u8* const*>(self + 0x5b48);
    return Resolve(*reinterpret_cast<const u32*>(links + 0x18), server);
}

// @decomp va=0x1408b0c70 symbol=Client_IsLinkedEntity status=cleaned name=Client_IsLinkedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_IsLinkedEntity(const u8* self, void* other)
{
    void* entity = Resolve(*reinterpret_cast<const u32*>(self + 0x1304), client);
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(entity), 0, &address);
    return other == reinterpret_cast<void*>(address);
}

// @decomp va=0x140b78ec0 symbol=PropDoor_IsLinkedEntity status=cleaned name=CPropDoor::vfunc_122 subsys=particles
extern "C" DECOMP_NOINLINE bool PropDoor_IsLinkedEntity(const u8* self, void* other)
{
    const u32 handle = *reinterpret_cast<const u32*>(self + 0x13d4);
    void* entity;
    if (handle != 0xffffffffu && server[u16(handle)].serial == (handle >> 16))
        entity = server[u16(handle)].entity;
    else
        entity = nullptr;
    return other == entity;
}
