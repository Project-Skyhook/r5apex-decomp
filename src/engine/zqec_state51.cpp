#include "tier0/platform.h"

namespace
{
struct Search
{
    bool active, cancelled;
    float started, lastPing;
    bool ping;
    u64 token;
    bool retry;
    int attempts, type;
    byte pad[4];
    char name[32];
    byte pad2[24];
    int count;
    byte pad3[0xecb0 - 0x64];
    bool submit;
    int status;
    byte payload[0x58];
    u32 handle;
    byte pad4[0xf514 - 0xed14];
    byte buffer[0x320];
    int total;
    bool connecting;
};
static_assert(sizeof(Search) == 0xf840, "Search stride");
struct Slot { int id; u32 handle; byte pad[0x570]; };
struct Request { byte pad[0x494]; int count; };
struct Entry { Request* object; int* state; };
extern "C" Search g_Searches_162C612E8[130];
extern "C" Slot g_Slots_14C064490[];
extern "C" Entry g_Entries_14C113490[];
static FORCEINLINE Entry* Find(u32 handle)
{
    u32 index = handle & 0xffff;
    if (index <= 512 && g_Slots_14C064490[index].handle == handle)
        return &g_Entries_14C113490[index];
    return nullptr;
}
static FORCEINLINE int Status(u32 handle)
{
    Entry* entry = Find(handle);
    return entry ? entry->state[2] : -1;
}
}

// @decomp va=0x1402498f0 symbol=SearchState_1402498F0 status=matched name=sub_1402498f0 subsys=engine_core
extern "C" int SearchState_1402498F0(int* position, int* total, int* error)
{
    *position = 0;
    *total = 0;
    *error = 0;
    Search* current = nullptr;
    int* type = &g_Searches_162C612E8[0].type;
    for (unsigned i = 0; i < 130; ++i, type += sizeof(Search) / sizeof(*type))
    {
        Search& s = *(Search*)((byte*)type - offsetof(Search, type));
        if (!s.active)
            continue;
        switch (*type)
        {
        case 2:
        case 3:
            current = &g_Searches_162C612E8[i];
            goto found;
        default: continue;
        }
    }
found:
    if (!current)
        return 0;
    int status = current->status;
    if (!status && !current->connecting)
    {
        Entry* entry = Find(current->handle);
        if (entry && entry->object->count > 0 && Status(current->handle))
            status = 2;
    }
    switch (status)
    {
    case 0:
    {
        if (!current->connecting)
            return 4;
        *total = current->total;
        int index;
        for (int i = 0; i < current->total; ++i)
        {
            if (current->buffer[i*80])
            {
                index = i;
                goto done;
            }
        }
        index = -1;
    done:
        *position = index;
        return 5;
    }
    case 1: return 1;
    case 2:
    {
        Entry* slot = Find(current->handle);
        if (!slot)
            *error = -1;
        else
            *error = slot->state[2];
        if (*error < 0) return 3;
        return 2;
    }
    default:
        *error = current->status;
    }
    return 2;
}
