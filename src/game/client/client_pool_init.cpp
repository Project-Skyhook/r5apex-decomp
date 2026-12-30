// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <utility>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client subsystem: client pool initialization.
// ---------------------------------------------------------------------------

namespace
{
#pragma pack(push, 4)
struct Slot
{
    int countHeader;
    u16 type;
    u8 enabledHeader, spare;
    u64 values[6];
    int count, pad;
    u64 data;
    int mode, pad2;
    u64 context, handles, scale;
    int status;
    u64 next;
    u8 enabled, pad3[3];
    u64 owner;
    int active;
    u64 state;
    int flags;
    u8 ready, pad4[3];
    int target;
    u8 pad5[12];
    u8 valid, pad6[3];

    FORCEINLINE void Reset(bool first) volatile
    {
        if (first)
            handles = ~u64(0);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
        values[4] = 0;
        values[5] = 0;
        count = 0;
        data = 0;
        mode = 0;
        context = 0;
        handles = ~u64(0);
        scale = 0x3f800000;
        next = 0;
        enabled = 0;
        status = 0;
        owner = 0;
        state = 0;
        flags = 0;
        ready = 0;
        valid = 0;
        active = 1;
        target = -1;
    }
};
#pragma pack(pop)

struct Pool { Slot slots[32]; };
static_assert(sizeof(Slot) == 0xa8, "Slot stride");

template<size_t... I>
static FORCEINLINE void ResetBatch(Slot* slots, std::index_sequence<I...>*)
{
    int reset[] = { (slots[I].Reset(I == 0), 0)... };
    (void)reset;
}
}

extern "C" Pool g_clientPool_16432AAC0;

extern "C" u8 g_clientBuffer_16432BFC8[];
extern "C" void (*ClearBuffer_1412969B8)(void*, size_t);

// @decomp va=0x140644470 symbol=ClientPool_Init_140644470 status=cleaned name=ClientPool_Init subsys=client_entities
extern "C" DECOMP_NOINLINE Pool* ClientPool_Init_140644470()
{
    u64 left = 32;
    u64 slots = reinterpret_cast<u64>(g_clientPool_16432AAC0.slots) + 0x1c;
    do
    {
        ResetBatch(reinterpret_cast<Slot*>(slots - 0x1c), static_cast<std::make_index_sequence<8>*>(nullptr));
        // Keep the byte address and slot counter independent in the unrolled loop.
        slots = _mm_cvtsi128_si64(_mm_cvtsi64_si128(slots + 8 * sizeof(Slot)));
        left = _mm_cvtsi128_si64(_mm_cvtsi64_si128(left)) - 8;
    } while (left);
    ClearBuffer_1412969B8(g_clientBuffer_16432BFC8, 4000);
    auto& head = g_clientPool_16432AAC0.slots[0];
    head.countHeader = 0;
    head.type = 0;
    head.enabledHeader = 0;
    return &g_clientPool_16432AAC0;
}

namespace
{
struct ClientRecord
{
    byte data[0x104];
    int index;
    bool active;
    byte reserved[0x13];

    FORCEINLINE void Reset()
    {
        index = -1;
        active = false;
    }
};

struct ClientRecordList
{
    int count;
    ClientRecord records[64];
};

static_assert(sizeof(ClientRecord) == 0x11c, "Client record size");

template<size_t... I>
static FORCEINLINE void ResetRecords(ClientRecord* records, std::index_sequence<I...>*)
{
    int reset[] = { (records[I].Reset(), 0)... };
    (void)reset;
}

extern "C" ClientRecordList g_ClientRecords_1643263B0;
}

// @decomp va=0x140696c20 symbol=InitClientRecordList status=cleaned name=InitClientRecordList subsys=client_entities
extern "C" DECOMP_NOINLINE ClientRecordList* InitClientRecordList()
{
    ResetRecords(g_ClientRecords_1643263B0.records, static_cast<std::make_index_sequence<64>*>(nullptr));
    g_ClientRecords_1643263B0.count = 0;
    return &g_ClientRecords_1643263B0;
}

extern "C" void* g_EntityClassHead_1696CE888;

// @decomp va=0x140696c10 symbol=EntityClassList_Clear status=cleaned name=C_EntityClassList::Clear subsys=client_entities
extern "C" DECOMP_NOINLINE void EntityClassList_Clear()
{
    g_EntityClassHead_1696CE888 = nullptr;
}
