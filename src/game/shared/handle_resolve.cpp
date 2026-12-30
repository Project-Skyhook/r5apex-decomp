// Shared EHANDLE slot resolvers for client and server entity tables.
#include <intrin.h>
#include "tier0/platform.h"

namespace EntityHandles
{
template<size_t Stride>
struct Entry
{
    void* entity;
    u32 serial;
    u8 reserved[Stride - 12];
};

extern "C" Entry<32> client_141F33F58[65536];
extern "C" Entry<48> server_14241F1A8[65536];

template<size_t Stride>
static FORCEINLINE void* Resolve(u32 raw, Entry<Stride>* list)
{
    u32 handle;
    _addcarry_u32(0, raw, 0, &handle);
    if (handle != 0xffffffffu)
    {
        const auto& slot = list[static_cast<u16>(handle)];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}
}

// @decomp va=0x1407d1e20 symbol=Client_ResolveHandle_1407d1e20 status=cleaned name=Client::ResolveHandle_1407d1e20 subsys=animation
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_1407d1e20(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x1788), EntityHandles::client_141F33F58);
}

// @decomp va=0x1405e3c50 symbol=Client_ResolveHandle_1405e3c50 status=cleaned name=C_BaseViewModel::vfunc_54 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_1405e3c50(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x16d8), EntityHandles::client_141F33F58);
}

// @decomp va=0x140620960 symbol=Client_ResolveHandle_140620960 status=cleaned name=Client::ResolveHandle_140620960 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140620960(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x124), EntityHandles::client_141F33F58);
}

// @decomp va=0x140624400 symbol=Client_ResolveHandle_140624400 status=cleaned name=Client::ResolveHandle_140624400 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140624400(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x43c), EntityHandles::client_141F33F58);
}

// @decomp va=0x14063ee40 symbol=Client_ResolveHandle_14063ee40 status=cleaned name=C_NPC_Titan::vfunc_273 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_14063ee40(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x1a40), EntityHandles::client_141F33F58);
}

// @decomp va=0x14063fa80 symbol=Client_ResolveHandle_14063fa80 status=cleaned name=Client::ResolveHandle_14063fa80 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_14063fa80(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x1a50), EntityHandles::client_141F33F58);
}

// @decomp va=0x1406782d0 symbol=Client_ResolveHandle_1406782d0 status=cleaned name=Client::ResolveHandle_1406782d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_1406782d0(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x2854), EntityHandles::client_141F33F58);
}

// @decomp va=0x14067b450 symbol=Client_ResolveHandle_14067b450 status=cleaned name=Client::ResolveHandle_14067b450 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_14067b450(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x2f40), EntityHandles::client_141F33F58);
}

// @decomp va=0x14067e620 symbol=Client_ResolveHandle_14067e620 status=cleaned name=Client::ResolveHandle_14067e620 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_14067e620(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x2f44), EntityHandles::client_141F33F58);
}

// @decomp va=0x140681330 symbol=Client_ResolveHandle_140681330 status=cleaned name=Client::ResolveHandle_140681330 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140681330(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0xb90), EntityHandles::client_141F33F58);
}

// @decomp va=0x1406cfcf0 symbol=Client_ResolveHandle_1406cfcf0 status=cleaned name=Client::ResolveHandle_1406cfcf0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_1406cfcf0(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0xa30), EntityHandles::client_141F33F58);
}

// @decomp va=0x1406d7340 symbol=Client_ResolveHandle_1406d7340 status=cleaned name=Client::ResolveHandle_1406d7340 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_1406d7340(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0xabc), EntityHandles::client_141F33F58);
}

// @decomp va=0x1406d7370 symbol=Client_ResolveHandle_1406d7370 status=cleaned name=Client::ResolveHandle_1406d7370 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_1406d7370(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0xac0), EntityHandles::client_141F33F58);
}

// @decomp va=0x140856430 symbol=Client_ResolveHandle_140856430 status=cleaned name=Client::ResolveHandle_140856430 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140856430(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x3144), EntityHandles::client_141F33F58);
}

// @decomp va=0x140856460 symbol=Client_ResolveHandle_140856460 status=cleaned name=Client::ResolveHandle_140856460 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140856460(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x314c), EntityHandles::client_141F33F58);
}

// @decomp va=0x140867f90 symbol=Client_ResolveHandle_140867f90 status=cleaned name=Client::ResolveHandle_140867f90 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140867f90(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x3138), EntityHandles::client_141F33F58);
}

