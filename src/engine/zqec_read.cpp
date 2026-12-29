// Engine core: reads a table index entry.
#include "tier0/platform.h"
#include <intrin.h>

struct IndexTable
{
    u16 *items;
    byte pad[0x78];
    volatile long state;
};

extern "C" void LockRead_1404631F0(volatile long *);

// @decomp va=0x1402b2de0 symbol=ReadTableIndex_1402B2DE0 status=cleaned name=ReadTableIndex subsys=engine_core
extern "C" NOINLINE u16 ReadTableIndex_1402B2DE0(IndexTable *table, u16 index)
{
    long current;
    if ((table->state & 0x10000) ||
        ((current = table->state & 0xffff), _InterlockedCompareExchange(&table->state, current + 1, current) != current))
        LockRead_1404631F0(&table->state);
    u16 result = table->items[index];
    _InterlockedDecrement(&table->state);
    return result;
}
