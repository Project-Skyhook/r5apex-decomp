// Physics (QHull): finds a matching ridge entry in the ridge hash table.
#include "tier0/platform.h"

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Ridge
{
    Set* vertices;
};

extern "C" int qh_hull_dim, qh_lookup_14D4119A8, qh_compare_14D4119B0;
extern "C" __declspec(noalias) int HashVertices_14057C1D0(int, Set*, int, int, void*);

static FORCEINLINE bool MatchVertices(Set* first, Set* second, void* skip, void* other)
{
    int skipped = 0;
    void** a = first->entries;
    void** b = second->entries;
    for (;;)
    {
        if (*a == skip)
        {
            ++a;
            ++skipped;
        }
        if (other)
        {
            if (*b == other)
            {
                ++b;
                ++skipped;
            }
        }
        else if (*a != *b)
        {
            other = *b++;
            ++skipped;
            if (!other)
                return false;
        }
        if (!*a)
            return skipped == 2 && !*b;
        if (*a++ != *b++)
            return false;
    }
}
}

// @decomp va=0x1405756a0 symbol=FindMatchingRidge_1405756A0 status=cleaned name=FindMatchingRidge subsys=physics
extern "C" DECOMP_NOINLINE Ridge* FindMatchingRidge_1405756A0(Set* table, int size, Ridge* ridge, void* skip, void* other, int* __restrict slot)
{
    ++qh_lookup_14D4119A8;
    *slot = 0;
    int i = HashVertices_14057C1D0(size, ridge->vertices, qh_hull_dim - 1, 0, skip);
    while (Ridge* entry = static_cast<Ridge*>(table->entries[i]))
    {
        if (entry == ridge)
            *slot = -1;
        else
        {
            ++qh_compare_14D4119B0;
            if (MatchVertices(ridge->vertices, entry->vertices, skip, other))
                return entry;
        }
        if (++i == size)
            i = 0;
    }
    if (!*slot)
        *slot = i;
    return nullptr;
}
