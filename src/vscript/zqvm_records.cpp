// Origin SDK: implements OriginDestroyLargeRecords, OriginDestroySmallRecords.
// @decomp-flags /EHsc
#include "tier0/platform.h"

extern void OriginFree_1410E8670(void*);

namespace
{
struct Text
{
    union { char* data; char local[16]; };
    size_t length, capacity;
    ~Text() noexcept
    {
        if (capacity >= sizeof(local))
            OriginFree_1410E8670(data);
        length = 0;
        capacity = sizeof(local) - 1;
        local[0] = 0;
    }
};
struct LargeRecord
{
    u64 id;
    Text first;
    byte fields[16];
    Text second, third, fourth;
    byte tail[32];
};
struct SmallRecord
{
    Text first;
    u64 id;
    Text second, third, fourth;
};
}

// @decomp va=0x1410b3ad0 symbol=OriginDestroyLargeRecords status=cleaned name=OriginDestroyLargeRecords subsys=squirrel_vm
extern "C" void OriginDestroyLargeRecords(LargeRecord* first, LargeRecord* last)
{
    for (; first != last; ++first)
        first->~LargeRecord();
}

// @decomp va=0x1410b3e60 symbol=OriginDestroySmallRecords status=cleaned name=OriginDestroySmallRecords subsys=squirrel_vm
extern "C" void OriginDestroySmallRecords(SmallRecord* first, SmallRecord* last)
{
    for (; first != last; ++first)
        first->~SmallRecord();
}
