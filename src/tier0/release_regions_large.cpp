// Tier0 memory region release routine
#include "tier0/platform.h"

namespace
{
struct MemoryInfo
{
    void* base;
    void* allocation;
    unsigned protection;
    size_t size;
    unsigned state, access, type;
};
static_assert(sizeof(MemoryInfo) == 48, "Memory region layout");
extern "C" __declspec(dllimport) size_t VirtualQuery(const void*, MemoryInfo*, size_t);
extern "C" __declspec(dllimport) int VirtualFree(void*, size_t, unsigned);
}

// @decomp va=0x1404662a0 symbol=ReleaseRegions_1404662A0 status=cleaned name=ReleaseRegions subsys=engine_core
extern "C" DECOMP_NOINLINE int ReleaseRegions_1404662A0(void*, byte* address, size_t bytes)
{
    while (bytes)
    {
        MemoryInfo region;
        if (!VirtualQuery(address, &region, sizeof(region)) ||
            region.base != address || region.allocation != address ||
            region.state != 0x1000 || region.size > bytes ||
            !VirtualFree(address, 0, 0x8000))
            return -1;
        address += region.size;
        bytes -= region.size;
    }
    return 0;
}
