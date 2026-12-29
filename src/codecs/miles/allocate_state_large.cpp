// Source Engine vscript (codecs/miles): Miles_AllocateState implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Unknown() = 0;
    virtual void* Allocate(u64 size) = 0;
};
extern "C" Allocator* Heap_14D40B538;
extern "C" Allocator* CreateHeap_140462930();
// Distinct tree comparator specializations share a folded address.
extern "C" bool Compare_1402194D0(const void*, const void*);
extern "C" bool CompareSecond_1402194D0(const void*, const void*);
struct Tree
{
    decltype(&Compare_1402194D0) compare;
    void* memory;
    u64 capacity;
    u64 count;
    u32 root;
    u32 freeList;
    void* elements;

    FORCEINLINE void Init(decltype(&Compare_1402194D0) less) volatile
    {
        compare = less;
        memory = nullptr;
        capacity = 0;
        count = 0;
        root = 0xffff;
        freeList = 0xffffffff;
        elements = nullptr;
    }
};
struct Values { u32 data[4]; };
extern "C" Values Defaults_142348B20;
struct State
{
    bool active;
    u64 first, second;
    Values defaults;
    u64 third;
    u32 reserved, count, flags;
    Tree tree;
    u64 extra;
    Tree secondTree;
    bool owned;
    u64 data, size;
    bool initialized;
    u64 other, length;
    u8 storage[0x330 - 0xd8];
    u64 tail;
    u8 padding[16];
};
static_assert(sizeof(State) == 0x348, "state layout");
}

// @decomp va=0x14105a820 symbol=Miles_AllocateState_14105A820 status=cleaned name=Miles_AllocateState subsys=audio_and_miles
extern "C" DECOMP_NOINLINE State* Miles_AllocateState_14105A820()
{
    if (!Heap_14D40B538)
        Heap_14D40B538 = CreateHeap_140462930();
    State* state = static_cast<State*>(Heap_14D40B538->Allocate(sizeof(State)));
    State* result = nullptr;
    if (state)
    {
        state->first = 0;
        state->second = 0;
        state->third = 0;
        state->tree.Init(Compare_1402194D0);
        state->secondTree.Init(CompareSecond_1402194D0);
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(state), 0, &address);
        result = reinterpret_cast<State*>(address);
        state->defaults = Defaults_142348B20;
        state->extra = 0;
        state->owned = false;
        state->data = 0;
        state->size = 0;
        state->initialized = false;
        state->other = 0;
        state->length = 0;
        state->count = 0;
        state->active = false;
        state->tail = 0;
        state->flags = 3;
    }
    return result;
}
