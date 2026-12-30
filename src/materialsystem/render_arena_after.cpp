#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ArenaChunk
{
    ArenaChunk* next;
    s64 count;
    u8 data[1];
};

struct ArenaIter64
{
    ArenaChunk* chunk;
    s64 index;
};
}

// @decomp va=0x1403de1a0 size=112 status=cleaned symbol=RenderArena_IsAfter_1403DE1A0
extern "C" DECOMP_NOINLINE bool RenderArena_IsAfter_1403DE1A0(void*, const u8* ptr, const ArenaIter64* it)
{
    ArenaChunk* chunk = it->chunk;
    if (chunk)
    {
        s64 idxInput = it->index;
        u64 idxBits;
        _addcarry_u64(0, static_cast<u64>(idxInput), 0, &idxBits);
        s64 idx = static_cast<s64>(idxBits);
        if (idx >= 0 && idx < chunk->count)
        {
            const u8* start = chunk->data;
            if (ptr >= start && ptr < start + (chunk->count << 6))
            {
                return reinterpret_cast<s64>(ptr) > reinterpret_cast<s64>(chunk->data + (idx << 6));
            }
            for (ArenaChunk* c = chunk->next; c != nullptr; c = c->next)
            {
                const u8* s = c->data;
                if (ptr >= s && ptr < s + (c->count << 6))
                {
                    return true;
                }
            }
        }
    }
    return false;
}
