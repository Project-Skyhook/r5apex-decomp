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
extern "C" void ResetServerRecord_140C73860(u8*);

template<int count>
static DECOMP_FORCEINLINE void ResetIndices(u8* data)
{
    *reinterpret_cast<u16*>(data) = 0xffff;
    ResetIndices<count - 1>(data + 8);
}

template<>
DECOMP_FORCEINLINE void ResetIndices<0>(u8*) {}
}

// @decomp va=0x140c72bc0 symbol=AllocateServerRecord_140C72BC0 status=cleaned name=AllocateServerRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* AllocateServerRecord_140C72BC0()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();

    constexpr size_t recordSize = 0x580a8;
    auto record = static_cast<u8*>(g_pMemAlloc_14D40B538->Alloc(recordSize));
    if (record)
    {
        Clear_14119FFD0(record, 0, recordSize);
        WeaponLimits_Init_140FCBA60(record + 0x33c);
        WeaponLimits_Init_140FCBA60(record + 0x4dc);
        record[0x67c] = 1;
        u8* buffer;
        _ReadWriteBarrier();
        _addcarry_u64(0, 0x570a5, reinterpret_cast<u64>(record), reinterpret_cast<u64*>(&buffer));
        _ReadWriteBarrier();
        *reinterpret_cast<u16*>(record + 0x14e8) = 0xffff;
        ResetIndices<32>(record + 0x2456);
        *reinterpret_cast<u16*>(record + 0x455e) = 0xffff;
        *reinterpret_cast<u16*>(record + 0x4568) = 0xffff;
        *reinterpret_cast<u16*>(record + 0x4572) = 0xffff;
        record[0x570a4] = 0;
        Clear_14119FFD0(buffer, 0, 0x7ff);
        record[0x578a4] = 0;
        Clear_14119FFD0(record + 0x578a5, 0, 0x7ff);
    }
    else
        record = nullptr;
    ResetServerRecord_140C73860(record);
    return record;
}

