// Arena allocator and async file entry refcount helpers.
// @decomp-flags /GA

#include "tier0/platform.h"
#include <intrin.h>

// --- rend2_arena ---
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

// --- rend2_utf8_and_arrays ---
namespace detail_rend2_utf8_and_arrays
{
struct AsyncFileEntry
{
    u32 id;
    volatile long refCount;
    void* handle;
};
extern "C" AsyncFileEntry g_FileEntries_167215200[];

namespace AsyncFileRefCount
{

// Atomically increments the reference count on async file table slot (slot & 0x3FF).
// @decomp va=0x1404393e0 symbol=FS_AddRefAsyncEntry_1404393E0 status=cleaned name=FS_AddRefAsyncEntry subsys=rendering
extern "C" void FS_AddRefAsyncEntry_1404393E0(u32 slot)
{
    _InterlockedIncrement(&g_FileEntries_167215200[slot & 0x3FFu].refCount);
}

} // namespace AsyncFileRefCount
} // namespace detail_rend2_utf8_and_arrays

