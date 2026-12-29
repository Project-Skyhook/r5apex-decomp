// Source Engine networksystem: ReadRecords implementation.
#include "tier0/platform.h"

namespace NetworkStorage
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
}


struct Record
{
    byte data[96];

    static void* operator new[](size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }
};

extern "C" void EndRead_1410A2BE0(void*);

extern "C" int Read_1410A3700(void*, Record*, size_t, size_t, size_t, size_t*);
}
using namespace NetworkStorage;

// @decomp va=0x140330b20 symbol=ReadRecords_140330B20 status=cleaned name=ReadRecords subsys=network
extern "C" DECOMP_NOINLINE int ReadRecords_140330B20(void*, void* reader, size_t count, size_t total, int status)
{
    size_t received = 0;
    if (!status && total && total == count)
    {
        Record* data = new Record[count];
        status = Read_1410A3700(reader, data, count * sizeof(Record), 0, count, &received);
    }

    EndRead_1410A2BE0(reader);
    return status;
}
