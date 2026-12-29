#include <intrin.h>
#include "tier0/platform.h"

#include <string.h>

namespace ClientInsertionRecords
{

struct Record
{
    float a[4];
    float m10[4];
    float x, y;
    int key;
    float b[24];
    float z;
    int index;
    unsigned flags;

    FORCEINLINE Record& operator=(const Record& o)
    {
        for (int i = 0; i < 4; ++i)
            a[i] = o.a[i];
        memcpy(m10, o.m10, 16);
        x = o.x;
        y = o.y;
        key = o.key;
        for (int i = 0; i < 24; ++i)
            b[i] = o.b[i];
        z = o.z;
        index = o.index;
        flags = o.flags;
        return *this;
    }
};

using Compare = bool (*)(const Record&, const Record&);

// @decomp va=0x1406b9b00 symbol=InsertionSortRecords status=cleaned name=InsertionSortRecords subsys=client_entities
extern "C" DECOMP_NOINLINE void InsertionSortRecords(Record* first, Record* last, Compare less)
{
    if (first == last)
        return;

    for (Record* next = first; ++next != last;)
    {
        Record* hole = next;
        alignas(16) Record value = *next;
        if (less(value, *first))
        {
            Record* end = next;
            Record* dest = ++hole;
            while (first != end)
                *--dest = *--end;
            *first = value;
        }
        else
        {
            Record* prev = hole - 1;
            while (less(value, *prev))
            {
                *hole = *prev;
                hole = prev--;
            }
            _ReadWriteBarrier();
            *hole = value;
        }
    }
}
}
