// @decomp-flags /GA
#include "tier0/platform.h"

namespace ArenaAlloc
{

struct IAllocator
{
    void* (*Alloc)(IAllocator* self, size_t size, size_t align);
    void (*Free)(IAllocator* self, void* ptr);
};

struct ArenaBlock
{
    ArenaBlock* next; // +0x00
    u32 capacity;     // +0x08
    u32 used;         // +0x0C
};

struct Arena
{
    IAllocator* alloc; // +0x00
    u32 blockSize;     // +0x08
    u32 pad0C;         // +0x0C
    u64 pad10;         // +0x10
    ArenaBlock* cur;   // +0x18
};

// Allocates a block from the arena, allocating and chaining a new slab if the current block lacks capacity.
// @decomp va=0x140437fb0 symbol=Arena_Alloc_140437FB0 status=cleaned name=Arena::Alloc subsys=rendering
extern "C" void* Arena_Alloc_140437FB0(Arena* arena, u32 size)
{
    ArenaBlock* blk = arena->cur;
    uintptr_t used = blk->used;
    u32 alignPad = (0u - static_cast<u32>(used + reinterpret_cast<uintptr_t>(blk))) & 7u;
    if (static_cast<u32>(used) + alignPad + 0x10u + size > blk->capacity)
    {
        IAllocator* alloc = arena->alloc;
        blk = static_cast<ArenaBlock*>(alloc->Alloc(alloc, arena->blockSize, 8));
        blk->next = nullptr;
        blk->capacity = arena->blockSize - 0x10u;
        blk->used = 0;
        arena->cur->next = blk;
        arena->cur = blk;
    }
    return reinterpret_cast<u8*>(blk + 1) + blk->used;
}

} // namespace ArenaAlloc
