// @decomp-ltcg
#include "tier0/memalloc.h"

namespace
{
struct MapLoadHelper
{
    u32 size;
    int offset;
    int version;
    void* ownedBuffer;
    const void* data;
    byte reserved[0x120];
    ~MapLoadHelper();
};

struct MapRenderData
{
    byte reserved[0xe8];
    u32* lightPages;
    u32 lightPageCount;
};

struct LumpAllocation
{
    void* data;
    size_t size;
    size_t alignment;
};

extern "C" MapRenderData* g_LoadMapRenderData_14B37CA50;
extern "C" int g_MapVersion_1666EC6C4;
extern "C" u32 g_AllocationCount_16705B9E8;
extern "C" LumpAllocation g_Allocations_167043860[];
extern "C" void Error_140464C60(const char*, ...);
extern "C" MapLoadHelper* InitMapLoadHelper_14024C4A0(MapLoadHelper*, int);

inline MapLoadHelper::~MapLoadHelper()
{
    if (void* data = ownedBuffer)
    {
        auto* allocator = MemAlloc_Get();
        allocator->FreeImpl(data);
    }
}
}

// @decomp va=0x14024d750 symbol=LoadRealtimeLightPages_14024D750 status=cleaned name=LoadRealtimeLightPages subsys=engine_core
extern "C" void LoadRealtimeLightPages_14024D750()
{
    MapLoadHelper lump;
    InitMapLoadHelper_14024C4A0(&lump, 0x7a);
    if (g_MapVersion_1666EC6C4 < 47)
        return;

    const u32 size = lump.size;
    MapRenderData* world = g_LoadMapRenderData_14B37CA50;
    if (!size)
        return;
    constexpr u32 entriesPerPage = 63;
    constexpr size_t pageSize = sizeof(u16) * entriesPerPage;
    const u32 pageCount = static_cast<u32>(static_cast<size_t>(size) / pageSize);
    if (static_cast<size_t>(pageCount) * pageSize != size)
    {
        Error_140464C60("Odd LUMP_LIGHTMAP_DATA_REAL_TIME_LIGHT_PAGES lump size %d for num of pages %d.\n",
                       static_cast<u32>(size), pageCount);
    }

    const u32 allocationIndex = g_AllocationCount_16705B9E8++;
    const u32 count = pageCount * entriesPerPage;
    const size_t bytes = static_cast<size_t>(count) * sizeof(u32);
    auto* allocator = MemAlloc_Get();
    auto* pages = static_cast<u32*>(allocator->AllocImpl(bytes));
    u32 i = 0;
    LumpAllocation& allocation = g_Allocations_167043860[allocationIndex];
    allocation.size = bytes;
    allocation.alignment = 16;
    allocation.data = pages;
    if (count)
    {
        const auto* source = static_cast<const u16*>(lump.data);
        for (; i < count; ++i)
            pages[i] = source[i];
    }
    world->lightPages = pages;
    world->lightPageCount = pageCount;
}
