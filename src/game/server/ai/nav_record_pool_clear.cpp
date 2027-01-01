// Server AI navigation record pool reset.
#include "tier0/platform.h"
#include <string.h>

namespace AINavPool
{
struct Attributes
{
    unsigned value, flags;
};
struct Record
{
    float x, y, z;
    Attributes attributes;
};
static_assert(sizeof(Record) == 20, "AI record stride");

struct Allocator
{
    Record* (*allocate)(Allocator*, size_t, unsigned);
    void (*free)(Allocator*, Record*);
};
struct Pool
{
    Record* entries;
    unsigned count;
    unsigned capacity;
    void* context;
    Allocator* allocator;
};
}
using namespace AINavPool;

extern "C" void AI_ReserveRecords_140F37800(Pool*, unsigned);

// @decomp va=0x140f377b0 symbol=ClearNavigationList_140F377B0 status=cleaned name=ClearNavigationList subsys=ai_and_nav
extern "C" unsigned ClearNavigationList_140F377B0(Pool* list)
{
    AI_ReserveRecords_140F37800(list, 0);
    unsigned index = 0;
    for (; index < list->count; ++index)
    {
        if (auto attributes = &list->entries[index].attributes)
            memset(attributes, 0, sizeof(*attributes));
    }
    list->count = 0;
    return index;
}
