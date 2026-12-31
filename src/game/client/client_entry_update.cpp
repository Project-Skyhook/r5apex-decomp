#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry
{
    Entry* next;
    u16 id, first, second, index;
    int type, flags, value, limit;
    byte reserved[16];
};
struct List
{
    byte reserved[16];
    Entry* head;
};
struct Key
{
    byte reserved[8];
    u16 id, reserved2, first, second;
};
struct Pool
{
    Entry* (*allocate)(Pool*, size_t, size_t);
};
extern "C" Pool g_Pool_14171C180;
}

// @decomp va=0x140722880 symbol=SetEntry_140722880 status=cleaned name=SetEntry subsys=client_entities
extern "C" DECOMP_NOINLINE void SetEntry_140722880(void*, List* list, Key* key, int index, int type, int* value, int flags, int limit)
{
    Entry* entry;
    Entry** link = &list->head;
    Entry* current;
    while ((current = *link) != nullptr)
    {
        if (index == current->index && current->first == key->first && current->second == key->second)
        {
            entry = *link;
            goto update;
        }
        link = &current->next;
    }
    {
        entry = g_Pool_14171C180.allocate(&g_Pool_14171C180, sizeof(Entry), alignof(Entry));
        entry->value = -1;
        _ReadWriteBarrier();
        entry->next = list->head;
        _ReadWriteBarrier();
        list->head = entry;
    }
update:
    entry->id = key->id;
    entry->first = key->first;
    entry->second = key->second;
    entry->type = type;
    entry->flags = flags;
    entry->index = static_cast<u16>(index);
    entry->value = *value;
    entry->limit = limit;
}
