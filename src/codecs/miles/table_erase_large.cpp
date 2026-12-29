// Source Engine vscript (codecs/miles): Miles_EraseEntry implementation.
#include "tier0/platform.h"


namespace
{
struct Entry
{
    Entry* next;
    Entry* prev;
    u64 key;
    u64 data;
};
struct Table
{
    u64 settings;
    Entry* end;
    u64 count;
    Entry** buckets;
    u8 gap[16];
    u64 mask;
};
extern "C" void Delete_14117FCF0(Entry*, u64);
}

// @decomp va=0x141052c20 symbol=Miles_EraseEntry_141052C20 status=cleaned name=Miles_EraseEntry subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Entry** Miles_EraseEntry_141052C20(Table* table, Entry** result, Entry* item)
{
    const u8* bytes = reinterpret_cast<const u8*>(&item->key);
    u64 hash = 0xcbf29ce484222325ULL;
    for (int i = 0; i < 8; ++i)
        hash = (hash ^ bytes[i]) * 0x100000001b3ULL;

    u64 index = hash & table->mask;
    if (table->buckets[index * 2 + 1] == item)
    {
        if (table->buckets[index * 2] == item)
        {
            table->buckets[index * 2] = table->end;
            table->buckets[index * 2 + 1] = table->end;
        }
        else
            table->buckets[index * 2 + 1] = item->prev;
    }
    else if (table->buckets[index * 2] == item)
        table->buckets[index * 2] = item->next;

    Entry* next = item->next;
    item->prev->next = next;
    item->next->prev = item->prev;
    --table->count;
    Delete_14117FCF0(item, sizeof(Entry));
    *result = next;
    return result;
}
