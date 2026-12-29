// @decomp-flags /volatile:iso
// Server global state table initialization.
#include "tier0/platform.h"
#include <utility>

extern "C" const u8 g_serverTable_14152A970[];
extern "C" const u8 g_entryTable_1414DA970[];
extern "C" const u8 g_extraTable_141526F10[];
extern "C" void ServerBase_Init_140CE3770(void*, int);

namespace
{
struct Entry
{
    const u8* table;
    int count;
    u8 pad[12];
    int index;
    int flags;
    u8 tail[8];

    FORCEINLINE void Init(const u8* methods) volatile
    {
        count = 0;
        index = -1;
        flags = 0;
        table = methods;
    }
};

#pragma pack(push, 4)
struct ServerState
{
    const u8* table;
    u8 base[0xb0c];
    u64 handles;
    u32 handle;
    Entry entries[40];
    Entry extra[3];
    u8 pad[8];
    int index;
};

#pragma pack(pop)

template<size_t... I>
static FORCEINLINE void InitEntries(volatile Entry* entries, const u8* methods, std::index_sequence<I...>*)
{
    int initialized[] = { (entries[I].Init(methods), 0)... };
    (void)initialized;
}
}

// @decomp va=0x140d61b70 symbol=ServerState_Init_140D61B70 status=cleaned name=ServerState_Init subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerState* ServerState_Init_140D61B70(ServerState* state)
{
    ServerBase_Init_140CE3770(state, 0);
    volatile ServerState& s = *state;
    s.table = g_serverTable_14152A970;
    s.handles = ~u64(0);
    s.handle = ~u32(0);
    InitEntries(s.entries, g_entryTable_1414DA970, static_cast<std::make_index_sequence<40>*>(nullptr));
    InitEntries(s.extra, g_extraTable_141526F10, static_cast<std::make_index_sequence<3>*>(nullptr));
    s.index = -1;
    return state;
}
