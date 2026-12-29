// Engine core: loads map lump data records into the active map structure.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
struct Allocation
{
    void* data;
    size_t size;
    size_t alignment;
};
extern "C"
{
    extern Allocator* g_Allocator_14D40B538;
    Allocator* CreateAllocator_140462930();
    extern unsigned g_Count_16705B9E8;
    extern Allocation g_Allocations_167043860[];
    void* AllocateAligned_1401CB0B0(size_t, size_t);
}

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Lump
{
    int size;
    byte pad[12];
    void* owned;
    void* data;
    byte pad2[13];
    bool external;
    byte reserved[274];

    ~Lump()
    {
        void* memory = owned;
        if (memory)
            GetAllocator()->Free(memory);
    }
};
extern "C" Lump* InitMapLoadHelper_14024C4A0(Lump*, int);

FORCEINLINE void* Allocate(size_t bytes, size_t alignment, unsigned& cursor)
{
    unsigned index = cursor;
    g_Count_16705B9E8 = index + 1;
    void* data = alignment > 16 ? AllocateAligned_1401CB0B0(bytes, alignment) : GetAllocator()->Alloc(bytes);
    Allocation& entry = g_Allocations_167043860[index];
    cursor = g_Count_16705B9E8;
    entry.size = bytes;
    entry.alignment = alignment;
    entry.data = data;
    return data;
}

struct MapData
{
    void* records;
    void* bytes;
    void* indices;
    unsigned recordCount;
    unsigned indexCount;
};
}

// @decomp va=0x140250d00 symbol=LoadMapData_140250D00 status=cleaned name=LoadMapData subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadMapData_140250D00(MapData* data)
{
    Lump records;
    InitMapLoadHelper_14024C4A0(&records, 99);
    Lump indices;
    InitMapLoadHelper_14024C4A0(&indices, 100);
    Lump bytes;
    InitMapLoadHelper_14024C4A0(&bytes, 38);

    size_t recordBytes = records.size;
    size_t indexBytes = indices.size;
    data->recordCount = size_t(recordBytes) / 32;
    data->indexCount = size_t(indexBytes) / 4;
    if (records.external)
    {
        data->records = records.data;
        data->bytes = bytes.data;
        data->indices = indices.data;
    }
    else
    {
        unsigned cursor = g_Count_16705B9E8;
        data->records = Allocate(size_t(data->recordCount) * 32, 32, cursor);
        size_t payloadBytes = bytes.size;
        data->bytes = Allocate(payloadBytes, 16, cursor);
        data->indices = Allocate(size_t(data->indexCount) * 4, 16, cursor);
        memcpy(data->records, records.data, recordBytes);
        memcpy(data->bytes, bytes.data, payloadBytes);
        memcpy(data->indices, indices.data, indexBytes);
    }
}