// @decomp va=0x140867fc0 symbol=Client_ResolveHandle_140867fc0 status=cleaned name=Client::ResolveHandle_140867fc0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140867fc0(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x313c), EntityHandles::client_141F33F58);
}

// @decomp va=0x14086b1c0 symbol=Client_ResolveHandle_14086b1c0 status=cleaned name=Client::ResolveHandle_14086b1c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_14086b1c0(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x2668), EntityHandles::client_141F33F58);
}

// @decomp va=0x140870a90 symbol=Client_ResolveHandle_140870a90 status=cleaned name=Client::ResolveHandle_140870a90 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140870a90(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x2998), EntityHandles::client_141F33F58);
}

// @decomp va=0x140870ac0 symbol=Client_ResolveHandle_140870ac0 status=cleaned name=Client::ResolveHandle_140870ac0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140870ac0(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x299c), EntityHandles::client_141F33F58);
}

// @decomp va=0x14087ac10 symbol=Client_ResolveHandle_14087ac10 status=cleaned name=Client::ResolveHandle_14087ac10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_14087ac10(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0xa08), EntityHandles::client_141F33F58);
}

// @decomp va=0x140890980 symbol=Client_ResolveHandle_140890980 status=cleaned name=Client::ResolveHandle_140890980 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_140890980(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x149c), EntityHandles::client_141F33F58);
}

// @decomp va=0x1408b0af0 symbol=Client_ResolveHandle_1408b0af0 status=cleaned name=Client::ResolveHandle_1408b0af0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_ResolveHandle_1408b0af0(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x1304), EntityHandles::client_141F33F58);
}

// @decomp va=0x140b37d30 symbol=Server_ResolveHandle_140b37d30 status=cleaned name=Server::ResolveHandle_140b37d30 subsys=particles
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140b37d30(const void*, const u32* handle)
{
    return EntityHandles::Resolve(*handle, EntityHandles::server_14241F1A8);
}

// @decomp va=0x140b38550 symbol=Server_ResolveHandle_140b38550 status=cleaned name=Server_ResolveHandle_140b38550 subsys=particles
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140b38550(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x310), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140b55a70 symbol=Server_ResolveHandle_140b55a70 status=cleaned name=Server_ResolveHandle_140b55a70 subsys=particles
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140b55a70(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x1770), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140b59360 symbol=Server_ResolveHandle_140b59360 status=cleaned name=CBaseViewModel::vfunc_30 subsys=particles
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140b59360(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x15b0), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140b7e380 symbol=Server_ResolveHandle_140b7e380 status=cleaned name=Server::ResolveHandle_140b7e380 subsys=particles
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140b7e380(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x1378), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140bc2390 symbol=Server_ResolveHandle_140bc2390 status=cleaned name=Server::ResolveHandle_140bc2390 subsys=particles
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140bc2390(const u32* handle)
{
    return EntityHandles::Resolve(*handle, EntityHandles::server_14241F1A8);
}

// @decomp va=0x140bde540 symbol=Server_ResolveHandle_140bde540 status=cleaned name=CTitanSoul::vfunc_145 subsys=particles
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140bde540(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0xd00), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140c24d50 symbol=Server_ResolveHandle_140c24d50 status=cleaned name=Server::ResolveHandle_140c24d50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140c24d50(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x1534), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140d2a820 symbol=Server_ResolveHandle_140d2a820 status=cleaned name=Server_ResolveHandle_140d2a820 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140d2a820(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x5b94), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140d2d260 symbol=Server_ResolveHandle_140d2d260 status=cleaned name=CBaseHelicopter::vfunc_479 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140d2d260(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x6788), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140e81590 symbol=Server_ResolveHandle_140e81590 status=cleaned name=Server::ResolveHandle_140e81590 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140e81590(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x5c50), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140ebf6e0 symbol=Server_ResolveHandle_140ebf6e0 status=cleaned name=Server::ResolveHandle_140ebf6e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140ebf6e0(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x5e90), EntityHandles::server_14241F1A8);
}

// @decomp va=0x140ebfbf0 symbol=Server_ResolveHandle_140ebfbf0 status=cleaned name=Server::ResolveHandle_140ebfbf0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Server_ResolveHandle_140ebfbf0(const u8* self)
{
    return EntityHandles::Resolve(*reinterpret_cast<const u32*>(self + 0x5ce4), EntityHandles::server_14241F1A8);
}
