// Initializes the global server object, client slots, allocators, and synchronization primitives.
#include "tier0/platform.h"
#include <intrin.h>

#include <string.h>
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void *Allocate(size_t) = 0;
};
struct Buffer
{
    byte *data;
    ptrdiff_t capacity, grow, get, put;
    u16 flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer *, ptrdiff_t);
    bool (*putOverflow)(Buffer *, ptrdiff_t);
    unsigned swapped;
};
struct Slot
{
    int index;
    void *object;
    Slot() { object = nullptr; index = 0; }
};
struct Record
{
    Buffer buffer;
    byte reserved[0xf840 - sizeof(Buffer)];
};
struct AlignedHeap
{
    byte *(*allocate)(AlignedHeap *, size_t, size_t);
};

extern "C" Allocator *g_Allocator_14D40B538;
extern "C" Allocator *CreateAllocator_140462930();
extern "C" AlignedHeap g_Heap_14171C180;
extern "C" bool GetOverflow_1401F9930(Buffer *, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer *, ptrdiff_t);
extern "C" void *InitializeClientStorage_14030C660(byte *);
extern "C" void InitElement_14030CA50(void *);
extern "C" void ConstructArray_1401B32C0(void *, size_t, size_t, void (*)(void *));
extern "C" void *Clear_14119FFD0(void *, int, size_t);
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void *, unsigned long);
extern "C" byte g_ServerMethods_141348E40[];
extern "C" __declspec(align(64)) byte g_Server_16073AE00[0x2db6600];

template<class T> FORCEINLINE T &Field(size_t address)
{
    return *reinterpret_cast<T *>(g_Server_16073AE00 + (address - 0x16073ae00));
}

static FORCEINLINE void InitState(byte *p)
{
    *reinterpret_cast<u64 *>(p) = 0;
    *reinterpret_cast<int *>(p + 8) = 0;
    *reinterpret_cast<int *>(p + 12) = -1;
    *reinterpret_cast<int *>(p + 16) = 0;
    p[20] = 0;
    p[21] = 1;
    *reinterpret_cast<u64 *>(p + 24) = 0;
    *reinterpret_cast<u64 *>(p + 32) = 0;
    *reinterpret_cast<u64 *>(p + 40) = 0;
    *reinterpret_cast<u64 *>(p + 48) = 0;
}

static FORCEINLINE void InitQueue(byte *p)
{
    *reinterpret_cast<u64 *>(p) = 0;
    *reinterpret_cast<u64 *>(p + 8) = 0;
    *reinterpret_cast<u64 *>(p + 64) = 0;
    *reinterpret_cast<u64 *>(p + 128) = 0;
    *reinterpret_cast<u64 *>(p + 192) = 0;
    *reinterpret_cast<u64 *>(p + 256) = 0;
}
}

