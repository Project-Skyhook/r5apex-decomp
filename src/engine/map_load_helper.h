#pragma once

#include "tier0/memalloc.h"
#include <cstddef>

namespace MapLoading
{
struct MapLoadHelper
{
    s32 size, fileOffset, version;
    void* ownedBuffer;
    const void* data;
    void* reserved;
    s32 readSize;
    bool loaded, external, externalValid;
    s32 index;
    byte reserved38[0x108];

    ~MapLoadHelper();
};

static_assert(offsetof(MapLoadHelper, external) == 0x2d, "External lump flag offset");
static_assert(sizeof(MapLoadHelper) == 0x140, "Map load helper size");

struct LumpAllocation
{
    void* data;
    size_t size;
    size_t alignment;
};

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
