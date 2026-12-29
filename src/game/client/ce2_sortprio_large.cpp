// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SortByPriority.
// ---------------------------------------------------------------------------

namespace
{
struct SortItem
{
    byte pad[0x1C];
    float value;
    bool priority;
};

struct ItemList
{
    SortItem** entries;
    byte pad[16];
    int count;
};

static int CompareItems(SortItem* const* lhs, SortItem* const* rhs)
{
    const SortItem* a = *lhs;
    const SortItem* b = *rhs;
    if (a->priority != b->priority)
        return a->priority ? -1 : 1;
    if (a->value < b->value)
        return -1;
    if (a->value > b->value)
        return 1;
    return 0;
}

extern "C" void Sort_1411BBEE0(SortItem**, size_t, size_t, int (*)(SortItem* const*, SortItem* const*));
}

// @decomp va=0x1406973f0 symbol=SortByPriority status=cleaned name=SortByPriority subsys=client_entities
extern "C" void SortByPriority(ItemList* list)
{
    if (list->count <= 1)
        return;

    if (list->entries)
    {
        Sort_1411BBEE0(list->entries, list->count, sizeof(SortItem*), CompareItems);
        return;
    }

    for (int i = list->count - 1; i >= 0; --i)
    {
        for (int j = 1; j <= i; ++j)
        {
            SortItem*& previous = list->entries[j - 1];
            SortItem*& current = list->entries[j];
            if (CompareItems(&previous, &current) < 0)
            {
                SortItem* temp = previous;
                previous = current;
                current = temp;
            }
        }
    }
}
