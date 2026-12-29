// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Point
{
    float x, y, z;

    FORCEINLINE void Copy(const Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

struct Record
{
    u64 key;
    float depth;
    Point position;
    int index, serial;
    byte flags;

    FORCEINLINE Record& operator=(const Record& other)
    {
        key = other.key;
        depth = other.depth;
        position.Copy(other.position);
        index = other.index;
        serial = other.serial;
        flags = other.flags;
        return *this;
    }
};

static FORCEINLINE void Exchange(Record& first, Record& second)
{
    const Record previous = second;
    second = first;
    first = previous;
}
}

// @decomp va=0x1409035e0 symbol=SortThreeDepthRecords_1409035E0 status=cleaned name=SortThreeDepthRecords subsys=client_entities
extern "C" DECOMP_NOINLINE void SortThreeDepthRecords_1409035E0(Record* a, Record* b, Record* c)
{
    if (a->depth > b->depth)
        Exchange(*a, *b);
    if (b->depth > c->depth)
    {
        Exchange(*b, *c);
        if (a->depth > b->depth)
            Exchange(*a, *b);
    }
}

