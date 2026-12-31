#include "map_load_helper.h"
#include "tier0/pointer_bits.h"
#include <cstring>

using namespace MapLoading;

extern "C" char g_MapName_1666ED300[];
extern "C" char* FormatTemp_140210860(const char*, ...);

// @decomp va=0x140222af0 symbol=BSP_LoadLump status=cleaned name=sub_140222af0 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 BSP_LoadLump(s32 lumpId, void** outPtr, const char* name)
{
    MapLoadHelper info;
    InitMapLoadHelper_14024C4A0(PointerOps::ThroughSimd(&info), lumpId);
    u32 count = 0;
    *outPtr = nullptr;
    const s32 size = info.size;
    if (size != 0)
    {
        if (size & 3)
        {
            Error_140464C60("%s lump has bad size %i\n", name, size);
        }
        else
        {
            count = static_cast<u32>(size) >> 2;
            if (info.external)
            {
                *outPtr = const_cast<void*>(info.data);
            }
            else
            {
                FormatTemp_140210860("%s [%s]", g_MapName_1666ED300, name);
                const u32 slot = g_AllocationCount_16705B9E8;
                g_AllocationCount_16705B9E8 = slot + 1;
                const size_t bytes = static_cast<u32>(size);
                IMemAlloc* allocator = MemAlloc_Get();
                void* p = allocator->AllocImpl(bytes);
                g_Allocations_167043860[slot].size = bytes;
                g_Allocations_167043860[slot].alignment = 4;
                g_Allocations_167043860[slot].data = p;
                std::memcpy(p, info.data, bytes);
                *outPtr = p;
            }
        }
    }
    return count;
}
