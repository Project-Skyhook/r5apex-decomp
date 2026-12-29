// Server AI state object initialization helper.
#include "tier0/platform.h"
#include <string.h>

struct AIList
{
    void* data;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Init()
    {
        data = nullptr;
        capacity = 0;
        grow = 0;
        count = 0;
    }
};

struct AIState
{
    void** vtable;
    void* owner;
    void* target;
    int pad, count;
    u64 reserved;
    void* first;
    void* last;
    byte mask[64];
    u64 cache[3];
    struct Block
    {
        byte buffer[128];
        u64 flags;
    } block;
    byte extra[16];
    AIList lists[2];
};

extern "C" void* g_StateVtable_14159A468[];
extern "C" void* Clear_14119FFD0(void*, int, size_t);

// @decomp va=0x140e859c0 symbol=InitAIState_140E859C0 status=cleaned name=InitAIState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE AIState* InitAIState_140E859C0(AIState* state, void* owner)
{
    state->vtable = g_StateVtable_14159A468;
    state->owner = owner;
    state->target = nullptr;
    state->count = 0;
    state->first = nullptr;
    state->last = nullptr;
    state->cache[0] = 0;
    state->cache[1] = 0;
    state->cache[2] = 0;
    memset(state->mask, 0, sizeof(state->mask));
    auto& block = state->block;
    block.flags = 0x100ffff;
    Clear_14119FFD0(block.buffer, 0, sizeof(block.buffer));
    state->lists[0].Init();
    state->lists[1].Init();
    return state;
}
