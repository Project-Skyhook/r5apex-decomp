// Physics global shifted table reset helper

#include "tier0/platform.h"

namespace PhysAllocW13B4
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0;
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;
    };

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    struct Entry16
    {
        u8 b[16];
        static FORCEINLINE void* operator new[](size_t n) { return MemAlloc()->Alloc(n); }
    };

    extern "C" u8* g_pTableBase_5bd310;  // 0x168160a58
    extern "C" u32 g_nTableBias_5bd310;  // 0x168160a64
    extern "C" u32 g_nTableShift_5bd310; // 0x168160a68
    extern "C" u64 g_nTableMask_5bd310;  // 0x168160a70
}

using namespace PhysAllocW13B4;

// @decomp va=0x1405bd310 symbol=PhysAlloc_ResetShiftedTable_5bd310 status=matched name=sub_1405bd310 subsys=physics
extern "C" DECOMP_NOINLINE u8* PhysAlloc_ResetShiftedTable_5bd310(void* /*self*/, u32 bias, u32 count)
{
    if (g_pTableBase_5bd310)
    {
        u8* raw = g_pTableBase_5bd310 + (static_cast<u64>(g_nTableBias_5bd310) << 4);
        MemAlloc()->Free(raw);
    }
    g_nTableBias_5bd310 = bias;
    g_pTableBase_5bd310 = nullptr;
    g_nTableShift_5bd310 = bias >> 6;
    g_nTableMask_5bd310 = 0;

    if (count)
    {
        g_nTableMask_5bd310 = (~0ULL) << (bias & 0x3F);
        u8* mem = reinterpret_cast<u8*>(new Entry16[count]);
        g_pTableBase_5bd310 = mem - (static_cast<u64>(bias) << 4);
    }
    return g_pTableBase_5bd310;
}
