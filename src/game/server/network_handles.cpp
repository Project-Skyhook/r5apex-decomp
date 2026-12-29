// @decomp-flags /d2SSAOptimizer-
// Server networked entity handle field setters.
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkHandle
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368

struct Entity { void* table; u32 handle; };
struct Entry { Entity* entity; u32 serial; u8 reserved[36]; };
extern Entry g_Entries_14241F1A8[];

template<size_t IndexOffset>
static FORCEINLINE Entity* Assign(u32* field, Entity* value)
{
    u32 handle = *field;
    Entity* current;
    if (handle != 0xffffffff)
    {
        Entry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == (handle >> 16))
            current = entry.entity;
        else
            current = nullptr;
    }
    else
        current = nullptr;
    if (current != value)
    {
        int index = *reinterpret_cast<u16*>(reinterpret_cast<u8*>(field) - IndexOffset);
        if ((short)index != -1)
            _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
        if (value)
        {
            *field = value->handle;
            return value;
        }
        *field = 0xffffffff;
    }
    return value;
}
}

// @decomp va=0x140d0fdf0 symbol=SetNetworkHandle_140D0FDF0 status=cleaned name=SetNetworkHandle_140D0FDF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140D0FDF0(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0xca8>(field, value);
}

// @decomp va=0x140d0ff70 symbol=SetNetworkHandle_140D0FF70 status=cleaned name=SetNetworkHandle_140D0FF70 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140D0FF70(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0x2b8>(field, value);
}

// @decomp va=0x140e59470 symbol=SetNetworkHandle_140E59470 status=cleaned name=SetNetworkHandle_140E59470 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140E59470(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0xad8>(field, value);
}

// @decomp va=0x140e594f0 symbol=SetNetworkHandle_140E594F0 status=cleaned name=SetNetworkHandle_140E594F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140E594F0(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0xabc>(field, value);
}

// @decomp va=0x140e5b730 symbol=SetNetworkHandle_140E5B730 status=cleaned name=SetNetworkHandle_140E5B730 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140E5B730(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0x652c>(field, value);
}

// @decomp va=0x140e5b7b0 symbol=SetNetworkHandle_140E5B7B0 status=cleaned name=SetNetworkHandle_140E5B7B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140E5B7B0(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0x62e8>(field, value);
}

// @decomp va=0x140e5b830 symbol=SetNetworkHandle_140E5B830 status=cleaned name=SetNetworkHandle_140E5B830 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140E5B830(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0x62e4>(field, value);
}

// @decomp va=0x140e5b8b0 symbol=SetNetworkHandle_140E5B8B0 status=cleaned name=SetNetworkHandle_140E5B8B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140E5B8B0(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0x62e0>(field, value);
}

// @decomp va=0x140e5b990 symbol=SetNetworkHandle_140E5B990 status=cleaned name=SetNetworkHandle_140E5B990 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140E5B990(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0x60cc>(field, value);
}

// @decomp va=0x140e5ba10 symbol=SetNetworkHandle_140E5BA10 status=cleaned name=SetNetworkHandle_140E5BA10 subsys=server_and_world
extern "C" DECOMP_NOINLINE NetworkHandle::Entity* SetNetworkHandle_140E5BA10(u32* field, NetworkHandle::Entity* value)
{
    return NetworkHandle::Assign<0xe68>(field, value);
}
