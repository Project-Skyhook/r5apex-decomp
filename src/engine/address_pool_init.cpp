// Source Engine: Initializes the 128-slot engine network address pool and critical section.

#include "tier0/platform.h"
#include <utility>
#include <cstring>
#include <intrin.h>

extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void*, unsigned);

#pragma pack(push, 4)
struct EngineAddressSlot
{
    byte header[0x88];
    u32 type;
    u64 address[2];
    u16 port;
    byte pad;
    byte flag;
    byte tail[0x14];
};
#pragma pack(pop)
static_assert(sizeof(EngineAddressSlot) == 0xb4, "Address slot stride");

struct AddressPool
{
    EngineAddressSlot slots[128];
    byte gap[0x48];
    byte lock[0x28];
    u32 field;
    u16 flags;
    byte state;
};

extern AddressPool g_addressPool; // 0x16068ccc0

static FORCEINLINE void ResetSlot(EngineAddressSlot& slot)
{
    std::memset(&slot.address[0], 0, 8);
    std::memset(&slot.address[1], 0, 8);
    slot.port = 0;
    std::memset(&slot.flag, 0, 1);
    slot.type = 2;
}

template<size_t... I>
static FORCEINLINE void ResetBatch(EngineAddressSlot* slots, std::index_sequence<I...>)
{
    int unused[] = { (ResetSlot(slots[I]), 0)... };
}

// @decomp va=0x1402459c0 symbol=EngineAddressPool_Init status=cleaned name=EngineAddressPool_Init subsys=engine_core
extern "C" DECOMP_NOINLINE AddressPool* EngineAddressPool_Init()
{
    // Walk sixteen addresses per batch, using the port field as the cursor.
    u64 left = 128;
    u64 port = reinterpret_cast<u64>(&g_addressPool.slots[0].port);
    do
    {
        auto* batch = reinterpret_cast<EngineAddressSlot*>(port - offsetof(EngineAddressSlot, port));
        ResetBatch(batch, std::make_index_sequence<16>{});
        _addcarry_u64(0, port, 16 * sizeof(EngineAddressSlot), &port);
        _subborrow_u64(0, left, 16, &left);
    } while (left);

    InitializeCriticalSectionAndSpinCount(g_addressPool.lock, 4000);
    AddressPool& pool = g_addressPool;
    pool.flags = 0;
    pool.field = 0;
    pool.state = 0;
    return &g_addressPool;
}
