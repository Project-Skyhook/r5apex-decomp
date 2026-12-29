#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct MemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};

extern "C" MemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* WeaponLimits_Init_140FCBA60(void*);
extern "C" void ResetClientRecord_1408E40A0(u8*);

template<int count>
static DECOMP_FORCEINLINE void ResetIndices(u8* data)
{
    *reinterpret_cast<u16*>(data) = 0xffff;
    ResetIndices<count - 1>(data + 8);
}

template<>
DECOMP_FORCEINLINE void ResetIndices<0>(u8*) {}
}

// @decomp va=0x1408e37d0 symbol=AllocateClientRecord_1408E37D0 status=cleaned name=AllocateClientRecord subsys=client_entities
extern "C" DECOMP_NOINLINE u8* AllocateClientRecord_1408E37D0()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();

    constexpr size_t recordSize = 0x589d8;
    auto record = static_cast<u8*>(g_pMemAlloc_14D40B538->Alloc(recordSize));
    if (record)
    {
        Clear_14119FFD0(record, 0, recordSize);
        WeaponLimits_Init_140FCBA60(record + 0x328);
        WeaponLimits_Init_140FCBA60(record + 0x4c8);
        record[0x668] = 1;
        u8* buffer;
        _ReadWriteBarrier();
        _addcarry_u64(0, 0x579d9, reinterpret_cast<u64>(record), reinterpret_cast<u64*>(&buffer));
        _ReadWriteBarrier();
        *reinterpret_cast<u16*>(record + 0x14d0) = 0xffff;
        ResetIndices<32>(record + 0x243e);
        *reinterpret_cast<u16*>(record + 0x4546) = 0xffff;
        *reinterpret_cast<u16*>(record + 0x4550) = 0xffff;
        *reinterpret_cast<u16*>(record + 0x455a) = 0xffff;
        record[0x579d8] = 0;
        Clear_14119FFD0(buffer, 0, 0x7ff);
        record[0x581d8] = 0;
        Clear_14119FFD0(record + 0x581d9, 0, 0x7ff);
    }
    else
        record = nullptr;
    ResetClientRecord_1408E40A0(record);
    return record;
}
