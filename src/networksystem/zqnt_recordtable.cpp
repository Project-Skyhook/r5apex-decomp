// Reads record entries from an async reader and swaps in a refreshed lookup table under lock.
#include "tier0/platform.h"
#include <intrin.h>

namespace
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
    byte data[52];
    int type;
    byte tail[40];

    static void* operator new[](size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }
};

extern "C" void EndRead_1410A2BE0(void*);

extern "C" int Read_1410A37C0(void*, Record*, size_t, size_t, size_t, size_t*);

struct EntryList
{
    void* entries;
    size_t capacity;
    size_t growth;
    int count;
};

extern "C" void OuterVec_ClearPurge_1401D1990(EntryList*);
extern "C" void OuterVec_AddMultiple_1401D1BE0(EntryList*, int, int);

struct Table
{
    EntryList blocks;
    byte reserved[2];
    bool initialized;
    int indexMask;

    static FORCEINLINE void* operator new(size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }

    FORCEINLINE Table()
    {
        blocks.entries = nullptr;
        _WriteBarrier();
        blocks.capacity = 0;
        blocks.growth = 0;
        blocks.count = 0;
        OuterVec_ClearPurge_1401D1990(&blocks);
        OuterVec_AddMultiple_1401D1BE0(&blocks, blocks.count, 256);
        initialized = true;
        indexMask = 255;
    }
};

extern "C" void AddRecord_14032D4D0(Record*, Table*);
extern "C" void DestroyTable_14032CBF0(Table*);
extern "C" Table* g_Table_1634F1708;
struct CriticalSection { u64 data[5]; };
extern "C" CriticalSection g_Lock_1634F1668;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// @decomp va=0x14032ca20 symbol=RefreshRecordTable_14032CA20 status=cleaned name=RefreshRecordTable subsys=network
extern "C" DECOMP_NOINLINE int RefreshRecordTable_14032CA20(void*, void* reader, size_t count, size_t, int status)
{
    if (!status)
    {
        size_t read = 0;
        Table* table = new Table;
        if (count)
        {
            Record* records = new Record[count];
            if (!Read_1410A37C0(reader, records, count * sizeof(Record), 0, 0xffffffffu, &read))
            {
                for (int i = 0; size_t(i) < count; ++i)
                    if (records[i].type == 2)
                        AddRecord_14032D4D0(&records[i], table);
            }
            EnsureAllocator();
            g_Allocator_14D40B538->methods->release(g_Allocator_14D40B538, records);
        }
        EnterCriticalSection(&g_Lock_1634F1668);
        if (g_Table_1634F1708)
            DestroyTable_14032CBF0(g_Table_1634F1708);
        g_Table_1634F1708 = table;
        LeaveCriticalSection(&g_Lock_1634F1668);
    }
    EndRead_1410A2BE0(reader);
    return 0;
}
