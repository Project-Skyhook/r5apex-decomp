#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: FastRemove.
// ---------------------------------------------------------------------------

namespace
{
struct Record
{
    byte data[0x98];
};
struct List
{
    Record* entries;
    s64 capacity, growSize;
    int count;
};
}

// @decomp va=0x140697f90 symbol=FastRemove_140697F90 status=cleaned name=FastRemove subsys=client_entities
extern "C" DECOMP_NOINLINE void FastRemove_140697F90(List* list, int index)
{
    if (list->count > 0)
    {
        if (index != list->count - 1)
            memcpy(&list->entries[index], &list->entries[list->count - 1], sizeof(Record));
        --list->count;
    }
}