// @decomp va=0x14030c1a0 symbol=InitServer_14030C1A0 status=cleaned name=InitServer subsys=network
extern "C" DECOMP_NOINLINE byte *InitServer_14030C1A0()
{
    Field<void *>(0x16073ae00) = g_ServerMethods_141348E40;
    InitState(&Field<byte>(0x16073aef0));
    byte *client = &Field<byte>(0x16073b200);
    for (size_t i = 128; i; --i, client += 0x4a4c0)
        InitializeClientStorage_14030C660(client);

    Field<__m128i>(0x162c61210) = _mm_set_epi64x(1024, 0);
    Field<u64>(0x162c61220) = 0;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Field<void *>(0x162c61210) = g_Allocator_14D40B538->Allocate(0xa000);
    Field<int>(0x162c61228) = 0;
    Field<__m128i>(0x162c612c0) = _mm_setzero_si128();
    Field<u64>(0x162c612d0) = 0;
    Field<int>(0x162c612d8) = 0;

    Record *record = &Field<Record>(0x162c6ffa0);
    for (size_t i = 130; i; --i, ++record)
    {
        Buffer &b = record->buffer;
        b.data = nullptr;
        b.capacity = 0;
        *reinterpret_cast<ptrdiff_t*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)&b.grow))) = 0;
        *reinterpret_cast<u16*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)&b.flags))) = 0;
        b.swapped &= ~3u;
        b.get = 0;
        b.put = 0;
        b.tabs = 0;
        b.offset = 0;
        b.maxPut = 0;
        b.getOverflow = GetOverflow_1401F9930;
        b.putOverflow = PutOverflow_14047F000;
        ConstructArray_1401B32C0(reinterpret_cast<byte *>(record) + 0x85c, 80, 10, InitElement_14030CA50);
    }
    Field<u64>(0x1634423c0) = 0;
    Clear_14119FFD0(&Field<byte>(0x163442400), 0, 0x18000);
    Clear_14119FFD0(&Field<byte>(0x16345a400), 255, 0x4000);
    Clear_14119FFD0(&Field<byte>(0x16345e400), 0, 0x40000);
    Field<byte>(0x16349e404) = 0;
    Field<int>(0x16349e400) = 0;
    Clear_14119FFD0(&Field<byte>(0x16349e408), 0, 0x40000);
    InitState(&Field<byte>(0x1634de420));
    InitializeCriticalSectionAndSpinCount(&Field<byte>(0x1634e13a8), 4000);
    Field<u16>(0x1634e13d4) = 0;
    Field<int>(0x1634e13d0) = 0;
    Field<byte>(0x1634e13d6) = 0;
    Slot *slot = &Field<Slot>(0x1634e13d8) + 1;
    size_t remaining = 4096;
    do
    {
        slot[-1].object = nullptr;
        slot[-1].index = 0;
        slot[0].object = nullptr;
        slot[0].index = 0;
        slot[1].object = nullptr;
        slot[1].index = 0;
        slot[2].object = nullptr;
        slot[2].index = 0;
        slot += 4;
        remaining -= 4;
    } while (remaining > 0);
    Field<u64>(0x162c61200) = 0;
    _mm_store_si128(&Field<__m128i>(0x16073aec0), _mm_castps_si128(_mm_setzero_ps()));
    _mm_store_si128(&Field<__m128i>(0x16073aed0), _mm_castpd_si128(_mm_setzero_pd()));
    Field<u64>(0x16073aee0) = 0;
    Field<u64>(0x162c61234) = 0;
    Field<int>(0x162c61230) = 0;
    Field<u64>(0x16073ae0c) = 1;
    Field<u16>(0x16073ae14) = 0;
    Field<byte>(0x16073ae55) = 0;
    Field<byte>(0x16073ae95) = 0;
    Field<int>(0x16073aebc) = 0;
    Field<u64>(0x16073af28) = 0;
    Field<u64>(0x16073b1b8) = 0;
    Field<int>(0x16073b1c0) = 0;
    Field<int>(0x16073b1b4) = 0;
    Field<float>(0x16073b1d0) = 0.0167f;
    Field<float>(0x16073b1d4) = 1.0f;
    Clear_14119FFD0(&Field<byte>(0x162c6123c), 1, 128);
    Field<byte>(0x16073aeea) = 0;
    Field<int>(0x16073aeb8) = 1;
    Field<byte>(0x16073af30) = 0;
    Field<int>(0x16073afb0) = 0;
    Field<u64>(0x1634de410) = 0;
    Field<byte>(0x1634f13e0) = 0;
    Field<u64>(0x16073b1c8) = 2;

    byte *storage = g_Heap_14171C180.allocate(&g_Heap_14171C180, 0x110c80, 64);
    *reinterpret_cast<u64 *>(storage + 0x108580) = 0;
    *reinterpret_cast<int *>(storage + 0x108588) = 0;
    InitQueue(storage + 0x1085c0);
    InitQueue(storage + 0x108700);
    InitQueue(storage + 0x108840);
    InitQueue(storage + 0x108980);
    InitQueue(storage + 0x110b00);
    Clear_14119FFD0(storage, 0, 0x110c80);
    Field<byte *>(0x1634de408) = storage;
    Field<byte>(0x162c61208) = 0;
    Field<int>(0x1634de4c4) = 0;
    return g_Server_16073AE00;
}
