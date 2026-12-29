// Source Engine: CUtlFixedMemory block growth helpers for 24-byte global and 112-byte instance pools.

#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void unused() = 0;
    virtual void* alloc(size_t) = 0;
};
struct Block
{
    Block* next;
    s64 count;
};
struct FixedMemory
{
    Block* head;
    s64 allocated;
    s64 grow;
};
}
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void Error_140464C60(const char*, ...);
extern "C" FixedMemory g_storage_16069FC30;

// The global 24-byte and instance 112-byte variants use different
// expressions for rounding and advancing the tail pointer.
template <s64 Size>
static FORCEINLINE void GrowBlocks(FixedMemory* self, s64 requested)
{
    s64 count = self->grow;
    if (!count)
        count = self->allocated ? self->allocated : (31 + Size) / Size;
    if (Size == 24)
    {
        if (count < requested)
        {
            s64 end = count + requested - 1;
            count = end - end % count;
        }
    }
    else
    {
        const s64 step = count;
        if (count < requested)
        {
            count += requested - 1;
            count -= count % step;
        }
    }
    self->allocated += count;
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    auto* block = static_cast<Block*>(g_allocator_14D40B538->alloc(sizeof(Block) + count * Size));
    if (!block)
        Error_140464C60("CUtlFixedMemory overflow!\n");
    auto* tail = self->head;
    block->next = nullptr;
    block->count = count;
    if (!tail)
        self->head = block;
    else
    {
        if (Size == 24)
        {
            while (tail->next)
                tail = tail->next;
        }
        else
        {
            while (Block* next = tail->next)
                tail = next;
        }
        tail->next = block;
    }
}

// @decomp va=0x1402a0f60 symbol=GrowFixedMemory24_1402A0F60 status=cleaned name=GrowFixedMemory24_1402A0F60 subsys=engine_core
extern "C" DECOMP_NOINLINE void GrowFixedMemory24_1402A0F60(void*, s64 requested)
{
    if (requested > 0)
        GrowBlocks<24>(&g_storage_16069FC30, requested);
}

// @decomp va=0x1402a1150 symbol=GrowFixedMemory112_1402A1150 status=cleaned name=GrowFixedMemory112_1402A1150 subsys=engine_core
extern "C" DECOMP_NOINLINE void GrowFixedMemory112_1402A1150(FixedMemory* self, s64 requested)
{
    GrowBlocks<112>(self, requested);
}
