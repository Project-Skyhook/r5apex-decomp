// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SlotDescriptor
{
    u16 id;
    u16 offset;
    u8 flags;
    u8 type;
};
struct RenderSlots
{
    SlotDescriptor* descriptors;
    u8* data;
};
extern "C" void Release_1403DCE40(u8*, void**);
}

// @decomp va=0x1403dd8c0 symbol=ReleaseIndexedRenderSlot_1403DD8C0 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseIndexedRenderSlot_1403DD8C0(RenderSlots* slots, int index)
{
    auto* descriptor = &slots->descriptors[index];
    auto* slot = reinterpret_cast<void**>(slots->data + descriptor->offset);
    Release_1403DCE40(reinterpret_cast<u8*>(descriptor), slot);
    auto address = reinterpret_cast<uintptr_t>(&slots->descriptors[index].type);
    const auto subOffset = address & 3;
    address -= subOffset;
    const u8 shift = static_cast<u8>(subOffset * 8);
    volatile long* flags = reinterpret_cast<volatile long*>(address);
    const long mask = ~(0x80u << shift);
    int previous;
    do
    {
        previous = *flags;
    } while (_InterlockedCompareExchange(flags, _mm_cvtsi128_si32(_mm_cvtsi32_si128(mask)) & previous, previous) != previous);
    *slot = nullptr;
    _ReadWriteBarrier();
}
