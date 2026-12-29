// Source Engine: Inserts a uint64 key entry into a CNetworkU64Table instance.
#include "tier0/platform.h"

using Key = unsigned __int64;

struct U64Table
{
    struct Entry
    {
        Key value;
        int tick;
    };

    char pad[0x1c];
    int tick;
    int lastChanged;
    int reserved;
    int size;
    Entry* entries;

    struct Index
    {
        int count;
        Key* keys;
        unsigned* buckets;
        char pad[8];
        unsigned next;
        unsigned slot;
    } index;
};

extern "C" Key* FindSlot_140269E20(U64Table::Index*, Key, bool*);

// @decomp va=0x14025b370 symbol=NetworkU64Table_Add_14025B370 status=cleaned name=CNetworkU64Table::vfunc_11 subsys=engine_core
extern "C" DECOMP_NOINLINE int NetworkU64Table_Add_14025B370(U64Table* table, bool server, Key value)
{
    bool added = false;
    Key* key = FindSlot_140269E20(&table->index, value, &added);
    if (added)
    {
        int i = table->size;
        auto& index = table->index;
        table->entries[i].value = value;
        table->entries[i].tick = table->tick;
        ++table->size;
        *key = value;
        index.buckets[index.slot] = index.next;
        ++index.count;
        table->lastChanged = table->tick;
        return i;
    }
    return int(key - table->index.keys);
}
