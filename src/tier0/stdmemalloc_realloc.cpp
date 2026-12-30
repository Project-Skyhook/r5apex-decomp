#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct MemHeapA
{
    u8 pad00[0xf0048];
    u64 base; // +0xf0048
};

struct MemHeapB
{
    u8 pad00[0x8048];
    u64 base; // +0x8048
};

struct StdMemAllocVtbl
{
    u8 pad00[0x118];
    void* (__fastcall* AllocFallback)(void* self, void* p, size_t n); // +0x118
};

struct CStdMemAlloc
{
    StdMemAllocVtbl* vtbl;
    u8 pad08[0x08];
    u8 poolA[0x10c0]; // +0x10
    MemHeapA* pHeapA; // +0x10d0
    u8 pad10D8[0x08];
    u8 poolB[0x10c0]; // +0x10e0
    MemHeapB* pHeapB; // +0x21a0
};

extern "C" void* __fastcall HeapA_Realloc_14045F880(void* pool, void* p, size_t n); // 0x14045f880
extern "C" void* __fastcall HeapB_Realloc_14045F280(void* pool, void* p, size_t n); // 0x14045f280
extern "C" void* __fastcall ResizeWithRetry_140461D60(void* p, size_t n); // 0x140461d60
}

// @decomp va=0x140461fc0 symbol=CStdMemAlloc_Realloc status=cleaned name=CStdMemAlloc__vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CStdMemAlloc_Realloc(CStdMemAlloc* self, void* p, size_t n)
{
    if (!p)
        return self->vtbl->AllocFallback(self, p, n);
    auto* allocator = self;
    u64 baseA = self->pHeapA->base;
    if ((u64)p >= baseA && (s64)((u64)p - baseA) < 0xf000000)
        return HeapA_Realloc_14045F880(allocator->poolA, reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(p)))), n);
    u64 baseB = self->pHeapB->base;
    if ((u64)p >= baseB && (s64)((u64)p - baseB) < 0x2000000)
        return HeapB_Realloc_14045F280(allocator->poolB, reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(p)))), n);
    return ResizeWithRetry_140461D60(p, n);
}
