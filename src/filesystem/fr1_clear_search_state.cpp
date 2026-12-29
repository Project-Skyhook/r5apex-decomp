// Source Engine filesystem: SearchState_Clear implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct SearchState
{
    void* items;
    size_t capacity;
    ptrdiff_t growth;
    u64 count;
    u64 cursor;
    bool active;
    u64 current;
    u64 next;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x14037dbb0 symbol=SearchState_Clear_14037DBB0 status=cleaned name=SearchState_Clear subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SearchState_Clear_14037DBB0(SearchState* state)
{
    state->count = 0;
    state->cursor = 0;
    state->next = 0;
    state->current = 0;
    state->active = false;

    if (state->growth >= 0)
    {
        void* items = state->items;
        if (items)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                items = state->items;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, items);
            state->items = nullptr;
        }
        state->capacity = 0;
    }
}
