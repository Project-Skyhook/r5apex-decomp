// Source Engine engine: FindNameIndex implementation.
#include "tier0/platform.h"

namespace
{
struct NamedRecord
{
    void* data;
    const char* name;
};
struct NameIndex
{
    int aliasCount, recordCount;
    const NamedRecord* const* records;
    const char* const* aliases;
};
static FORCEINLINE int CompareName(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }
    }
}
// Keep the comparator out of line for the record index.
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return CompareName(left, right);
}
}

// @decomp va=0x1401ee220 symbol=FindNameIndex_1401EE220 status=cleaned name=FindNameIndex subsys=engine_core
extern "C" DECOMP_NOINLINE int FindNameIndex_1401EE220(const NameIndex* index, const char* name)
{
    int first = 0;
    int last = index->aliasCount;
    if (last > 0)
    {
        const char* const* aliases = index->aliases;
        do
        {
            const int middle = (first + last) / 2;
            const int order = CompareName(name, aliases[middle]);
            if (order < 0)
                last = middle;
            else if (order <= 0)
                return index->recordCount + middle;
            else
                first = middle + 1;
        } while (first < last);
    }

    first = 0;
    last = index->recordCount;
    if (last > 0)
    {
        const NamedRecord* const* records = index->records;
        do
        {
            const int middle = (first + last) / 2;
            const int order = Compare_140466D30(name, records[middle]->name);
            if (order < 0)
                last = middle;
            else if (order <= 0)
                return middle;
            else
                first = middle + 1;
        } while (first < last);
    }
    return -1;
}
