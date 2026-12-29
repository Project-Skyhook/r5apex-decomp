// Source Engine engine: CNetworkStringTableContainer::RemoveAllTables implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct StringTable
{
    struct Methods
    {
        void (*Destroy)(StringTable*, unsigned);
    }* methods;
};
struct TableContainer
{
    byte reserved0[0x18];
    StringTable** tables;
    byte reserved1[0x10];
    int count;
};
}

// @decomp va=0x14025ee00 symbol=RemoveAllStringTables_14025EE00 status=cleaned name=CNetworkStringTableContainer::RemoveAllTables subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveAllStringTables_14025EE00(TableContainer* container)
{
    while (container->count > 0)
    {
        StringTable** tables = container->tables;
        ptrdiff_t remaining = container->count - 1;
        StringTable* table = tables[0];
        if (remaining > 0)
            memmove(tables, tables + 1, remaining * sizeof(StringTable*));
        --container->count;
        if (table)
            table->methods->Destroy(table, 1);
    }
}

