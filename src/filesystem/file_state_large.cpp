// Source Engine filesystem: initializes runtime file state tracking structures.
#include "tier0/platform.h"
#include <utility>

struct FileEntry
{
    u64 first;
    u32 count;
    u64 last;
};

struct FileState
{
    u64 header[2];
    u8 flag;
    u32 values[2];
    s32 index;
    char names[3][256];
    FileEntry entries[32];
};

template<size_t... I>
static DECOMP_FORCEINLINE void ClearEntries(FileEntry* entries, std::index_sequence<I...>)
{
    int unused[] = { (entries[I].first = 0, entries[I].count = 0, entries[I].last = 0, 0)... };
}

// @decomp va=0x140361780 symbol=FileState_Init status=cleaned name=FileState_Init subsys=files_and_rpak
extern "C" DECOMP_NOINLINE FileState* FileState_Init(FileState* state)
{
    ClearEntries(state->entries, std::make_index_sequence<32>{});
    state->header[0] = 0;
    state->header[1] = 0;
    state->values[0] = 0;
    state->values[1] = 0;
    state->index = 0;
    state->names[1][0] = 0;
    state->names[2][0] = 0;
    state->names[0][0] = 0;
    state->flag = 0;
    return state;
}
