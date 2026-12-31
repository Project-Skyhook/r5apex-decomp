// @decomp-flags /Os
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"
#include <cstring>

namespace
{
extern "C" u32 g_SlotSizes_14131ae08[];
extern "C" u64 g_SQMemByVM_14d4f3900[];
extern "C" u64 g_SQMemTotal_14d4f38f8;

struct SlotAllocator
{
    void* slots;
    s32 kind;
    s32 count;
    byte pad[4];
    s32 vmIdx;
};
static_assert(offsetof(SlotAllocator, vmIdx) == 0x14, "VM index offset");
}

// @decomp va=0x140b349d0 symbol=SQStruct_AllocSlots status=cleaned name=SQStruct_AllocSlots subsys=particles
extern "C" DECOMP_NOINLINE void SQStruct_AllocSlots(SlotAllocator* __restrict self)
{
    const s32 kind = self->kind;
    const s32 count = static_cast<s32>(g_SlotSizes_14131ae08[kind]);
    self->count = count;
    const u32 bytes = static_cast<u32>(count) * 24u;
    const auto vmIdx = self->vmIdx;
    auto* bucket = &g_SQMemByVM_14d4f3900[vmIdx];
    const u64 previous = *PointerOps::ThroughSimd(bucket);
    *bucket = previous + bytes;
    void* mem = MemAlloc_Get()->AllocImpl(bytes);
    g_SQMemTotal_14d4f38f8 += bytes;
    self->slots = mem;
    std::memset(mem, 0, static_cast<size_t>(self->count) * 24);
}
