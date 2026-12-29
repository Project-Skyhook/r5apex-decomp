// Source Engine game/shared: AllocatePhysicsArena implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ArenaBlock
{
    ArenaBlock* next;
    s32 used;
    s32 capacity;
};

struct PhysicsArena
{
    ArenaBlock* first;
    ArenaBlock* active;
};

struct ArenaAllocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};

static ArenaAllocator* g_arenaAllocator;
}

extern "C" ArenaAllocator* CreateGlobalMemAlloc();

static FORCEINLINE ArenaBlock* CreateArenaBlock()
{
    if (!g_arenaAllocator)
        g_arenaAllocator = CreateGlobalMemAlloc();
    return static_cast<ArenaBlock*>(g_arenaAllocator->Alloc(0x4000));
}

static FORCEINLINE void AlignArenaBlock(ArenaBlock* block)
{
    const u32 base = static_cast<u32>(reinterpret_cast<size_t>(block));
    u32 padded;
    _addcarry_u32(0, static_cast<u32>(block->used), 15, &padded);
    block->used = static_cast<s32>(((padded + base) & ~u32{15}) - base);
}

// @decomp va=0x140a8cd80 symbol=AllocatePhysicsArena_140A8CD80 status=cleaned name=AllocatePhysicsArena subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* AllocatePhysicsArena_140A8CD80(PhysicsArena* arena, s32 bytes)
{
    if (!arena->first)
    {
        arena->first = arena->active = CreateArenaBlock();
        arena->first->next = nullptr;
        arena->first->used = sizeof(ArenaBlock);
        arena->first->capacity = 0x4000;
        AlignArenaBlock(arena->first);
    }
    else if (arena->active->used + bytes > arena->active->capacity)
    {
        if (!arena->active->next)
        {
            arena->active->next = CreateArenaBlock();
            arena->active->next->capacity = 0x4000;
            arena->active->next->next = nullptr;
        }
        arena->active = arena->active->next;
        arena->active->used = sizeof(ArenaBlock);
        AlignArenaBlock(arena->active);
    }

    auto* active = arena->active;
    const s64 offset = active->used;
    active->used = static_cast<s32>(offset) + bytes;
    auto* allocation = reinterpret_cast<u8*>(active) + offset;
    AlignArenaBlock(arena->active);
    return allocation;
}
