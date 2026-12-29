// Source Engine vscript (codecs/miles): Miles_CreateState implementation.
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
        elements = nullptr;
        root = 0xffff;
        freeList = 0xffffffff;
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
extern "C" void Setup_141053D30(State*, int, float);
}

// @decomp va=0x141052d30 symbol=Miles_CreateState_141052D30 status=cleaned name=Miles_CreateState subsys=audio_and_miles
extern "C" DECOMP_NOINLINE State* Miles_CreateState_141052D30(void*, int index, float value)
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
        Setup_141053D30(state, index, value);
        result = state;
    }
    return result;
}
