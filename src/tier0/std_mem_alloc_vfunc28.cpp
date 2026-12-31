#include "tier0/pointer_bits.h"
// @decomp va=0x1404627c0 symbol=CStdMemAlloc_vfunc28_1404627C0 status=cleaned subsys=engine_core
#include "tier0/platform.h"

namespace
{
struct MemPool
{
    u8 pad[0x60];
};
static_assert(sizeof(MemPool) == 0x60, "MemPool");

struct CStdMemAlloc
{
    u8 pad00[0x410];
    MemPool smallPools[34]; // +0x410
    u8 pad10d0[0x14e0 - 0x10d0];
    MemPool largePools[34]; // +0x14e0
    u8 pad21a0[0x21c0 - 0x21a0];
    u8 cs[0x28];            // +0x21c0
    u8 compacting;          // +0x21e8
};

extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" void LargePool_Compact_140460720(MemPool*, s32);
extern "C" void SmallPool_Compact_1404601B0(MemPool*, s32);
extern "C" void Heap_Compact_1404615A0();
} // namespace

extern "C" DECOMP_NOINLINE void CStdMemAlloc_vfunc28_1404627C0(CStdMemAlloc* self)
{
    if (!TryEnterCriticalSection(PointerOps::ThroughSimd(self->cs)))
        return;
    if (self->compacting)
    {
        LeaveCriticalSection(self->cs);
        return;
    }
    self->compacting = 1;
    for (int i = 0; i < 34; ++i)
        LargePool_Compact_140460720(&self->largePools[i], 0);
    for (int i = 0; i < 34; ++i)
        SmallPool_Compact_1404601B0(&self->smallPools[i], 0);
    Heap_Compact_1404615A0();
    self->compacting = 0;
    LeaveCriticalSection(self->cs);
}
