#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Pool
{
    u32 first, last, stride, capacity;
    void* data;
    u32 count;
};
struct Index
{
    u32 count, capacity;
    void* data;
    u32* buckets;
    u64 cursor, generation;
    u32 mask;
};
template<int Size> struct Entry
{
    u32 next;
    byte data[Size - 4];
};
struct Counters
{
    u64 values[4];
    u32 count;
};
extern "C"
{
void Init_140414350();
void Setup_140419910();
void Setup_1403EE5C0();
void Setup_1404084E0();
void Setup_140415190();
extern void (*InitLock_141296970)(void*);
extern byte Lock_163F15380[], Lock_163FE9040[], Lock_167181640[], Lock_167198720[], Lock_167198960[];
extern byte Current_14171A08A;
extern u64 Slots_163F151D0[6], Mask_14171AE78, Active_163F15378;
extern byte Map_163F103D0[1024], Map_163F183C0[1024], Map_163FD8FC0[65536];
extern byte Map_163FE9A80[512], Map_163FE9F00[512], Flags_163F187C0[2048], Flags_163FEA100[256];
extern Counters Counters_163FEA2F0, Counters_163FEA350;
extern Pool Pool_163FE8FC0, Pool_163FE8FE0, Pool_167198700, Pool_167198940;
extern Entry<48> Entries_163F153C0[256], Entries_163F18FC0[16384];
extern Entry<16> Entries_167198740[32];
extern Entry<32> Entries_167198980[2048];
extern float Limit_163FEA200, Scale_163FEA204;
extern u64 State_163FE9000;
extern Index Index_167181680, Index_1671916B0;
extern byte Data_1671856B0[], Data_1671916E0[];
extern u32 Buckets_1671816B0[4096], Buckets_1671946E0[4096];
}
template<int Size, int Count>
static FORCEINLINE void Initialize(Pool& pool, Entry<Size> (&entries)[Count])
{
    pool.first = 0;
    pool.last = Count - 1;
    pool.stride = Size;
    pool.capacity = Count;
    pool.data = entries;
    pool.count = 0;

    // The capacity is the sentinel after the final free entry.
    auto* cursor = static_cast<Entry<Size>*>(pool.data);
    u32 i = 0;
    while (i < Count - 1)
        (cursor++)->next = ++i;
    cursor->next = Count;
}
static FORCEINLINE void Initialize(Index& index, byte* data, u32* buckets)
{
    index.count = 0;
    index.capacity = 3072;
    index.data = data;
    index.buckets = buckets;
    index.mask = 4095;
    memset(buckets, -1, 4096 * sizeof(u32));
    index.cursor = 0;
    index.generation = 0;
}
}

// @decomp va=0x1404066e0 symbol=RenderPools_1404066E0 status=cleaned name=RenderPools subsys=rendering
extern "C" DECOMP_NOINLINE void RenderPools_1404066E0()
{
    Init_140414350();
    InitLock_141296970(Lock_163F15380);
    Current_14171A08A = 0xff;
    memset(Slots_163F151D0, 0, sizeof(Slots_163F151D0));
    Mask_14171AE78 = ~0ull;
    memset(Map_163F103D0, 255, sizeof(Map_163F103D0));
    Active_163F15378 = 0;
    InitLock_141296970(Lock_163FE9040);
    memset(Map_163F183C0, -1, sizeof(Map_163F183C0));
    memset(Map_163FD8FC0, -1, sizeof(Map_163FD8FC0));
    memset(Map_163FE9A80, -1, sizeof(Map_163FE9A80));
    memset(Map_163FE9F00, -1, sizeof(Map_163FE9F00));
    memset(Flags_163F187C0, 0, sizeof(Flags_163F187C0));
    memset(Flags_163FEA100, 0, sizeof(Flags_163FEA100));

    memset(Counters_163FEA2F0.values, 0, sizeof(Counters_163FEA2F0.values));
    memset(Counters_163FEA350.values, 0, sizeof(Counters_163FEA350.values));
    Initialize(Pool_163FE8FC0, Entries_163F153C0);
    Initialize(Pool_163FE8FE0, Entries_163F18FC0);
    Limit_163FEA200 = 16.0f;
    Scale_163FEA204 = 0.00008f;
    State_163FE9000 = 0;
    Counters_163FEA2F0.count = 0;
    Counters_163FEA350.count = 0;

    Setup_140419910();
    InitLock_141296970(Lock_167181640);
    Initialize(Index_167181680, Data_1671856B0, Buckets_1671816B0);
    Initialize(Index_1671916B0, Data_1671916E0, Buckets_1671946E0);

    InitLock_141296970(Lock_167198720);
    Initialize(Pool_167198700, Entries_167198740);
    InitLock_141296970(Lock_167198960);
    Initialize(Pool_167198940, Entries_167198980);
    Setup_1403EE5C0();
    Setup_1404084E0();
    Setup_140415190();
}
