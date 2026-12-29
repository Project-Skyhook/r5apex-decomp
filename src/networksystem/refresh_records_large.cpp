// Source Engine networksystem: RefreshRecords implementation.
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

extern "C" int Read_1410A37C0(void*, Record*, size_t, size_t, size_t, size_t*);
extern "C" Record* g_Records_1634F16F8;
extern "C" size_t g_Count_1634F1700;
}
using namespace NetworkStorage;

// @decomp va=0x14032c920 symbol=RefreshRecords_14032C920 status=cleaned name=RefreshRecords subsys=network
extern "C" DECOMP_NOINLINE int RefreshRecords_14032C920(void*, void* reader, size_t count, size_t, int status)
{
    if (status == 0)
    {
        if (g_Records_1634F16F8)
        {
            auto* records = g_Records_1634F16F8;
            EnsureAllocator();
            g_Allocator_14D40B538->methods->release(g_Allocator_14D40B538, records);
            g_Records_1634F16F8 = nullptr;
        }
        g_Count_1634F1700 = 0;
        if (count)
        {
            g_Records_1634F16F8 = new Record[count];
            Read_1410A37C0(reader, g_Records_1634F16F8, count * sizeof(Record), 0, 0xffffffffu, &g_Count_1634F1700);
        }
    }

    EndRead_1410A2BE0(reader);
    return 0;
}
