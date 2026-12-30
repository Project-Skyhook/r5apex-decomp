#include "tier0/platform.h"
#include <windows.h>
#include <intrin.h>

namespace
{
struct IRenderResVtbl
{
    void* pad00[2];
    void (__fastcall* Release)(void* self); // +0x10
};

struct IRenderRes
{
    IRenderResVtbl* vtbl;
};

struct RenderSlot
{
    u8 pad00[0x08];
    s32 stride;         // +0x08
    u16 count;          // +0x0c
    u16 slotIndex;      // +0x0e
    s32 handle;         // +0x10
    u32 pad14;
    IRenderRes* resA;   // +0x18
    u64 pad20;
    IRenderRes* resB;   // +0x28
};

struct RenderIndexSlot
{
    u32 size;            // +0x00
    u16 bitIndex;        // +0x04
    u16 pad06;
    IRenderRes* resA;  // +0x08
    u64 pad10;
    IRenderRes* resB; // +0x18
};

struct RenderBitTable
{
    u8 pad00[0x780];
    u64 vertexMasks[0x139 + 5];
    u64 indexMasks[0x139 + 5];
};
static_assert(offsetof(RenderBitTable, indexMasks) == 0x1170, "index mask offset");

extern "C" {
    extern CRITICAL_SECTION g_BufferLock_163F0F380;
    extern RenderBitTable g_RenderBits_1671FC880;
    extern s32 g_VertexBytes_14D3FC4C8;
    extern u32 g_IndexBytes_14D3FC4C4;
    void RenderTriple_Release(s32 handle);
}
}

// @decomp va=0x140408430 symbol=Render_ReleaseIndexSlot status=cleaned name=sub_140408430 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ReleaseIndexSlot(RenderIndexSlot* slot)
{
    EnterCriticalSection(&g_BufferLock_163F0F380);
    u32 idx = slot->bitIndex;
    u32 word = idx >> 6;
    g_RenderBits_1671FC880.indexMasks[word] -= (1ull << (idx & 0x3f));
    g_RenderBits_1671FC880.indexMasks[0x139 + (word >> 6)] &= ~(1ull << (word & 63));
    LeaveCriticalSection(&g_BufferLock_163F0F380);

    if (slot->resB)
    {
        slot->resB->vtbl->Release(slot->resB);
        slot->resB = nullptr;
    }
    slot->resA->vtbl->Release(slot->resA);
    slot->resA = nullptr;
    _ReadBarrier();
    g_IndexBytes_14D3FC4C4 += slot->size * -2;
}

// @decomp va=0x1404081f0 symbol=Render_ReleaseVertexSlot status=cleaned name=sub_1404081f0 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ReleaseVertexSlot(RenderSlot* slot)
{
    EnterCriticalSection(&g_BufferLock_163F0F380);
    u32 idx = slot->slotIndex;
    u32 word = idx >> 6;
    g_RenderBits_1671FC880.vertexMasks[word] -= (1ull << (idx & 63));
    g_RenderBits_1671FC880.vertexMasks[0x139 + (word >> 6)] &= ~(1ull << (word & 63));
    LeaveCriticalSection(&g_BufferLock_163F0F380);
    if (slot->resB)
    {
        slot->resB->vtbl->Release(slot->resB);
        slot->resB = nullptr;
    }
    slot->resA->vtbl->Release(slot->resA);
    slot->resA = nullptr;
    _ReadBarrier();
    if (slot->handle != -1)
        RenderTriple_Release(slot->handle);
    g_VertexBytes_14D3FC4C8 -= slot->count * slot->stride;
}
