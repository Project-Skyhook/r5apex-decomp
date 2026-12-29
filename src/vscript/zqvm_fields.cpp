// Origin SDK: destroys Origin record field arrays.
// @decomp-flags /EHsc
#include "tier0/platform.h"

extern void OriginFree_1410E8670(void*);

extern void OriginClearFields_1410D1EB0(void*);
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
struct Fields
{
    void* values[3];
    ~Fields() { OriginClearFields_1410D1EB0(this); }
};
struct Record
{
    Text key, value;
    Fields fields;
};
}

// @decomp va=0x1410b39f0 symbol=OriginDestroyRecords status=cleaned name=OriginDestroyRecords subsys=squirrel_vm
extern "C" void OriginDestroyRecords(Record* first, Record* end)
{
    for (; first != end; ++first)
        first->~Record();
}
