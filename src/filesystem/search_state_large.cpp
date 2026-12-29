// Source Engine filesystem: InitSearchState implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct SearchVector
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

struct SearchState
{
    byte pad[0x148];
    SearchVector first;
    u64 pad2;
    SearchVector second;
    int reserved;
    u16 index;
    bool (*less)(const void*, const void*);
    void* nodes;
    s64 capacity, grow;
    int root, count;
    s64 free;
    void* elements;
    SearchVector third, fourth;
};

extern "C" bool SearchLess_1401B3420(const void*, const void*);

// @decomp va=0x140389fb0 symbol=InitSearchState_140389FB0 status=cleaned name=InitSearchState subsys=files_and_rpak
extern "C" DECOMP_NOINLINE SearchState* InitSearchState_140389FB0(SearchState* state)
{
    state->first.Init();
    state->second.Init();
    state->index = 0xffff;
    state->less = nullptr;
    state->nodes = nullptr;
    state->capacity = 0;
    state->grow = 0;
    _ReadWriteBarrier();
    state->root = -1;
    state->count = 0;
    state->free = -1;
    state->elements = state->nodes;
    if (!state->less)
        static_cast<volatile SearchState*>(state)->less = SearchLess_1401B3420;
    state->third.Init();
    state->fourth.Init();
    return state;
}
