// Filesystem/material: checks presence and resets parameter data entries.
#include "tier0/platform.h"

namespace
{
struct Entry
{
    u16 key, offset;
    u8 type;
    signed char flags;
};

struct ParameterSet
{
    void* table;
    void* base;
    u8 padding[48];
    Entry* entries;
    u8* data;
};
extern "C" void ResetEntry_1403DDBD0(Entry**, int, int);
}

// @decomp va=0x1403b6700 symbol=HasParameterData status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool HasParameterData(ParameterSet* set, short index)
{
    if (index < 1000)
    {
        using Read = bool(*)(void*, short);
        return (*static_cast<Read**>(set->base))[105](set->base, index);
    }
    auto& entry = set->entries[index - 1000];
    auto data = *reinterpret_cast<const char**>(entry.offset + set->data);
    if (!data)
        return false;
    if (entry.flags < 0 && !*data)
        return false;
    return true;
}

// @decomp va=0x1403b69d0 symbol=ResetParameter status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ResetParameter(ParameterSet* set, short index)
{
    int slot = index - 1000;
    if (slot < 0)
    {
        using Reset = void(*)(void*, short);
        (*static_cast<Reset**>(set->base))[114](set->base, index);
        return;
    }
    ResetEntry_1403DDBD0(&set->entries, slot, 0);
}
