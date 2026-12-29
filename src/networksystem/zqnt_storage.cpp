// Network: allocates and initializes per-client network storage.
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"
extern "C" void (*InitLock_141296970)(void*);

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" const void* g_ClientVtable_141349808[];
extern "C" const void* g_ClientSecondaryVtable_141348EC8[];
extern "C" const void* g_ClientBufferBaseVtable_14132BC40[];
extern "C" const void* g_ClientBufferVtable_1413490D8[];
extern "C" bool GetOverflow_1401F9930(void*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(void*, ptrdiff_t);
extern "C" void* ClearClientStorage_14119FFD0(void*, int, size_t);

template <typename T>
__forceinline T& Field(byte* storage, size_t offset)
{
    return *reinterpret_cast<T*>(storage + offset);
}
}

// @decomp va=0x14030c660 symbol=InitializeClientStorage_14030C660 status=cleaned name=InitializeClientStorage subsys=network
extern "C" DECOMP_NOINLINE void* InitializeClientStorage_14030C660(byte* client)
{
    Field<const void*>(client, 0) = g_ClientVtable_141349808;
    Field<const void*>(client, 8) = g_ClientSecondaryVtable_141348EC8;

    Field<volatile u64>(client, 0x186a8) = 0;
    Field<volatile u64>(client, 0x186b0) = 0;
    Field<volatile u64>(client, 0x186b8) = 0;
    Field<volatile u16>(client, 0x186d0) = 0;
    Field<unsigned>(client, 0x186f8) &= ~3u;
    Field<decltype(&GetOverflow_1401F9930)>(client, 0x186e8) = GetOverflow_1401F9930;
    Field<decltype(&PutOverflow_14047F000)>(client, 0x186f0) = PutOverflow_14047F000;
    auto* first = reinterpret_cast<u64*>(client + 0x48718);
    Field<u64>(client, 0x186c0) = 0;
    Field<u64>(client, 0x186c8) = 0;
    Field<unsigned>(client, 0x186d4) = 0;
    Field<u64>(client, 0x186e0) = 0;
    Field<u64>(client, 0x186d8) = 0;
    if (first)
    {
        
        memset(first, 0, 8);
    }

    Field<u64>(client, 0x48720) = 0;
    _WriteBarrier();
    Field<u64>(client, 0x48728) = 0;
    Field<u64>(client, 0x48730) = 0;
    Field<unsigned>(client, 0x48738) = 0;
    Field<u64>(client, 0x48750) = 0;
    Field<unsigned>(client, 0x48758) = 0;
    Field<u64>(client, 0x48760) = 0;
    Field<u64>(client, 0x48768) = 0;
    Field<u64>(client, 0x48770) = 0;
    Field<unsigned>(client, 0x48778) = 0;

    Field<const void* volatile>(client, 0x487c0) = g_ClientBufferBaseVtable_14132BC40;
    auto* allocator = g_Allocator_14D40B538;
    Field<u64>(client, 0x48840) = 0;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* storage = allocator->methods->Allocate(allocator, 0xc0001);
    Field<unsigned>(client, 0x48868) = 0;
    Field<void*>(client, 0x4a3c8) = storage;
    InitLock_141296970(client + 0x48800);

    Field<u16>(client, 0x48848) = 0;
    _WriteBarrier();
    Field<u64>(client, 0x4884c) = 0;
    Field<u64>(client, 0x48854) = 0;
    Field<u64>(client, 0x48870) = 0;
    Field<u64>(client, 0x48878) = 0;
    Field<unsigned>(client, 0x48860) = 0;
    Field<u64>(client, 0x48880) = 0;
    Field<byte>(client, 0x4a088) = 0;
    Field<byte>(client, 0x4a3d0) = 0;
    Field<int>(client, 0x4885c) = -1;
    Field<unsigned>(client, 0x48864) = 0;
    ClearClientStorage_14119FFD0(client + 0x4a0c8, 0, 0x300);
    ClearClientStorage_14119FFD0(client + 0x48888, 0, 0x1800);
    Field<const void*>(client, 0x487c0) = g_ClientBufferVtable_1413490D8;
    auto* tail = reinterpret_cast<u64*>(client + 0x4a404);
    if (tail)
    {
        
        memset(tail, 0, 8);
        memset(tail + 1, 0, 8);
    }
    return client;
}
