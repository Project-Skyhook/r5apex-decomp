#include "tier0/platform.h"

namespace
{
struct Player
{
    byte reserved[0x730];
    bool inactive;
    byte gap[0x1790 - 0x731];
    float start, end;
};
struct Slot
{
    Player* player;
    u32 serial;
    byte reserved[20];
};
extern "C" Slot g_Slots_141F33F58[];
union Handle
{
    u32 raw;
    struct { u16 index; u16 serial; } parts;
};
extern "C" volatile Handle g_PlayerHandle_141732B04;
struct Arguments { int reserved; int count; byte gap[0x410]; const char* value; };
struct Entry { int id; int reserved; };
struct Manager
{
    struct Methods
    {
        void* reserved[0x230 / 8];
        void (*Execute)(Manager*, int);
    }* methods;
};
extern "C" Manager g_Manager_1422D0710;
extern "C" byte g_Table_1647D8B58[];
extern "C" Entry* g_Entries_1647BEE50;
extern "C" int Lookup_140C95E10(void*, const char*);
}

// @decomp va=0x140701840 symbol=ExecutePlayerCommand_140701840 status=cleaned name=ExecutePlayerCommand subsys=client_entities
extern "C" DECOMP_NOINLINE void ExecutePlayerCommand_140701840(Arguments* args)
{
    const u32 handle = g_PlayerHandle_141732B04.raw;
    if (handle == ~0u)
        return;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    if (slot.serial != g_PlayerHandle_141732B04.parts.serial)
        return;
    if (!slot.player || args->count != 2)
        return;
    const int index = Lookup_140C95E10(g_Table_1647D8B58, args->value);
    if (index < 0)
        return;
    Entry* entry = g_Entries_1647BEE50 + index;
    if (entry && entry->id != -1)
        g_Manager_1422D0710.methods->Execute(&g_Manager_1422D0710, entry->id);
}
